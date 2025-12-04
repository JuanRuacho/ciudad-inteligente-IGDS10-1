#include <SoftwareSerial.h>

// Pines para el Hospital:
int sirenaH = 9;

int ledHelipuerto1 = 5;
int ledHelipuerto2 = 6;
int ledHelipuerto3 = 7;
int ledHelipuerto4 = 8;

int ledEmergencia1 = 2;
int ledEmergencia2 = 3;
char estado;

// Configuración del módulo Bluetooth
SoftwareSerial bluetooth(10, 11);  // RX, TX

void setup() {
  pinMode(sirenaH, OUTPUT);
  pinMode(ledHelipuerto1, OUTPUT);
  pinMode(ledHelipuerto2, OUTPUT);
  pinMode(ledHelipuerto3, OUTPUT);
  pinMode(ledHelipuerto4, OUTPUT);
  pinMode(ledEmergencia1, OUTPUT);
  pinMode(ledEmergencia2, OUTPUT);
  Serial.begin(9600);
  bluetooth.begin(9600);       // Inicialización del módulo Bluetooth a 9600 baudios
  Serial.println("Hospital");  // Enviar un mensaje al iniciar para identificar el dispositivo
}

void loop() {
  // Verificar si hay datos disponibles en la comunicación Bluetooth
  if (bluetooth.available()) {
    // Leer el estado recibido
    estado = bluetooth.read();

    // Verificar el estado y ejecutar la función correspondiente
    if (estado == 'S') {
      ambulancia();
    } else if (estado == 'H') {
      helipuerto();
    } else if (estado == 'L') {
      luzHospital();
    }
  }
}

// Función para reproducir la sirena de ambulancia
void ambulancia() {
  for (int j = 0; j < 10; j++) {
    tone(sirenaH, 439);  // Tono de frecuencia 439Hz (tono base)
    delay(250);          // Duración del tono base

    tone(sirenaH, 583);  // Tono de frecuencia 583Hz (tono agudo)
    delay(250);          // Duración del tono agudo
  }
  noTone(sirenaH);  // Detener el tono cuando el estado cambie
}

// Función para encender/apagar el LED del helipuerto 10 veces
void helipuerto() {
  for (int e = 0; e < 10; e++) {
    digitalWrite(ledHelipuerto1, HIGH);
    digitalWrite(ledHelipuerto2, HIGH);
    digitalWrite(ledHelipuerto3, HIGH);
    digitalWrite(ledHelipuerto4, HIGH);
    delay(250);
    digitalWrite(ledHelipuerto1, LOW);
    digitalWrite(ledHelipuerto2, LOW);
    digitalWrite(ledHelipuerto3, LOW);
    digitalWrite(ledHelipuerto4, LOW);
    delay(250);
  }
  digitalWrite(ledHelipuerto1, LOW);
  digitalWrite(ledHelipuerto2, LOW);
  digitalWrite(ledHelipuerto3, LOW);
  digitalWrite(ledHelipuerto4, LOW);
}

// Función para encender/apagar el LED de emergencia del hospital 10 veces
void luzHospital() {
  for (int i = 0; i < 10; i++) {
    digitalWrite(ledEmergencia1, HIGH);
    delay(300);
    digitalWrite(ledEmergencia2, LOW);
    delay(300);
    digitalWrite(ledEmergencia2, HIGH);
    delay(300);
    digitalWrite(ledEmergencia1, LOW);
    delay(300);
  }
  digitalWrite(ledEmergencia1, LOW);
  digitalWrite(ledEmergencia2, LOW);
}
