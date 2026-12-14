% Quarter-car passive suspension: direct solution of the differential equation with ode45
% Code from the individual report "Modelo y simulación de 1/4 de suspensión pasiva"

% Parameters
m = 250;
b = 1000;
k = 15000;

% Simulation time
tspan = [0 5];

% Step input (constant)
u = @(t) 1;

% Differential equations
suspensionODE = @(t, x) [
    x(2);                                 % dx1/dt = x2 (velocity)
    (1/m)*(u(t) - b*x(2) - k*x(1))        % dx2/dt = acceleration
];

% Initial conditions [position, velocity]
x0 = [0; 0];

% Solve with ode45
[t, x] = ode45(suspensionODE, tspan, x0);

% Position, velocity, acceleration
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
