/**
 * @file ESP32_WebServer.ino

 * @version 2.1
 */

#include <WiFi.h>
#include <WebServer.h>

// Configuración del Access Point
const char* AP_SSID = "ESP32_Control";
const char* AP_PASSWORD = "";

// Definición de pines para LEDs
const int LED1_PIN = 2;
const int LED2_PIN = 4;

// Variables de estado
bool led1State = false;
bool led2State = false;

// Contador de visitas (función adicional)
int visitCount = 0;

WebServer server(80);

/**
 * @brief Genera página HTML minimalista
 * @return String con HTML completo
 */
String getHTMLPage() {
  String html = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>Control ESP32</title>
  <style>
    body {
      font-family: Arial, sans-serif;
      background: linear-gradient(135deg, #667eea, #764ba2);
      margin: 0;
      padding: 20px;
      min-height: 100vh;
      display: flex;
      justify-content: center;
      align-items: center;
    }
    .container {
      background: white;
      border-radius: 15px;
      padding: 30px;
      box-shadow: 0 10px 30px rgba(0,0,0,0.2);
      max-width: 400px;
      width: 100%;
    }
    h1 {
      text-align: center;
      color: #333;
      margin-bottom: 10px;
    }
    .status {
      text-align: center;
      margin: 15px 0;
      padding: 10px;
      border-radius: 8px;
      font-weight: bold;
    }
    .on { background: #d4edda; color: #155724; }
    .off { background: #f8d7da; color: #721c24; }
    .btn-group {
      display: grid;
      grid-template-columns: 1fr 1fr;
      gap: 10px;
      margin: 10px 0;
    }
    button {
      padding: 12px;
      border: none;
      border-radius: 8px;
      font-weight: bold;
      cursor: pointer;
      transition: 0.3s;
    }
    .btn-on { background: #28a745; color: white; }
    .btn-off { background: #dc3545; color: white; }
    .btn-toggle { background: #ffc107; color: black; grid-column: span 2; }
    .btn-all { background: #17a2b8; color: white; }
    button:hover { opacity: 0.8; transform: scale(1.05); }
    .info {
      text-align: center;
      margin-top: 20px;
      padding: 10px;
      background: #f8f9fa;
      border-radius: 8px;
      font-size: 0.9em;
    }
  </style>
</head>
<body>
  <div class="container">
    <h1>⚡ Control ESP32</h1>
    
    <div class="status" id="status1">LED 1: %LED1%</div>
    <div class="btn-group">
      <button class="btn-on" onclick="controlLED(1,1)">ENCENDER</button>
      <button class="btn-off" onclick="controlLED(1,0)">APAGAR</button>
      <button class="btn-toggle" onclick="controlLED(1,2)">TOGGLE</button>
    </div>

    <div class="status" id="status2">LED 2: %LED2%</div>
    <div class="btn-group">
      <button class="btn-on" onclick="controlLED(2,1)">ENCENDER</button>
      <button class="btn-off" onclick="controlLED(2,0)">APAGAR</button>
      <button class="btn-toggle" onclick="controlLED(2,2)">TOGGLE</button>
    </div>

    <div class="btn-group">
      <button class="btn-all" onclick="controlAll(1)">ENCENDER TODOS</button>
      <button class="btn-all" onclick="controlAll(0)">APAGAR TODOS</button>
    </div>

    <div class="info">
      <p>Visitas: <span id="visits">%VISITS%</span></p>
      <p>Conectado a: ESP32_Control</p>
    </div>
  </div>

  <script>
    function controlLED(led, action) {
      fetch('/control?led=' + led + '&action=' + action)
        .then(() => updateStatus());
    }

    function controlAll(action) {
      fetch('/controlAll?action=' + action)
        .then(() => updateStatus());
    }

    function updateStatus() {
      fetch('/status')
        .then(r => r.json())
        .then(data => {
          document.getElementById('status1').textContent = 'LED 1: ' + (data.led1 ? '🟢 ENCENDIDO' : '🔴 APAGADO');
          document.getElementById('status2').textContent = 'LED 2: ' + (data.led2 ? '🟢 ENCENDIDO' : '🔴 APAGADO');
          document.getElementById('status1').className = 'status ' + (data.led1 ? 'on' : 'off');
          document.getElementById('status2').className = 'status ' + (data.led2 ? 'on' : 'off');
          document.getElementById('visits').textContent = data.visits;
        });
    }

    setInterval(updateStatus, 2000);
    updateStatus();
  </script>
</body>
</html>
)rawliteral";

  html.replace("%LED1%", led1State ? "🟢 ENCENDIDO" : "🔴 APAGADO");
  html.replace("%LED2%", led2State ? "🟢 ENCENDIDO" : "🔴 APAGADO");
  html.replace("%VISITS%", String(visitCount));
  
  return html;
}

/**
 * @brief Controla un LED específico
 * @param led Número del LED (1 o 2)
 * @param action Acción: 0=apagar, 1=encender, 2=toggle
 */
void controlLED(int led, int action) {
  bool* state = (led == 1) ? &led1State : &led2State;
  int pin = (led == 1) ? LED1_PIN : LED2_PIN;

  switch(action) {
    case 0: *state = false; break;
    case 1: *state = true; break;
    case 2: *state = !(*state); break;
  }

  digitalWrite(pin, *state ? HIGH : LOW);
}

/**
 * @brief Maneja la página principal
 */
void handleRoot() {
  visitCount++; // Función adicional: contador de visitas
  server.send(200, "text/html", getHTMLPage());
}

/**
 * @brief Maneja el control de LEDs
 */
void handleControl() {
  if (server.hasArg("led") && server.hasArg("action")) {
    int led = server.arg("led").toInt();
    int action = server.arg("action").toInt();
    controlLED(led, action);
    server.send(200, "text/plain", "OK");
  }
}

/**
 * @brief Controla todos los LEDs simultáneamente
 */
void handleControlAll() {
  if (server.hasArg("action")) {
    int action = server.arg("action").toInt();
    led1State = led2State = (action == 1);
    digitalWrite(LED1_PIN, led1State ? HIGH : LOW);
    digitalWrite(LED2_PIN, led2State ? HIGH : LOW);
    server.send(200, "text/plain", "OK");
  }
}

/**
 * @brief Retorna el estado actual en formato JSON
 * @note Función adicional: incluye contador de visitas
 */
void handleStatus() {
  String json = "{";
  json += "\"led1\":" + String(led1State);
  json += ",\"led2\":" + String(led2State);
  json += ",\"visits\":" + String(visitCount); // Función adicional
  json += "}";
  server.send(200, "application/json", json);
}

/**
 * @brief Configuración inicial del ESP32
 */
void setup() {
  Serial.begin(115200);
  
  // Configurar pines
  pinMode(LED1_PIN, OUTPUT);
  pinMode(LED2_PIN, OUTPUT);
  digitalWrite(LED1_PIN, LOW);
  digitalWrite(LED2_PIN, LOW);
  
  // Iniciar Access Point
  WiFi.softAP(AP_SSID, AP_PASSWORD);
  
  // Configurar rutas
  server.on("/", handleRoot);
  server.on("/control", handleControl);
  server.on("/controlAll", handleControlAll);
  server.on("/status", handleStatus);
  
  server.begin();
  Serial.println("Servidor iniciado en: " + WiFi.softAPIP().toString());
}

/**
 * @brief Bucle principal
 */
void loop() {
  server.handleClient();
}
