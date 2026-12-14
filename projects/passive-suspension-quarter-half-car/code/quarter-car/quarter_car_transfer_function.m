% Quarter-car passive suspension: step response with a transfer function
% Code from the individual report "Modelo y simulación de 1/4 de suspensión pasiva"

% Parameters
m = 250;    % mass in kg (1/4 of a 1000 kg car)
b = 1000;   % damping coefficient in Ns/m
k = 15000;  % spring constant in N/m

% Numerator and denominator
num = [1];
den = [m b k];

% System
G = tf(num, den);

% Step input
step(G)
title('Respuesta del sistema de suspensión 1/4 de vehículo a una entrada escalón')
xlabel('Tiempo (s)')
ylabel('Desplazamiento (m)')
grid on
