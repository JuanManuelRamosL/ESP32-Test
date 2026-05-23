#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>
#include <PanelLan.h> // <-- LA LIBRERÍA OFICIAL DE TU PANTALLA

const char* ssid = "Familia Ramos Lencina"; 
const char* password = "RamosLencina1410#"; 
const char* mqtt_server = "e9e4aee132c64e8eb52c242b234a940d.s1.eu.hivemq.cloud"; 
const int mqtt_port = 8883;                    
const char* mqtt_user = "juanma";             
const char* mqtt_password = "Juanma123";        

WiFiClientSecure espClient;
PubSubClient client(espClient);

// Inicializamos la pantalla con el código exacto de tu modelo
PanelLan tft(BOARD_SC05_X); 

// Dejamos tu pin 47 victorioso por seguridad
const int ledPin = 47; 

void setup_wifi() {
  Serial.print("\nConectando a WiFi...");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\n¡WiFi Conectado!");
}

void callback(char* topic, byte* payload, unsigned int length) {
  String message;
  for (int i = 0; i < length; i++) {
    message += (char) payload[i];
  }
  
  if (message == "ON") {
    digitalWrite(ledPin, HIGH); // Encendemos la lámpara
    tft.setBrightness(255);     // La librería oficial asegura el brillo
    tft.fillScreen(0x001F);     // Pintamos el fondo de Azul
    tft.setTextColor(0xFFFF, 0x001F); // Texto Blanco
    tft.setTextSize(3);         // Letra grande
    tft.setCursor(40, 140);     // Posicionamos en el centro
    tft.print("¡HOLA MUNDO!");  // Dibujamos el texto
    Serial.println("-> Acción: Pantalla ENCENDIDA con Hola Mundo");
  }
  
  if (message == "OFF") {
    tft.fillScreen(0x0000);     // Pintamos de negro
    tft.setBrightness(0);       // Bajamos el brillo
    digitalWrite(ledPin, LOW);  // Apagamos la lámpara
    Serial.println("-> Acción: Pantalla APAGADA (Negro)");
  }
}

void reconnect() {
  while (!client.connected()) {
    Serial.print("Conectando a HiveMQ...");
    if (client.connect("esp32-client", mqtt_user, mqtt_password)) {
      Serial.println(" ¡Conectado!");
      client.subscribe("casa/luz");
    } else {
      delay(5000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  delay(1000); 

  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW); 

  // --- ARRANQUE MÁGICO DE LA PANTALLA OFICIAL ---
  tft.begin();
  tft.setRotation(1); 
  tft.fillScreen(0x0000); // Arranca limpia en negro
  // ----------------------------------------------

  setup_wifi();
  espClient.setInsecure();
  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(callback);
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();
}