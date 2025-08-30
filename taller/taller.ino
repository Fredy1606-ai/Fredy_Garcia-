/**
 * @file CalculadoraBasica.ino
 * @brief Calculadora básica de enteros con señalización LED
 * @author Estudiante
 * @date 2025-08-31
 * 
 * Implementa una calculadora con operaciones básicas y patrones LED
 * según el resultado de las operaciones.
 */

// Pin del LED integrado
const int LED_PIN = LED_BUILTIN;

/**
 * @brief Configuración inicial del sistema
 */
void setup() {
  // Inicializar comunicación serial
  Serial.begin(9600);
  
  // Configurar pin del LED como salida
  pinMode(LED_PIN, OUTPUT);
  
  // Apagar LED inicialmente
  digitalWrite(LED_PIN, LOW);
  
  // Mostrar mensaje de bienvenida
  Serial.println("=== CALCULADORA BASICA ===");
  Serial.println("Operaciones disponibles:");
  Serial.println("1. Suma (+)");
  Serial.println("2. Resta (-)");
  Serial.println("3. Multiplicacion (*)");
  Serial.println("==========================");
}

/**
 * @brief Bucle principal del programa
 */
void loop() {
  int opcion = 0;
  int num1 = 0;
  int num2 = 0;
  int resultado = 0;
  char operacion;
  
  // Mostrar menú principal
  mostrarMenu();
  
  // Leer opción del usuario
  while (!Serial.available()) {
    delay(100);
  }
  opcion = Serial.parseInt();
  
  // Validar opción
  if (opcion < 1 || opcion > 3) {
    Serial.println("Opcion invalida!");
    return;
  }
  
  // Obtener operandos
  Serial.print("Ingrese primer numero: ");
  while (!Serial.available()) {
    delay(100);
  }
  num1 = Serial.parseInt();
  Serial.println(num1);
  
  Serial.print("Ingrese segundo numero: ");
  while (!Serial.available()) {
    delay(100);
  }
  num2 = Serial.parseInt();
  Serial.println(num2);
  
  // Realizar operación seleccionada
  switch (opcion) {
    case 1: // Suma
      operacion = '+';
      resultado = suma(num1, num2);
      break;
    case 2: // Resta
      operacion = '-';
      resultado = resta(num1, num2);
      break;
    case 3: // Multiplicación
      operacion = '*';
      resultado = multiplicacion(num1, num2);
      break;
  }
  
  // Mostrar resultado
  Serial.print("Resultado: ");
  Serial.print(num1);
  Serial.print(" ");
  Serial.print(operacion);
  Serial.print(" ");
  Serial.print(num2);
  Serial.print(" = ");
  Serial.println(resultado);
  
  // Indicar resultado con LED
  indicarResultadoLED(resultado);
  
  delay(2000); // Espera antes de reiniciar
}

/**
 * @brief Muestra el menú de opciones por serial
 */
void mostrarMenu() {
  Serial.println();
  Serial.println("Seleccione una operacion:");
  Serial.println("1. Suma");
  Serial.println("2. Resta");
  Serial.println("3. Multiplicacion");
  Serial.print("Opcion: ");
}

/**
 * @brief Realiza la suma de dos números enteros
 * @param a Primer operando
 * @param b Segundo operando
 * @return Resultado de la suma
 */
int suma(int a, int b) {
  return a + b;
}

/**
 * @brief Realiza la resta de dos números enteros
 * @param a Primer operando
 * @param b Segundo operando
 * @return Resultado de la resta
 */
int resta(int a, int b) {
  return a - b;
}

/**
 * @brief Realiza la multiplicación de dos números enteros
 * @param a Primer operando
 * @param b Segundo operando
 * @return Resultado de la multiplicación
 */
int multiplicacion(int a, int b) {
  return a * b;
}

/**
 * @brief Controla el LED según el resultado de la operación
 * @param resultado Resultado a evaluar
 */
void indicarResultadoLED(int resultado) {
  int flashes = 0;
  
  // Determinar número de flashes según el resultado
  if (resultado > 0) {
    flashes = 1;
    Serial.println("Resultado positivo - 1 flash");
  } else if (resultado < 0) {
    flashes = 2;
    Serial.println("Resultado negativo - 2 flashes");
  } else {
    flashes = 3;
    Serial.println("Resultado cero - 3 flashes");
  }
  
  // Ejecutar patrón de flashes
  for (int i = 0; i < flashes; i++) {
    digitalWrite(LED_PIN, HIGH);
    delay(500);
    digitalWrite(LED_PIN, LOW);
    if (i < flashes - 1) {
      delay(300); // Pausa entre flashes
    }
  }
}
