# Robot esférico en MuJoCo

Esfera hueca con un péndulo interno. Inclinar el péndulo (`theta`) desplaza el centro de masa y la esfera rueda en la dirección `phi`. Un tilt mayor alcanza más velocidad. Con `theta = 0` la esfera frena y se detiene.

## Controles

| Señal | Significado |
| --- | --- |
| `theta` | Tilt del péndulo respecto a la vertical, en radianes. `0` es reposo. Positivo avanza hacia `phi`; negativo avanza en sentido contrario. |
| `phi` | Rumbo de avance en el plano, en radianes. `0` es +X (eje rojo) y `pi/2` es +Y (eje verde). |

## Uso

```bash
pip install -r requirements.txt
python simulate.py
```

En macOS el visor tiene que correr bajo `mjpython`. `python simulate.py` se vuelve a lanzar solo con ese ejecutable. Si no lo encuentra:

```bash
mjpython simulate.py
```

Teclas en el visor:

- `W` / `S` o flechas arriba y abajo: tilt (`theta`)
- `A` / `D` o flechas izquierda y derecha: rumbo de avance (`phi`)
- `Espacio`: vuelve el tilt a cero
- `R`: reinicia la simulación
- `Esc`: sale

La flecha verde sobre la esfera marca la dirección de avance.

```bash
python simulate.py --demo       # trayectoria de ejemplo
python simulate.py --headless   # sin ventana; imprime la pose final
python simulate.py --check      # comprueba avance en +X, +Y y reposo
```

Desde Python:

```python
from simulate import SphericalRobot

robot = SphericalRobot()
robot.set_command(theta=0.4, phi=0.0)
for _ in range(2000):
    robot.step()
print(robot.position)
```
