
theta_op = 0; 

I = 0.1; 
m = 0.1; 
g = 9.81

A = [0 1 0 0; 
     0 0 -m*g 0; 
     0 0 0 1; 
     -m*g/I 0 1 0]; 

B = [0 1 0 0]'; 
C = eye(4); 

D = [0 0 0 0]'; 

G = ss(A, B, C, D); 

%% Estabilidad 
Q = diag([0.2, 0.3, 0.9, 0.2]); 
R = 0.9; 
K = lqr(G, Q, R); 


% Control 
Ac = (A - B*K); 

Gcontrol = ss(Ac, zeros(4, 1), C, D); 


%% Revision rapida de valores de salida 
xss = -(A - B * K) \ B




