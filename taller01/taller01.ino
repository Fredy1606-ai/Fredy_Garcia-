

/*
 * //Nombre: Fredy Alexander Garcia Cardenas 
 * Materia: Embebidos
 * Profesor: Oscar
 * Actividad: taller 1
CALCULADORA BASICA ARDUINO
Operaciones: Suma, Resta, Multiplicacion
LED L: Indica resultado con flashes
*/

// Usamos el LED L integrado en Arduino UNO R4
const int ledPin = LED_BUILTIN;

void setup() {
  Serial.begin(9600);
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);
  
  Serial.println("CALCULADORA BASICA");
  Serial.println("1. Suma");
  Serial.println("2. Resta"); 
  Serial.println("3. Multiplicacion");
}

void loop() {
  // Esperar opcion
  Serial.println();
  Serial.print("Elige opcion (1-3): ");
  while(Serial.available() == 0) {}
  int opcion = Serial.parseInt();
  Serial.println(opcion);
  
  // Pedir numeros
  Serial.print("Numero 1: ");
  while(Serial.available() == 0) {}
  int a = Serial.parseInt();
  Serial.println(a);
  
  Serial.print("Numero 2: ");
  while(Serial.available() == 0) {}
  int b = Serial.parseInt();
  Serial.println(b);
  
  // Calcular
  int resultado = 0;
  char signo = ' ';
  
  if(opcion == 1) {
    resultado = a + b;
    signo = '+';
  }
  else if(opcion == 2) {
    resultado = a - b;
    signo = '-';
  }
  else if(opcion == 3) {
    resultado = a * b;
    signo = '*';
  }
  else {
    Serial.println("Opcion invalida!");
    return;
  }
  
  // Mostrar resultado
  Serial.print("Resultado: ");
  Serial.print(a);
  Serial.print(" ");
  Serial.print(signo);
  Serial.print(" ");
  Serial.print(b);
  Serial.print(" = ");
  Serial.println(resultado);
  
  // Prender LED segun resultado
  if(resultado > 0) {
    Serial.println("LED: 1 flash (positivo)");
    prenderLED(1);
  }
  else if(resultado < 0) {
    Serial.println("LED: 2 flashes (negativo)");
    prenderLED(2);
  }
  else {
    Serial.println("LED: 3 flashes (cero)");
    prenderLED(3);
  }
  
  delay(3000); // Esperar antes de reiniciar
}

// Funcion para controlar el LED L
void prenderLED(int flashes) {
  for(int i = 0; i < flashes; i++) {
    digitalWrite(ledPin, HIGH); // LED L ON
    delay(500);
    digitalWrite(ledPin, LOW);  // LED L OFF
    delay(300);
  }
}
