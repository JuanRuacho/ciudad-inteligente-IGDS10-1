
#include <SoftwareSerial.h>

SoftwareSerial bluetooth(10, 11); // RX, TX pins for Bluetooth module
//valor de los pines del sensor ultrasonico
int trigPin = 6;
int echoPin = 7;

int duracion;
int distancia;

char estado = ' '; // Initialize with a space character
// valor de los pines de los leds rojo, amarillo y verde
int ledR = 4;
int ledA = 3;
int ledV = 2;

bool distanciaMenor30 = false;

void setup() {
  Serial.begin(9600);
  bluetooth.begin(9600); // Initialize Bluetooth communication
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(ledR, OUTPUT);
  pinMode(ledA, OUTPUT);
  pinMode(ledV, OUTPUT);
}

void loop() {
  if (bluetooth.available()) {
    estado = bluetooth.read();
    bluetooth.print(estado);
  }
  if (estado == 'R') {
    rojo();
  } else if (estado == 'A') {
    amarillo();
  } else if (estado == 'V') {
    verde();
  } else if (estado == 'I') {
    intermitente();
  } else if (estado == 'S') {
    semaforo();
  }
}


void rojo() {
  digitalWrite(ledR, HIGH);
  digitalWrite(ledA, LOW);
  digitalWrite(ledV, LOW);
}

void amarillo() {
  digitalWrite(ledR, LOW);
  digitalWrite(ledA, HIGH);
  digitalWrite(ledV, LOW);
}

void verde() {
  digitalWrite(ledR, LOW);
  digitalWrite(ledA, LOW);
  digitalWrite(ledV, HIGH);
}

void intermitente() {
  for (int i = 0; i < 10; i++) {
    digitalWrite(ledA, HIGH);
    delay(500);
    digitalWrite(ledA, LOW);
    delay(500);
  }

  digitalWrite(ledR, LOW);
  digitalWrite(ledV, LOW);
}


void semaforo() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duracion = pulseIn(echoPin, HIGH, 30000);
  distancia = duracion / 58.2;

  if (distancia > 30) {
    digitalWrite(ledR, LOW);
    digitalWrite(ledA, LOW);
    digitalWrite(ledV, HIGH);
    distanciaMenor30 = false;
  } else if (distancia < 30 && !distanciaMenor30) {
    digitalWrite(ledV, HIGH);
    delay(500);
    digitalWrite(ledV, LOW);
    delay(500);
    digitalWrite(ledV, HIGH);
    delay(500);
    digitalWrite(ledV, LOW);
    delay(500);
    digitalWrite(ledV, HIGH);
    delay(500);
    digitalWrite(ledV, LOW);
    delay(500);
    digitalWrite(ledV, HIGH);
    delay(500);
    digitalWrite(ledV, LOW);
    delay(500);
    digitalWrite(ledA, HIGH);
    delay(500);
    digitalWrite(ledA, LOW);
    delay(500);
    digitalWrite(ledR, HIGH);

    distanciaMenor30 = true;
  }
}
