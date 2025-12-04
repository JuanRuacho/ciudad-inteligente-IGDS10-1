#include <SoftwareSerial.h>

SoftwareSerial bluetooth(10, 11); // RX, TX pins for Bluetooth communication

int sirena = 9;
int ledA1 = 2;
int ledA2 = 3;
int ledA3 = 4;

int ledR1 = 5;
int ledR2 = 6;
int ledR3 = 7;

char estado;  // Variable to store the received state through Bluetooth

void setup() {
  pinMode(ledA1, OUTPUT);
  pinMode(ledA2, OUTPUT);
  pinMode(ledA3, OUTPUT);
  pinMode(ledR1, OUTPUT);
  pinMode(ledR2, OUTPUT);
  pinMode(ledR3, OUTPUT);
  pinMode(sirena, OUTPUT);
  
  bluetooth.begin(9600); // Start Bluetooth communication
  Serial.begin(9600);
  Serial.println("policia");
}

void loop() {
  if (bluetooth.available()) {
    estado = bluetooth.read();
    if (estado == 'P') {
      sirenaPolicia();
    } else if (estado == 'L') {
      lucesPolicia();
    } else if (estado == 'E') {
      estrobosPolicia();
    } else if (estado == 'S') {
      modoSwat();
    }
  }
}

// Función para reproducir la sirena de policía
void sirenaPolicia() {
  int initialFreq = 400;
  int finalFreq = 2000;
  int freqStep = 10;
  int delayTime = 10;

  for (int i = 0; i < 10; i++) {  // Repetir la secuencia de la sirena 10 veces
    // Tono ascendente
    for (int freq = initialFreq; freq <= finalFreq; freq += freqStep) {
      tone(sirena, freq);
      delay(delayTime);
    }

    // Tono descendente
    for (int freq = finalFreq; freq >= initialFreq; freq -= freqStep) {
      tone(sirena, freq);
      delay(delayTime);
    }
  }
  // Detener el tono al finalizar la secuencia
  noTone(sirena);
}


// Función para encender las luces de la patrulla (LEDs Rojo y Azul alternando el encendido)
void lucesPolicia() {
  for (int i = 0; i < 10; i++) {
    digitalWrite(ledA1, HIGH);
    digitalWrite(ledA2, HIGH);
    digitalWrite(ledA3, LOW);
    digitalWrite(ledR1, LOW);
    digitalWrite(ledR2, HIGH);
    digitalWrite(ledR3, HIGH);
    delay(250);
    digitalWrite(ledA1, LOW);
    digitalWrite(ledA2, LOW);
    digitalWrite(ledA3, HIGH);
    digitalWrite(ledR1, HIGH);
    digitalWrite(ledR2, LOW);
    digitalWrite(ledR3, LOW);
    delay(250);
  }

  // Apagar LEDs al finalizar el parpadeo
  digitalWrite(ledA1, LOW);
  digitalWrite(ledA2, LOW);
  digitalWrite(ledA3, LOW);
  digitalWrite(ledR1, LOW);
  digitalWrite(ledR2, LOW);
  digitalWrite(ledR3, LOW);
}

// Función para el efecto de estroboscopio de policía
void estrobosPolicia() {
  for (int i = 0; i < 10; i++) {  // Repetir el patrón 5 veces
    digitalWrite(ledA1, HIGH);
    digitalWrite(ledA2, HIGH);
    digitalWrite(ledA3, HIGH);
    delay(100);
    digitalWrite(ledA1, LOW);
    digitalWrite(ledA2, LOW);
    digitalWrite(ledA3, LOW);
    delay(100);
    digitalWrite(ledA1, HIGH);
    digitalWrite(ledA2, HIGH);
    digitalWrite(ledA3, HIGH);
    delay(100);
    digitalWrite(ledA1, LOW);
    digitalWrite(ledA2, LOW);
    digitalWrite(ledA3, LOW);
    delay(100);
    digitalWrite(ledR1, LOW);
    digitalWrite(ledR2, LOW);
    digitalWrite(ledR3, LOW);

    digitalWrite(ledR1, HIGH);
    digitalWrite(ledR2, HIGH);
    digitalWrite(ledR3, HIGH);
    delay(100);
    digitalWrite(ledR1, LOW);
    digitalWrite(ledR2, LOW);
    digitalWrite(ledR3, LOW);
    delay(100);
    digitalWrite(ledR1, HIGH);
    digitalWrite(ledR2, HIGH);
    digitalWrite(ledR3, HIGH);
    delay(100);
    digitalWrite(ledR1, LOW);
    digitalWrite(ledR2, LOW);
    digitalWrite(ledR3, LOW);
    delay(100);
    digitalWrite(ledA1, LOW);
    digitalWrite(ledA2, LOW);
    digitalWrite(ledA3, LOW);

    digitalWrite(ledA1, HIGH);
    delay(20);
    digitalWrite(ledA1, LOW);
    delay(20);
    digitalWrite(ledA2, HIGH);
    delay(20);
    digitalWrite(ledA2, LOW);
    delay(20);
    digitalWrite(ledA3, HIGH);
    delay(20);
    digitalWrite(ledA3, LOW);
    delay(20);
    digitalWrite(ledR1, HIGH);
    delay(20);
    digitalWrite(ledR1, LOW);
    delay(20);
    digitalWrite(ledR2, HIGH);
    delay(20);
    digitalWrite(ledR2, LOW);
    delay(20);
    digitalWrite(ledR3, HIGH);
    delay(20);

    digitalWrite(ledR3, HIGH);
    delay(20);
    digitalWrite(ledR3, LOW);
    delay(20);
    digitalWrite(ledR2, HIGH);
    delay(20);
    digitalWrite(ledR2, LOW);
    delay(20);
    digitalWrite(ledR1, HIGH);
    delay(20);
    digitalWrite(ledR1, LOW);
    delay(20);
    digitalWrite(ledA3, HIGH);
    delay(20);
    digitalWrite(ledA3, LOW);
    delay(20);
    digitalWrite(ledA2, HIGH);
    delay(20);
    digitalWrite(ledA2, LOW);
    delay(20);
    digitalWrite(ledA1, HIGH);
    delay(20);
    digitalWrite(ledA1, LOW);
    delay(20);
  }
  
  // Apagar LEDs al finalizar el parpadeo
  digitalWrite(ledA1, LOW);
  digitalWrite(ledA2, LOW);
  digitalWrite(ledA3, LOW);
  digitalWrite(ledR1, LOW);
  digitalWrite(ledR2, LOW);
  digitalWrite(ledR3, LOW);
}

// Función para el modo SWAT
void modoSwat() {
  int numRepetitions = 5;
  int delayBetweenTones = 50;
  int initialFreq = 550;  // Frecuencia inicial para el tono rojo
  int finalFreq = 350;    // Frecuencia final para el tono azul
  int freqStep = 10;      // Paso de cambio de frecuencia
  int delayTime = 10;     // Tiempo de espera entre pasos

  for (int i = 0; i < numRepetitions; i++) {
    for (int j = 0; j < 6; j++) {  // Repetir el patrón "rojo - tono - azul - tono" 6 veces
      digitalWrite(ledR1, HIGH);
      digitalWrite(ledR2, HIGH);
      digitalWrite(ledR3, HIGH);
      for (int freq = initialFreq; freq >= finalFreq; freq -= freqStep) {
        tone(sirena, freq, 500);
        delay(delayTime);
      }
      digitalWrite(ledR1, LOW);
      digitalWrite(ledR2, LOW);
      digitalWrite(ledR3, LOW);
      
      digitalWrite(ledA1, HIGH);
      digitalWrite(ledA2, HIGH);
      digitalWrite(ledA3, HIGH);
      for (int freq = finalFreq; freq <= initialFreq; freq += freqStep) {
        tone(sirena, freq, 500);
        delay(delayTime);
      }
      digitalWrite(ledA1, LOW);
      digitalWrite(ledA2, LOW);
      digitalWrite(ledA3, LOW);
    }

    digitalWrite(ledR1, LOW);
    digitalWrite(ledR2, LOW);
    digitalWrite(ledR3, LOW);
    digitalWrite(ledA1, LOW);
    digitalWrite(ledA2, LOW);
    digitalWrite(ledA3, LOW);
    delay(200);
  }

  // Apagar LEDs al finalizar el modo SWAT
  digitalWrite(ledR1, LOW);
  digitalWrite(ledR2, LOW);
  digitalWrite(ledR3, LOW);
  digitalWrite(ledA1, LOW);
  digitalWrite(ledA2, LOW);
  digitalWrite(ledA3, LOW);
  noTone(sirena); // Detener la sirena
}
