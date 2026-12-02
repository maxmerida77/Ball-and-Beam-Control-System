# Ball and Beam · Control en cascada

**Control Clásico · UPIITA**

Una maqueta de control de posición que usa un motor para inclinar una viga y mantener una bola a una distancia de referencia. El proyecto reúne la calibración del sensor, el diseño del controlador en MATLAB y su implementación en un microcontrolador AVR.

[Ver la demostración de la maqueta](https://www.youtube.com/watch?v=8J2dRhWyFRk)

![Maqueta de Ball and Beam con la bola sobre la viga y el sistema de accionamiento](../assets/maqueta_final.jpg)

## Cómo funciona

El **lazo externo** compara la posición medida de la bola con su referencia y calcula el ángulo solicitado al motor. El **lazo interno** compara ese ángulo con la lectura del encoder y acciona el motor DC mediante PWM y un puente H L298N. [Diagrama de hardware](../hardware/arquitectura_hardware.png) · [Lista de materiales](../hardware/BOM.md)

```mermaid
flowchart TD
    R["Referencia de posición"] --> B["PD externo · posición de la bola"]
    B -->|"Ángulo de referencia"| M["PD interno · ángulo del motor"]
    M -->|"PWM"| A["Motor DC y puente H"]
    A --> V["Viga y bola"]
    A --> E["Encoder"]
    E -->|"Ángulo medido"| M
    V --> S["Sensor infrarrojo"]
    S -->|"Distancia estimada"| B
```

El sensor Sharp GP2Y0A21YK0F responde de forma no lineal. El script ajusta un polinomio de cuarto grado con seis pares de voltaje y distancia entre 5 y 30 cm. El firmware suaviza la lectura antes de aplicar los coeficientes redondeados de esa calibración. [Script de calibración](../matlab_simulink/Sensor_Calibration.m) · [Gráfica del sensor](../assets/grafica_sensor.png)

## Del modelo al firmware

| Evidencia | Parámetros y alcance |
| --- | --- |
| Diseño del lazo interno en MATLAB | PD con Kp = 2,76 y Kd = 0,14. El análisis fija **150 ms** como objetivo de establecimiento. |
| Respuesta simulada del motor | Al reevaluar el modelo del script con un escalón unitario, la respuesta se mantiene dentro de la banda de ±2 % desde aproximadamente **78 ms**, con **1,3 %** de sobreimpulso. Es la respuesta del modelo del motor. |
| Firmware AVR del repositorio | PD interno con Kp = 8,0 y Kd = 0,005. PD externo con Kp = −0,04 y Kd = −14,5. El código configura 7 ms como intervalo de muestreo y 15 cm como referencia de posición de la bola. |

[Análisis matemático](../Analisis_Matematico.md) · [Simulación del motor](../matlab_simulink/Motor_Control_Sim.m) · [Modelo de Simulink](../assets/diagrama_bloques_simulink.slx) · [Firmware](../src/BallAndBeam_Control.ino)

## Qué falta confirmar

- **Contribución personal.** Preparé el repositorio para documentar la práctica. Queda por precisar mi participación en el modelado, el montaje, la calibración y el firmware durante la materia.
- **Versión de la demostración.** Falta identificar qué firmware estaba cargado en la maqueta del video.
- **Desempeño físico.** Falta localizar mediciones de posición contra tiempo en la maqueta para calcular el tiempo de establecimiento y el error de seguimiento en hardware.
