#include <LiquidCrystal.h>
#include <SoftwareSerial.h>

LiquidCrystal lcd(12, 11, 5, 4, 3, 2);
SoftwareSerial bluetooth(9, 10);  
String initialMessage = "Proyecto IoT UTH";
int messageLength;

void setup() {
  lcd.begin(16, 2);               // Inicializa el LCD con 16 columnas y 2 filas
  Serial.begin(9600);             // Inicia la comunicación serial con el monitor serial
  bluetooth.begin(9600);          // Inicia la comunicación serial con el módulo Bluetooth
  lcd.print(initialMessage);      // Imprime el mensaje inicial en el LCD
  messageLength = initialMessage.length();
}

void loop() {
  static int offset = 0;  // Variable para controlar el desplazamiento lateral

  if (bluetooth.available()) {    // Si hay datos disponibles en la comunicación serial del Bluetooth
    initialMessage = bluetooth.readString();  // Lee el nuevo mensaje recibido del Bluetooth
    messageLength = initialMessage.length();
    lcd.clear();                   // Borra el contenido actual del LCD
    lcd.print(initialMessage);     // Imprime el nuevo mensaje en el LCD
    offset = 0;                    // Reinicia el offset para el nuevo mensaje
  }

  // Agrega espacios extra al final del mensaje para crear el efecto de desplazamiento
  initialMessage += " ";

  // Imprime una parte del mensaje en el LCD, según el valor de "offset"
  lcd.setCursor(0, 0); // Modificamos el inicio del mensaje según el offset
  delay(350);
  lcd.print(initialMessage.substring(offset, offset + 16));

  offset++;  // Incrementa el valor de "offset" para el siguiente desplazamiento
  if (offset > messageLength + 1) { // Modificamos la condición de reinicio del offset
    offset = 0;  // Reinicia el valor de "offset" cuando se llega al final del mensaje
  }

  delay(50);  // Pausa de 150 milisegundos entre cada desplazamiento
}
