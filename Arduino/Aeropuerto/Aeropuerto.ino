#include <LiquidCrystal.h>
#include <SoftwareSerial.h>

// Inicialización del display LCD y la comunicación Bluetooth
LiquidCrystal lcd(9, 8, 7, 6, 5, 4);
SoftwareSerial bluetooth(10, 11); // Pines RX, TX para comunicación Bluetooth

// Definición de números de pines para LEDs y segmentos
int a = 3;
int b = 2;
int c = 14;
int d = 16;
int e = 16;
int f = 17;
int g = 18;

int led11 = 22;
int led12 = 24;
int led13 = 26;
int led21 = 28;
int led22 = 30;
int led23 = 32;

char estado;
String numVuelo;

void setup() {
  // Configurar pines de LEDs y segmentos como salidas
  pinMode(a, OUTPUT);
  pinMode(b, OUTPUT);
  pinMode(c, OUTPUT);
  pinMode(d, OUTPUT);
  pinMode(e, OUTPUT);
  pinMode(f, OUTPUT);
  pinMode(g, OUTPUT);

  // Configurar pines de LEDs como salidas para luces de pista
  pinMode(led11, OUTPUT);
  pinMode(led12, OUTPUT);
  pinMode(led13, OUTPUT);
  pinMode(led21, OUTPUT);
  pinMode(led22, OUTPUT);
  pinMode(led23, OUTPUT);

  // Inicializar el display LCD
  lcd.begin(16, 2);
  lcd.print("Numero de vuelo:");
  lcd.setCursor(0, 1);

  // Iniciar la comunicación Bluetooth
  bluetooth.begin(9600);
  Serial.begin(9600);
  Serial.println("aeropuerto");
}

void loop() {
  // Verificar si hay datos disponibles desde el módulo Bluetooth
  if (bluetooth.available()) {
    estado = bluetooth.read(); // Leer el indicador de dirección
    numVuelo = bluetooth.readString(); // Leer el número de vuelo
    numVuelo.trim();

    lcd.setCursor(0, 1);
    lcd.print("            ");
    lcd.setCursor(0, 1);
    lcd.print(numVuelo);

    // Realizar acciones basadas en la dirección recibida
    if (estado == 'n') {
      norte();
    } else if (estado == 's') {
      sur();
    } else if (estado == 'e') {
      este();
    } else if (estado == 'o') {
      oeste();
    } else if (estado == 'a') {
      pistaUno();
    } else if (estado == 'b') {
      pistaDos();
    }
  }
}

// Funciones para mostrar direcciones en el display de 7 segmentos
void norte() {
  // Mostrar 'N'
  digitalWrite(a, LOW);
  digitalWrite(b, LOW);
  digitalWrite(c, HIGH);
  digitalWrite(d, LOW);
  digitalWrite(e, HIGH);
  digitalWrite(f, LOW);
  digitalWrite(g, HIGH);
}

void sur() {
  // Mostrar 'S'
  digitalWrite(a, HIGH);
  digitalWrite(b, LOW);
  digitalWrite(c, HIGH);
  digitalWrite(d, HIGH);
  digitalWrite(e, LOW);
  digitalWrite(f, HIGH);
  digitalWrite(g, HIGH);
}

void este() {
  // Mostrar 'E'
  digitalWrite(a, HIGH);
  digitalWrite(b, LOW);
  digitalWrite(c, LOW);
  digitalWrite(d, HIGH);
  digitalWrite(e, HIGH);
  digitalWrite(f, HIGH);
  digitalWrite(g, HIGH);
}

void oeste() {
  // Mostrar 'O'
  digitalWrite(a, LOW);
  digitalWrite(b, LOW);
  digitalWrite(c, HIGH);
  digitalWrite(d, HIGH);
  digitalWrite(e, HIGH);
  digitalWrite(f, LOW);
  digitalWrite(g, HIGH);
}

// Funciones para luces de pista
void pistaUno() {
  // Secuencia de luces de la pista 1
  digitalWrite(led21, LOW);
  digitalWrite(led22, LOW);
  digitalWrite(led23, LOW);

  digitalWrite(led11, HIGH);
  delay(150);
  digitalWrite(led12, HIGH);
  delay(150);
  digitalWrite(led13, HIGH);
  delay(150);
  digitalWrite(led11, LOW);
  delay(150);
  digitalWrite(led12, LOW);
  delay(150);
  digitalWrite(led13, LOW);
  delay(150);
  digitalWrite(led11, HIGH);
  delay(150);
  digitalWrite(led12, HIGH);
  delay(150);
  digitalWrite(led13, HIGH);
}

void pistaDos() {
  // Secuencia de luces de la pista 2
  digitalWrite(led11, LOW);
  digitalWrite(led12, LOW);
  digitalWrite(led13, LOW);

  digitalWrite(led21, HIGH);
  delay(150);
  digitalWrite(led22, HIGH);
  delay(150);
  digitalWrite(led23, HIGH);
  delay(150);
  digitalWrite(led21, LOW);
  delay(150);
  digitalWrite(led22, LOW);
  delay(150);
  digitalWrite(led23, LOW);
  delay(150);
  digitalWrite(led21, HIGH);
  delay(150);
  digitalWrite(led22, HIGH);
  delay(150);
  digitalWrite(led23, HIGH);
}






