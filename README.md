# Control en Lazo Cascada de Sistema Inestable: Ball and Beam

[![Demostración en video del Ball and Beam](https://img.youtube.com/vi/8J2dRhWyFRk/0.jpg)](https://youtu.be/8J2dRhWyFRk)

*Haz clic en la imagen para ver el video del sistema en funcionamiento en YouTube.*

![Sistema Ball and Beam](assets/maqueta_final.jpg)

## Descripción del Proyecto

Implementación física y simulación de un sistema de control de lazo cerrado para mantener el equilibrio de una bola sobre una viga inestable (Ball and Beam). Este proyecto integra el modelado matemático de sistemas dinámicos, acondicionamiento de señales y la programación de leyes de control en C/C++ sobre una arquitectura de microcontrolador AVR.

## Arquitectura del Sistema

El proyecto se divide en tres componentes principales:

1. **Acondicionamiento de Señales:**
   * **Filtro de Media Móvil Exponencial:** Implementado para mitigar el ruido en la lectura de la derivada discreta de la posición del motor.
   * **Linealización de Sensores:** Ajuste polinomial de 4to grado (calculado en MATLAB) para transformar la curva de respuesta no lineal del sensor infrarrojo Sharp GP2Y0A21YK0F en mediciones de distancia precisas.

2. **Estrategia de Control (Lazo en Cascada):**
   * **Lazo Interno (Posición del Motor):** Sintonización analítica de un controlador Proporcional-Derivativo (PD) a partir de la función de transferencia del motor, logrando un tiempo de establecimiento rápido sin sobreimpulso.
   * **Lazo Externo (Posición de la Bola):** Controlador PD secundario diseñado para compensar la dinámica inestable de la bola sobre la viga, manteniendo la referencia de posición deseada.

3. **Hardware Utilizado:**
   * **Controlador:** Placa de desarrollo compatible con AVR.
   * **Actuación:** Motor DC con encoder rotativo acoplado y etapa de potencia mediante puente H (L298N).
   * **Estructura Mecánica:** Diseño articulado para la transmisión del torque a la viga de equilibrio.

```mermaid
graph LR
    subgraph Arduino
        A0[Pin A0]
        D2[Pin 2]
        D3[Pin 3]
        D5[Pin 5 PWM]
        D6[Pin 6 PWM]
        GND_A[GND]
        V5[5V]
    end

    subgraph Sensor Sharp GP2Y0A21YK0F
        S_OUT[OUT Señal]
        S_VCC[VCC]
        S_GND[GND]
    end

    subgraph Driver L298N
        IN1[IN1]
        IN2[IN2]
        M1[OUT1]
        M2[OUT2]
        V12[12V IN]
        GND_L[GND]
    end

    subgraph Motor DC con Encoder
        Mot1[Terminal +]
        Mot2[Terminal -]
        EncA[Canal A]
        EncB[Canal B]
    end

    Fuente[Fuente Externa 12V]

    %% Conexiones de Datos y Control
    S_OUT -->|Voltaje Analógico| A0
    D5 -->|Señal PWM| IN1
    D6 -->|Señal PWM| IN2
    EncA -->|Interrupción| D2
    EncB -->|Interrupción| D3

    %% Conexiones de Potencia y Tierras
    S_VCC --- V5
    S_GND --- GND_A
    GND_A --- GND_L
    Fuente --> V12
    Fuente --- GND_L
    M1 --> Mot1
    M2 --> Mot2
```

## Estructura del Repositorio

- `/src`: Código fuente final integrado (`BallAndBeam_Control.ino`).

- `/matlab_simulink`: Scripts de calibración del sensor, identificación de la planta y archivos de simulación.

- `/hardware`: Lista de materiales (BOM) y esquemas.

- `/assets`: Recursos gráficos complementarios (diagramas de bloques, gráficas de respuesta al escalón y fotografías de la maqueta).

## Documentación Complementaria

Para revisar a detalle el cálculo de las funciones de transferencia, la identificación de la planta y la sintonización de los controladores, consulta:

- [Análisis Matemático](Analisis_Matematico.md)

## Video de Demostración

https://youtu.be/8J2dRhWyFRk