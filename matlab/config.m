%% ROKY — Control de Tilting mediante CoM Shifting
% Autor: Andrés Morales
% Proyecto: ROKY
%
% Control del tilting de un robot esférico mediante desplazamiento
% del centro de masa (CoM shifting).
%
% Estados:
%
%   x = [z, zdot, theta, thetadot]'
%
%   z        -> posición del centro de masa respecto al centro de la esfera
%   zdot     -> velocidad del centro de masa
%   theta    -> ángulo de tilting
%   thetadot -> velocidad angular de tilting
%
% El modelo se linealiza alrededor de la configuración vertical:
%
%   theta_op = 0

clear; clc;

%% Punto de operación
theta_op = 0;

%% Parámetros físicos

m = 2;              % Masa [kg]
g = 9.81;           % Gravedad [m/s^2]
I = 3.2e-2;         % Momento de inercia de la esfera [kg*m^2]


%% Modelo linealizado

A = [0       1       0    0;
     0       0      -m*g  0;
     0       0       0    1;
    -m*g/I   0       1    0];

B = [0;
     1;
     0;
     0];

C = eye(4);
D = zeros(4,1);

G = ss(A, B, C, D);

%% Control LQR
Q = diag([0.3, 0.9, 0.2, 0.9]);
R = 0.01;

K = lqr(G, Q, R);


%% Dinámica en lazo cerrado
% Fullstate feedback

Ac = A - B*K;
Gcontrol = ss(Ac, zeros(4,1), C, D);

% END ================
% ====================