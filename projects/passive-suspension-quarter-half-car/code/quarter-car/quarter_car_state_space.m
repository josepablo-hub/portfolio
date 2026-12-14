% Quarter-car passive suspension: state-space representation
% Code from the individual report "Modelo y simulación de 1/4 de suspensión pasiva"

% Parameters
m = 250;
b = 1000;
k = 15000;

% State-space matrices
A = [0 1; -k/m -b/m];
B = [0; 1/m];
C = [1 0];   % output = position
D = 0;

% Create the system
sys_ss = ss(A, B, C, D);

% Simulation with step input
t = 0:0.01:5;
u = ones(size(t));
[y, t, x] = lsim(sys_ss, u, t);   % y = position, x = [x1 x2]

% Velocity and acceleration
x_pos = x(:,1);
x_vel = x(:,2);
x_acc = gradient(x_vel, mean(diff(t)));

% Plot
figure;
subplot(3,1,1)
plot(t, x_pos, 'b', 'LineWidth', 1.5)
title('Posición vs Tiempo'), ylabel('x(t) [m]'), grid on
subplot(3,1,2)
plot(t, x_vel, 'r', 'LineWidth', 1.5)
title('Velocidad vs Tiempo'), ylabel('v(t) [m/s]'), grid on
subplot(3,1,3)
plot(t, x_acc, 'g', 'LineWidth', 1.5)
title('Aceleración vs Tiempo'), xlabel('Tiempo [s]'), ylabel('a(t) [m/s²]'), grid on
