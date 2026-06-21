// =========================================================================
// Control en Lazo Cerrado de Sistema Ball and Beam (Control en Cascada)
// Archivo: BallAndBeam_Control.ino
// =========================================================================

#include <util/atomic.h>

// --- Configuración del Encoder ---
volatile int Np = 0;
const float R = 0.363636363;     // Resolución en grados por pulso

// --- Tiempos de Muestreo ---
int dt_us = 7000;                // Muestreo a 7 ms
float Ts = dt_us * 0.000001;     // Muestreo en segundos
unsigned long t1 = 0, t2 = 0;

// --- Pines de Actuación (L298N) ---
const int pin5 = 5;
const int pin6 = 6;

// --- Variables del Sensor Infrarrojo (Sharp GP2Y0A21YK0F) ---
int n = 4; // Grado del polinomio
float Poly[] = {0.0087, -0.0959, 0.3886, -0.7382, 0.6544}; // Coeficientes
float pot[] = {0.0, 0.0, 0.0, 0.0, 1.0};
float Vsensor = 0.0;
float alpha = 0.5, Vfiltrada = 0.0;
float D = 0.0;                   // Distancia medida de la bola

// --- Variables PID Lazo Externo (Bola) ---
float PosDeseadaBola = 0.15;     // Referencia de posición para la bola (m)
float error_bola = 0.0, error_bola_ant = 0.0;
float Pbola = 0.0, Dbola = 0.0, Ibola = 0.0;
float u1 = 0.0;
float Kbola = -0.04, Kdbola = -14.5, Kibola = 0.0; 

// --- Variables PID Lazo Interno (Motor) ---
float theta_d = 0.0;             // Posición angular deseada (rad -> deg)
float theta = 0.0;               // Posición angular real (medida)
float error = 0.0, error_ant = 0.0;
float Proporcional = 0.0, Integral = 0.0, Derivada = 0.0;
float u2 = 0.0, uf = 0.0;
float outMax = 12.0, outMin = -12.0;
float K = 8.0, Ki = 0.0, Kd = 0.005; 
int PWM = 0;

void setup() {
  Serial.begin(115200);
  attachInterrupt(digitalPinToInterrupt(2), CH_A, RISING);
  attachInterrupt(digitalPinToInterrupt(3), CH_B, RISING);
  pinMode(pin5, OUTPUT);
  pinMode(pin6, OUTPUT);
}

void loop() {
  t1 = micros();

  // ---------------------------------------------------------
  // 1. Acondicionamiento de Señal: Sensor Infrarrojo
  // ---------------------------------------------------------
  D = 0.0;
  Vsensor = (5.0 * (float)analogRead(A0)) / 1023.0; 
  Vfiltrada = alpha * Vsensor + (1 - alpha) * Vfiltrada; 

  // Linealización Polinomial
  for(int l = 0; l < n; l++){ pot[n-l-1] = Vfiltrada * pot[n-l]; }
  for(int l = 0; l < (n+1); l++){ D += (pot[l] * Poly[l]); } 

  // ---------------------------------------------------------
  // 2. Lazo Externo: Control de Posición de la Bola
  // ---------------------------------------------------------
  error_bola = PosDeseadaBola - D;
  Pbola = error_bola;
  Ibola += (Ts * error_bola);
  Dbola = (error_bola - error_bola_ant) / Ts;
  error_bola_ant = error_bola;
  
  // Salida del controlador externo (en radianes)
  u1 = (Kbola * Pbola) + (Kdbola * Dbola) + (Kibola * Ibola);  
  
  // Conversión de radianes a grados para el lazo interno
  theta_d = 57.2958 * u1; 

  // ---------------------------------------------------------
  // 3. Lazo Interno: Control de Posición del Motor
  // ---------------------------------------------------------
  ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
    theta = (float) R * Np; // Lectura atómica del encoder
  }
  
  error = theta_d - theta;
  Proporcional = error;
  Integral += (Ts * error);
  Derivada = (error - error_ant) / Ts;
  error_ant = error;
  
  u2 = (K * Proporcional) + (Ki * Integral) + (Kd * Derivada);

  // ---------------------------------------------------------
  // 4. Saturación y Actuación (PWM)
  // ---------------------------------------------------------
  if (u2 > outMax) u2 = outMax;
  else if (u2 < outMin) u2 = outMin; // Bug de saturación corregido

  uf = 21.25 * u2; 
  PWM = (int)(uf + 0.5); 

  // Envío de señales al Puente H
  if (PWM > 0) {
    analogWrite(pin5, PWM);
    analogWrite(pin6, 0);
  } else if (PWM == 0) {
    analogWrite(pin5, 0);
    analogWrite(pin6, 0);
  } else {
    analogWrite(pin5, 0);
    analogWrite(pin6, -1 * PWM);
  }

  // ---------------------------------------------------------
  // 5. Sincronización del tiempo de muestreo
  // ---------------------------------------------------------
  t2 = micros();
  while ((t2 - t1) < dt_us) { t2 = micros(); }
}

// --- Rutinas de Interrupción del Encoder ---
void CH_A() {
  if (digitalRead(3) == LOW) Np++;
  else Np--;
}

void CH_B() {
  if (digitalRead(2) == HIGH) Np++;
  else Np--;
}