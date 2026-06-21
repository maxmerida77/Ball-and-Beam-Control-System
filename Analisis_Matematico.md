# Análisis Matemático y Diseño de Control

Este documento detalla la obtención de las funciones de transferencia y la sintonización de los controladores utilizados en el sistema Ball and Beam.

## 1. Lazo Interno: Control de Posición del Motor

A partir de la respuesta al escalón física y la identificación del sistema, se obtuvo la siguiente función de transferencia en lazo abierto para el motor DC:

$$G(s) = \frac{\theta(s)}{V(s)} = \frac{262.31}{s^2 + 16.325s}$$

Se propuso un controlador Proporcional-Derivativo (PD) para cumplir con un tiempo de establecimiento $t_s = 0.15$ s y un factor de amortiguamiento $\xi = 0.99$. La frecuencia natural deseada se calculó como:

$$\omega_n = \frac{4}{\xi t_s} = \frac{4}{(0.99)(0.15)} = 26.94 \text{ rad/s}$$

El polinomio característico deseado es:

$$s^2 + 2\xi\omega_n s + \omega_n^2 = s^2 + 53.34s + 725.76$$

Igualando este polinomio con la ecuación característica de lazo cerrado del sistema, se obtuvieron las ganancias del controlador PD:

* **$K_p = 2.76$**
* **$K_d = 0.14$**

## 2. Lazo Externo: Control de Posición de la Bola

La dinámica de la bola sobre la viga se simplificó asumiendo que la masa de la barra es despreciable respecto a las fuerzas inerciales de la bola, resultando en la siguiente aproximación:

$$\frac{P(s)}{\theta(s)} = -\frac{9.81}{s^2}$$

Donde $P(s)$ es la posición de la bola y $\theta(s)$ es el ángulo del motor. Para estabilizar esta planta de doble integrador inestable, se diseñó un segundo controlador PD:

$$C_{bola}(s) = K_{p\_bola} + K_{d\_bola} s$$

Utilizando el criterio de Routh-Hurwitz y proponiendo un factor de amortiguamiento $\xi = 1$ con una frecuencia natural $\omega_n = 2 \text{ rad/s}$, se despejaron las constantes de control, ajustándolas empíricamente en la implementación física final para compensar fricciones no modeladas:

* **$K_{p\_bola} = -0.04$**
* **$K_{d\_bola} = -14.5$**

## 3. Discretización para el Microcontrolador

Para implementar las leyes de control continuo en el microcontrolador AVR, se utilizó la aproximación por diferencias hacia atrás con un tiempo de muestreo $T_s = 0.007$ s:

$$u[k] = K_p e[k] + K_d \left( \frac{e[k] - e[k-1]}{T_s} \right)$$