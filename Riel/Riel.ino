const int motorPin1 = 8;
const int motorPin2 = 9;

const int botonDerecha = 2;
const int botonIzquierda = 3;

void setup() {
  pinMode(motorPin1, OUTPUT);
  pinMode(motorPin2, OUTPUT);
  
  pinMode(botonDerecha, INPUT_PULLUP);
  pinMode(botonIzquierda, INPUT_PULLUP);
}

void loop() {
  bool estadoDerecha = digitalRead(botonDerecha);
  bool estadoIzquierda = digitalRead(botonIzquierda);

  if (estadoDerecha == LOW) {
    // Girar a la derecha
    digitalWrite(motorPin1, HIGH);
    digitalWrite(motorPin2, LOW);
  } 
  else if (estadoIzquierda == LOW) {
    // Girar a la izquierda
    digitalWrite(motorPin1, LOW);
    digitalWrite(motorPin2, HIGH);
  } 
  else {
    // Inmovilizar motor (freno)
    digitalWrite(motorPin1, LOW);
    digitalWrite(motorPin2, LOW);
  }
}