% =========================================================================
% Simulación del Control de Posición del Motor DC
% Análisis de respuesta al escalón con Controlador PD
% =========================================================================

% 1. Definición de la Planta (Función de transferencia de posición del motor)
% Obtenida mediante System Identification en lazo abierto
% G(s) = 262.31 / (s^2 + 16.325s)
num_planta = [262.31];
den_planta = [1, 16.325, 0];
sys_planta = tf(num_planta, den_planta);

% 2. Definición del Controlador PD
% Sintonizado para ts = 0.15s y factor de amortiguamiento = 0.99
Kp = 2.76;
Kd = 0.14;
sys_controlador = tf([Kd, Kp], 1);

% 3. Sistema en Lazo Cerrado
sys_lazo_abierto = series(sys_controlador, sys_planta);
sys_lazo_cerrado = feedback(sys_lazo_abierto, 1);

% 4. Simulación de la Respuesta al Escalón
figure;
step(sys_lazo_cerrado);
title('Respuesta al Escalón: Control PD de Posición del Motor');
xlabel('Tiempo (segundos)');
ylabel('Posición Angular');
grid on;

% Mostrar información de la respuesta transitoria en consola
stepinfo(sys_lazo_cerrado)