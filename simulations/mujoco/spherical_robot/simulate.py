"""Simulación del robot esférico Roky en MuJoCo.

La esfera rueda porque un péndulo interno se inclina y desplaza el centro
de masa. El lazo externo mantiene esa inclinación fija respecto a la gravedad
mientras la cáscara gira.

Controles:
    theta: inclinación del péndulo respecto a la vertical, en radianes.
           0 deja la masa abajo. El signo elige el sentido del avance.
    phi:   rumbo de avance en el plano XY, en radianes.
           0 avanza hacia +X y pi/2 hacia +Y.
"""

from __future__ import annotations

import argparse
import os
import shutil
import sys
import time
from pathlib import Path

import mujoco
import numpy as np

XML_PATH = Path(__file__).resolve().parent / "spherical_robot.xml"

# Inclinación máxima comandada. El péndulo puede orientarse en cualquier
# dirección dentro de la esfera; este límite es solo el de la consigna.
THETA_MAX = 0.7
THETA_RATE = 1.4
KP_PHI = 35.0
KV_PHI = 1.2
KP_THETA = 80.0
KV_THETA = 2.0
# Fricción viscosa de giro. Con tilt vale lo justo para no anular el avance;
# al volver theta a cero sube y la esfera se detiene.
SHELL_DAMPING_DRIVE = 0.035
SHELL_DAMPING_BRAKE = 0.18


def wrap_pi(angle: float) -> float:
    return float(np.arctan2(np.sin(angle), np.cos(angle)))


def move_toward(current: float, target: float, max_step: float) -> float:
    delta = np.clip(target - current, -max_step, max_step)
    return float(current + delta)


class SphericalRobot:
    """Esfera con péndulo interno. `set_command` fija tilt y rumbo de avance."""

    def __init__(self, xml_path: Path = XML_PATH):
        self.model = mujoco.MjModel.from_xml_path(str(xml_path))
        self.data = mujoco.MjData(self.model)
        self.theta = 0.0
        self.phi = 0.0
        self._theta_ref = 0.0
        self._phi_ref = 0.0
        self._shell_id = self.model.body("shell").id
        phi_joint = self.model.joint("phi_joint").id
        theta_joint = self.model.joint("theta_joint").id
        self._phi_qpos = int(self.model.jnt_qposadr[phi_joint])
        self._theta_qpos = int(self.model.jnt_qposadr[theta_joint])
        self._phi_qvel = int(self.model.jnt_dofadr[phi_joint])
        self._theta_qvel = int(self.model.jnt_dofadr[theta_joint])
        self._phi_ctrl = self.model.actuator("phi").id
        self._theta_ctrl = self.model.actuator("theta").id
        self._heading_mocap = int(self.model.body("heading").mocapid[0])
        mujoco.mj_forward(self.model, self.data)

    def set_command(self, theta: float, phi: float) -> None:
        self.theta = float(np.clip(theta, -THETA_MAX, THETA_MAX))
        self.phi = float(phi)

    def reset(self) -> None:
        mujoco.mj_resetData(self.model, self.data)
        self.theta = 0.0
        self.phi = 0.0
        self._theta_ref = 0.0
        self._phi_ref = 0.0
        self.data.xfrc_applied[:] = 0.0
        mujoco.mj_forward(self.model, self.data)

    def step(self) -> None:
        dt = self.model.opt.timestep
        self._theta_ref = move_toward(self._theta_ref, self.theta, THETA_RATE * dt)
        self._phi_ref = self.phi
        self._apply_pendulum(self._theta_ref, self._phi_ref)
        mujoco.mj_step(self.model, self.data)
        self._update_heading_marker()

    @property
    def position(self) -> np.ndarray:
        return self.data.xpos[self._shell_id].copy()

    @property
    def velocity(self) -> np.ndarray:
        return self.data.cvel[self._shell_id, 3:].copy()

    def _apply_pendulum(self, theta: float, phi: float) -> None:
        """Inclina el péndulo en el mundo. La esfera rueda hacia esa masa."""
        direction_world = np.array(
            [
                np.sin(theta) * np.cos(phi),
                np.sin(theta) * np.sin(phi),
                -np.cos(theta),
            ]
        )
        rotation = np.empty(9)
        mujoco.mju_quat2Mat(rotation, self.data.xquat[self._shell_id])
        direction_shell = rotation.reshape(3, 3).T @ direction_world

        horizontal = float(np.hypot(direction_shell[0], direction_shell[1]))
        current_phi = float(self.data.qpos[self._phi_qpos])
        current_theta = float(self.data.qpos[self._theta_qpos])
        if horizontal < 1e-4:
            theta_target = 0.0 if direction_shell[2] < 0.0 else np.pi
            phi_target = current_phi
        else:
            # bob = -L * (sin(q_theta) cos(q_phi), sin(q_theta) sin(q_phi), cos(q_theta))
            theta_target = float(np.arctan2(horizontal, -direction_shell[2]))
            phi_target = float(np.arctan2(-direction_shell[1], -direction_shell[0]))

        phi_error = wrap_pi(phi_target - current_phi)
        theta_error = wrap_pi(theta_target - current_theta)
        phi_vel = float(self.data.qvel[self._phi_qvel])
        theta_vel = float(self.data.qvel[self._theta_qvel])
        self.data.ctrl[self._phi_ctrl] = KP_PHI * phi_error - KV_PHI * phi_vel
        self.data.ctrl[self._theta_ctrl] = KP_THETA * theta_error - KV_THETA * theta_vel

        braking = abs(theta) < 0.08
        damping = SHELL_DAMPING_BRAKE if braking else SHELL_DAMPING_DRIVE
        omega = self.data.cvel[self._shell_id, :3]
        self.data.xfrc_applied[self._shell_id, :3] = -damping * omega
        self.data.xfrc_applied[self._shell_id, 3:] = 0.0

    def _update_heading_marker(self) -> None:
        origin = self.data.xpos[self._shell_id]
        self.data.mocap_pos[self._heading_mocap] = origin + np.array([0.0, 0.0, 0.28])
        direction = self._phi_ref if self._theta_ref >= 0.0 else self._phi_ref + np.pi
        quat = np.empty(4)
        mujoco.mju_axisAngle2Quat(quat, np.array([0.0, 0.0, 1.0]), float(direction))
        self.data.mocap_quat[self._heading_mocap] = quat
        mujoco.mj_kinematics(self.model, self.data)


def demo_command(t: float) -> tuple[float, float]:
    """Avanza en +X, gira hacia +Y y se detiene."""
    if t < 1.0:
        return 0.0, 0.0
    if t < 4.5:
        return 0.5, 0.0
    if t < 7.5:
        turn = (t - 4.5) / 3.0
        return 0.5, turn * (np.pi / 2.0)
    if t < 11.0:
        return 0.5, np.pi / 2.0
    return 0.0, np.pi / 2.0


def simulate_for(robot: SphericalRobot, seconds: float, command) -> None:
    steps = int(seconds / robot.model.opt.timestep)
    for _ in range(steps):
        theta, phi = command(robot.data.time)
        robot.set_command(theta, phi)
        robot.step()


def run_headless(theta: float, phi: float, seconds: float) -> SphericalRobot:
    robot = SphericalRobot()
    robot.set_command(theta, phi)
    steps = int(seconds / robot.model.opt.timestep)
    for _ in range(steps):
        robot.step()
    pos = robot.position
    vel = robot.velocity
    print(
        f"theta={robot.theta:+.2f} rad  phi={robot.phi:+.2f} rad  "
        f"pos=({pos[0]:+.3f}, {pos[1]:+.3f}, {pos[2]:+.3f}) m  "
        f"vel=({vel[0]:+.3f}, {vel[1]:+.3f}) m/s"
    )
    if not np.all(np.isfinite(robot.data.qpos)):
        raise RuntimeError("La simulación divergió (qpos no finito).")
    return robot


def check_motion() -> None:
    """Comprueba avance en +X y +Y, el reposo y el frenado al quitar el tilt."""
    forward = run_headless(theta=0.5, phi=0.0, seconds=4.0)
    fx, fy, _ = forward.position
    if fx < 2.0 or abs(fy) > 1.0:
        raise RuntimeError(
            f"Con phi=0 el robot debería avanzar en +X. Posición final: ({fx:.3f}, {fy:.3f})."
        )

    sideways = run_headless(theta=0.5, phi=float(np.pi / 2.0), seconds=4.0)
    sx, sy, _ = sideways.position
    if sy < 2.0 or abs(sx) > 1.0:
        raise RuntimeError(
            f"Con phi=pi/2 el robot debería avanzar en +Y. Posición final: ({sx:.3f}, {sy:.3f})."
        )

    resting = run_headless(theta=0.0, phi=0.0, seconds=2.0)
    if np.linalg.norm(resting.position[:2]) > 0.15:
        raise RuntimeError("Con theta=0 el robot no debería desplazarse.")

    braking = SphericalRobot()
    simulate_for(braking, 2.0, lambda _t: (0.5, 0.0))
    speed_before = float(np.linalg.norm(braking.velocity[:2]))
    simulate_for(braking, 4.0, lambda _t: (0.0, 0.0))
    speed_after = float(np.linalg.norm(braking.velocity[:2]))
    print(f"frenado: {speed_before:.2f} m/s -> {speed_after:.2f} m/s")
    if speed_before < 0.4 or speed_after > 0.2:
        raise RuntimeError("Al volver theta a 0 la esfera debería detenerse.")

    print("Movimiento verificado: theta inclina y phi fija el rumbo de avance.")


def _reexec_with_mjpython() -> None:
    """En macOS el visor pasivo tiene que nacer bajo mjpython, no bajo python."""
    if sys.platform != "darwin" or os.environ.get("MJPYTHON_BIN"):
        return
    # No resolver el symlink: en un venv sys.executable apunta al bin del
    # entorno y mjpython está ahí, no junto al Python del sistema.
    candidates = (
        Path(sys.executable).with_name("mjpython"),
        Path(sys.executable).resolve().with_name("mjpython"),
    )
    found = next((path for path in candidates if path.is_file()), None)
    mjpython = str(found) if found is not None else shutil.which("mjpython")
    if not mjpython:
        raise SystemExit(
            "En macOS el visor de MuJoCo tiene que arrancar con mjpython.\n"
            "Ese lanzador se instala con el paquete mujoco. Desde este entorno:\n"
            "  mjpython simulate.py"
        )
    os.execv(mjpython, [mjpython, *sys.argv])


def run_viewer(demo: bool) -> None:
    _reexec_with_mjpython()
    import mujoco.viewer

    robot = SphericalRobot()
    print("Controles: W/S tilt (theta), A/D rumbo (phi), espacio detiene, R reinicia, Esc sale.")
    print("La flecha verde marca la dirección de avance. Rojo del suelo es +X y verde es +Y.")

    def on_key(keycode: int) -> None:
        if keycode in (87, 265):  # W, up
            robot.set_command(robot.theta + 0.05, robot.phi)
        elif keycode in (83, 264):  # S, down
            robot.set_command(robot.theta - 0.05, robot.phi)
        elif keycode in (65, 263):  # A, left
            robot.set_command(robot.theta, robot.phi + 0.1)
        elif keycode in (68, 262):  # D, right
            robot.set_command(robot.theta, robot.phi - 0.1)
        elif keycode == 32:  # space
            robot.set_command(0.0, robot.phi)
        elif keycode == 82:  # R
            robot.reset()

    with mujoco.viewer.launch_passive(robot.model, robot.data, key_callback=on_key) as viewer:
        shell_id = robot.model.body("shell").id
        viewer.cam.type = mujoco.mjtCamera.mjCAMERA_TRACKING
        viewer.cam.trackbodyid = shell_id
        viewer.cam.distance = 2.2
        viewer.cam.azimuth = 140
        viewer.cam.elevation = -25

        last_print = time.time()
        frame_steps = 10
        while viewer.is_running():
            tick = time.time()
            for _ in range(frame_steps):
                if demo:
                    theta, phi = demo_command(robot.data.time)
                    robot.set_command(theta, phi)
                robot.step()
            viewer.sync()

            now = time.time()
            if now - last_print > 0.5:
                pos = robot.position
                print(
                    f"t={robot.data.time:5.1f}s  theta={robot.theta:+.2f}  "
                    f"phi={robot.phi:+.2f}  pos=({pos[0]:+.2f}, {pos[1]:+.2f}) m"
                )
                last_print = now

            remaining = frame_steps * robot.model.opt.timestep - (time.time() - tick)
            if remaining > 0.0:
                time.sleep(remaining)


def main() -> None:
    parser = argparse.ArgumentParser(description="Simula el robot esférico Roky en MuJoCo.")
    parser.add_argument("--demo", action="store_true", help="Recorre una trayectoria de ejemplo.")
    parser.add_argument("--headless", action="store_true", help="Simula sin ventana y reporta la pose.")
    parser.add_argument("--check", action="store_true", help="Verifica avance en +X, +Y y reposo.")
    parser.add_argument("--theta", type=float, default=0.5, help="Tilt en radianes para --headless.")
    parser.add_argument("--phi", type=float, default=0.0, help="Rumbo de avance en radianes para --headless.")
    parser.add_argument("--seconds", type=float, default=4.0, help="Duración de --headless.")
    args = parser.parse_args()

    if args.check:
        check_motion()
    elif args.headless:
        run_headless(args.theta, args.phi, args.seconds)
    else:
        run_viewer(demo=args.demo)


if __name__ == "__main__":
    main()
