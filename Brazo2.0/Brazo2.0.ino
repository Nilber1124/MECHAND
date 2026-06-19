#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver();

#define SERVOMIN    150
#define SERVOMAX    600
#define SERVOCENTRO 375

#define ROTACION_VEL 30  // Ajusta: más bajo = más lento
#define GARRA_VEL    10  // Ajusta: milisegundos entre pasos (más bajo = más rápido)
#define NUEVO_VEL    10  // Velocidad para el nuevo servo del canal 12

const int Joy1X = A0;
const int Joy1Y = A1;
const int Joy2X = A2;
const int Joy2Y = A3;

// Botones para la Muñeca (Rotación continua)
const int Btn1 = 12;
const int Btn2 = 13;

const int Btn3 = 8;  
const int Btn4 = 9;  

const int Btn5 = 5; 
const int Btn6 = 6; 

// Canales del PCA9685
const int Base     = 0;
const int Hombro1  = 4;
const int Hombro2  = 5;
const int Codo     = 7;
const int Muneca   = 9;
const int Rotacion = 10; 
const int Garra    = 13; 
const int NuevoServo = 12; 

int velocidad = 15;

int posicionesActuales[16];
unsigned long tiemposAnteriores[16];

void inicializarEstadoServos() {
  for (int i = 0; i < 16; i++) {
    posicionesActuales[i] = SERVOCENTRO;
    tiemposAnteriores[i] = 0;
  }
}

void moverServoConJoystick(int pinAnalogico, int canal, int vel) {
  int lectura = analogRead(pinAnalogico);

  if (lectura >= 480 && lectura <= 540) return;

  if (millis() - tiemposAnteriores[canal] >= vel) {
    tiemposAnteriores[canal] = millis();

    if (lectura > 540) posicionesActuales[canal]++;
    else if (lectura < 480) posicionesActuales[canal]--;

    if (posicionesActuales[canal] > SERVOMAX) posicionesActuales[canal] = SERVOMAX;
    if (posicionesActuales[canal] < SERVOMIN) posicionesActuales[canal] = SERVOMIN;

    pwm.setPWM(canal, 0, posicionesActuales[canal]);
  }
}

void moverDosServosConJoystick(int pinAnalogico, int canal1, int canal2, bool espejo, int vel) {
  int lectura = analogRead(pinAnalogico);

  if (lectura >= 480 && lectura <= 540) return;

  if (millis() - tiemposAnteriores[canal1] >= vel) {
    tiemposAnteriores[canal1] = millis();

    if (lectura > 540) posicionesActuales[canal1]++;
    else if (lectura < 480) posicionesActuales[canal1]--;

    if (posicionesActuales[canal1] > SERVOMAX) posicionesActuales[canal1] = SERVOMAX;
    if (posicionesActuales[canal1] < SERVOMIN) posicionesActuales[canal1] = SERVOMIN;

    if (espejo) {
      posicionesActuales[canal2] = SERVOMAX + SERVOMIN - posicionesActuales[canal1];
    } else {
      posicionesActuales[canal2] = posicionesActuales[canal1];
    }

    pwm.setPWM(canal1, 0, posicionesActuales[canal1]);
    pwm.setPWM(canal2, 0, posicionesActuales[canal2]);
  }
}

void moverServoRotacionConBotones(int pinBtnSuma, int pinBtnResta, int canal) {
  bool presionadoSuma  = (digitalRead(pinBtnSuma)  == LOW);
  bool presionadoResta = (digitalRead(pinBtnResta) == LOW);

  if ((!presionadoSuma && !presionadoResta) || (presionadoSuma && presionadoResta)) {
    pwm.setPWM(canal, 0, SERVOCENTRO);
    return;
  }

  if (presionadoSuma)        pwm.setPWM(canal, 0, SERVOCENTRO + ROTACION_VEL);
  else if (presionadoResta)  pwm.setPWM(canal, 0, SERVOCENTRO - ROTACION_VEL);
}

// Mueve un servo estándar (como la garra o el nuevo servo) paso a paso con botones
void moverServoEstandarConBotones(int pinBtnSuma, int pinBtnResta, int canal, int vel) {
  bool presionadoSuma  = (digitalRead(pinBtnSuma)  == LOW);
  bool presionadoResta = (digitalRead(pinBtnResta) == LOW);

  if (presionadoSuma == presionadoResta) return;

  if (millis() - tiemposAnteriores[canal] >= vel) {
    tiemposAnteriores[canal] = millis();

    if (presionadoSuma)  posicionesActuales[canal] += 2; 
    if (presionadoResta) posicionesActuales[canal] -= 2;

    if (posicionesActuales[canal] > SERVOMAX) posicionesActuales[canal] = SERVOMAX;
    if (posicionesActuales[canal] < SERVOMIN) posicionesActuales[canal] = SERVOMIN;

    pwm.setPWM(canal, 0, posicionesActuales[canal]);
  }
}

void procesarJoystickExclusivo(int pinX, int pinY, int canalX, int canalY, bool esHombro, int vel) {
  int lecturaX = analogRead(pinX);
  int lecturaY = analogRead(pinY);

  int desvioX = abs(lecturaX - 512);
  int desvioY = abs(lecturaY - 512);

  int umbralZonaMuerta = 32;

  if (desvioX < umbralZonaMuerta && desvioY < umbralZonaMuerta) return;

  if (desvioX > desvioY) {
    moverServoConJoystick(pinX, canalX, vel);
  } else {
    if (esHombro) {
      moverDosServosConJoystick(pinY, Hombro1, Hombro2, true, vel);
    } else {
      moverServoConJoystick(pinY, canalY, vel);
    }
  }
}

void setup() {
  Serial.begin(9600);

  pinMode(Btn1, INPUT_PULLUP);
  pinMode(Btn2, INPUT_PULLUP);
  pinMode(Btn3, INPUT_PULLUP);
  pinMode(Btn4, INPUT_PULLUP);
  
  pinMode(Btn5, INPUT_PULLUP);
  pinMode(Btn6, INPUT_PULLUP);

  pwm.begin();
  pwm.setPWMFreq(60);

  inicializarEstadoServos();

  pwm.setPWM(Base,       0, posicionesActuales[Base]);
  pwm.setPWM(Hombro1,    0, posicionesActuales[Hombro1]);
  pwm.setPWM(Hombro2,    0, posicionesActuales[Hombro2]);
  pwm.setPWM(Codo,       0, posicionesActuales[Codo]);
  pwm.setPWM(Muneca,     0, posicionesActuales[Muneca]);
  pwm.setPWM(Rotacion,   0, SERVOCENTRO); 
  pwm.setPWM(Garra,      0, posicionesActuales[Garra]);
  
  // NUEVO: Inicializa el nuevo servo en el centro
  pwm.setPWM(NuevoServo, 0, posicionesActuales[NuevoServo]); 
}

void loop() {
  procesarJoystickExclusivo(Joy1X, Joy1Y, Base, Hombro1, true, velocidad);
  procesarJoystickExclusivo(Joy2X, Joy2Y, Codo, Muneca, false, velocidad);
  moverServoRotacionConBotones(Btn1, Btn2, Rotacion);
  moverServoEstandarConBotones(Btn3, Btn4, Garra, GARRA_VEL);
  moverServoEstandarConBotones(Btn5, Btn6, NuevoServo, NUEVO_VEL);
}