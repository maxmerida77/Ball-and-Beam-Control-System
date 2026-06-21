% =========================================================================
% Calibración y linealización del sensor infrarrojo Sharp GP2Y0A21YK0F
% Ajuste polinomial de 4to grado para mapeo de voltaje a distancia
% =========================================================================

% Datos obtenidos físicamente en la caracterización del sensor
% Voltaje medido (V) 
v_sensor = [3.05; 2.09; 1.40; 1.12; 0.84; 0.70]; 

% Distancia real medida (metros) 
distancia = [0.05; 0.10; 0.15; 0.20; 0.25; 0.30]; 

% Ajuste de un polinomio de 4to grado a los datos experimentales
coeficientes = polyfit(v_sensor, distancia, 4);

% Imprimir los coeficientes en consola para llevarlos al microcontrolador
disp('Coeficientes del polinomio (de mayor a menor grado):');
disp(coeficientes);

% --- Sección de Verificación Gráfica ---

% Generación de un vector de voltaje continuo para evaluar la curva 
x_eval = linspace(min(v_sensor), max(v_sensor), 100);

% Evaluación del polinomio ajustado 
curva_ajustada = polyval(coeficientes, x_eval);

% Graficación de los resultados 
figure;
plot(v_sensor, distancia, 'o', 'LineWidth', 1.5, 'DisplayName', 'Datos Medidos'); hold on; % 
plot(x_eval, curva_ajustada, 'b-', 'LineWidth', 1.5, 'DisplayName', 'Polinomio Ajustado'); % 

% Formato de la gráfica
title('Linealización de Sensor Infrarrojo Sharp');
xlabel('Voltaje del Sensor (V)');
ylabel('Distancia (m)');
legend('Location', 'best'); % 
grid on;