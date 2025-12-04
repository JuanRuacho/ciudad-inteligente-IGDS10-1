#include <SoftwareSerial.h>

SoftwareSerial bluetoothSerial(10, 11);  // RX, TX

char estado;
int led11 = 2;
int led12 = 3;
int led13 = 4;
int led14 = 5;
int led21 = 6;
int led22 = 7;
int led23 = 8;
int led24 = 9;
int fotopin = A5;
int valorluz = 50;
bool modoAutomatico = false;

void setup() {
  Serial.begin(9600);           // Inicializa la comunicación serial con el monitor serial
  bluetoothSerial.begin(9600);  // Inicializa la comunicación serial con el módulo Bluetooth
  pinMode(led11, OUTPUT);
  pinMode(led12, OUTPUT);
  pinMode(led13, OUTPUT);
  pinMode(led14, OUTPUT);

  pinMode(led21, OUTPUT);
  pinMode(led22, OUTPUT);
  pinMode(led23, OUTPUT);
  pinMode(led24, OUTPUT);
  pinMode(fotopin, INPUT);  // Configura el pin del fotosensor como entrada
}

void loop() {
  if (bluetoothSerial.available() > 0)  // Verifica si hay datos disponibles en la comunicación Bluetooth
  {
    estado = bluetoothSerial.read();  // Lee el dato recibido

    if (estado == 'i') {  // Si el dato recibido es 'i'
      encendido();
      modoAutomatico = false;
      delay(500);
    } else if (estado == 'o') {
      apagado();
      modoAutomatico = false;
      delay(500);
    } else if (estado == 'a') {
      modoAutomatico = true;
    }
  }
  if (modoAutomatico) {
    int luz = analogRead(fotopin);           // Lee el valor del fotosensor
    Serial.print("Valor del fotosensor: ");  // Imprime un mensaje en el monitor serial
    Serial.println(luz);                     // Imprime el valor del fotosensor en el monitor serial
    delay(500);                              // Espera 500 milisegundos

    if (luz < valorluz) {  // Si el valor del fotosensor es menor que el umbral
      encendido();
    } else if (luz > valorluz) {
      apagado();
    }
  }
}

void encendido() {
  digitalWrite(led11, HIGH);
  digitalWrite(led12, HIGH);
  digitalWrite(led13, HIGH);
  digitalWrite(led14, HIGH);
  digitalWrite(led21, HIGH);
  digitalWrite(led22, HIGH);
  digitalWrite(led23, HIGH);
  digitalWrite(led24, HIGH);
}

void apagado() {
  digitalWrite(led11, LOW);
  digitalWrite(led12, LOW);
  digitalWrite(led13, LOW);
  digitalWrite(led14, LOW);
  digitalWrite(led21, LOW);
  digitalWrite(led22, LOW);
  digitalWrite(led23, LOW);
  digitalWrite(led24, LOW);
}






