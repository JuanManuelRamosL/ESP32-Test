# 📱 ESP32-S3 IoT Display - Control por MQTT

Este es un proyecto de **Internet de las Cosas (IoT)** que permite controlar una pantalla inteligente ESP32-S3 de forma remota a través de internet. Se conecta a una red WiFi y escucha instrucciones desde un servidor MQTT (HiveMQ) para encender la pantalla, cambiar los colores y mostrar un mensaje ("¡HOLA MUNDO!") o apagarla por completo.

## 🛠️ Hardware Utilizado

* **Placa:** ESP32-S3 con pantalla táctil integrada.
* **Modelo exacto:** ZX2D80CE02S (Fabricado por PanelLan / Smart Panlee).
* **Chipset:** ESP32-S3 (240MHz Dual-core).
* **Pin de Luz de Fondo (Backlight):** Pin 47.

## 💻 Tecnologías y Librerías

El proyecto está desarrollado en **Visual Studio Code** utilizando la extensión **PlatformIO**.

**Librerías principales:**
* `WiFi.h` y `WiFiClientSecure.h`: Para la conexión a internet.
* `PubSubClient`: Para la comunicación con el broker MQTT.
* `PanelLan`: Librería oficial del fabricante para inicializar la matriz de la pantalla (`BOARD_SC05_X`).
* `LovyanGFX` (v1.1.12): Motor gráfico utilizado internamente por PanelLan para renderizar los colores y el texto.

## ⚙️ Configuración (Cómo usarlo)

Para hacer funcionar este proyecto, es necesario modificar las credenciales en el archivo `src/main.cpp`:

1.  **Datos de WiFi:**
    ```cpp
    const char* ssid = "TU_WIFI"; 
    const char* password = "TU_PASSWORD"; 
    ```
2.  **Datos de MQTT (HiveMQ):**
    ```cpp
    const char* mqtt_server = "TU_HOST_DE_HIVEMQ.s1.eu.hivemq.cloud"; 
    const char* mqtt_user = "tu_usuario";             
    const char* mqtt_password = "tu_password";  
    ```

## 🚀 Funcionamiento

Una vez que la placa está encendida y conectada al WiFi y a HiveMQ, el sistema se "suscribe" al topic `casa/luz`. 

Desde la consola web de HiveMQ (o cualquier cliente MQTT), se pueden enviar los siguientes mensajes:

* **Mensaje `ON`**: El ESP32 enciende el Pin 47 (retroiluminación), pinta el fondo de color azul y dibuja el texto **"¡HOLA MUNDO!"** en el centro de la pantalla.
* **Mensaje `OFF`**: El ESP32 pinta la pantalla de negro y apaga físicamente la luz de fondo para ahorrar energía.

## ⚠️ Nota sobre `platformio.ini`

El archivo `platformio.ini` de este proyecto incluye una configuración específica para forzar el modo de texto por USB del chip S3 y resolver conflictos de versiones entre las librerías gráficas. Es vital mantener esta estructura para que compile correctamente:

```ini
[env:esp32-s3-devkitc-1]
platform = espressif32
board = esp32-s3-devkitc-1
framework = arduino
monitor_speed = 115200
build_flags = 
	-D ARDUINO_USB_MODE=1
	-D ARDUINO_USB_CDC_ON_BOOT=1
lib_deps = 
	knolleary/PubSubClient
	smartpanle/PanelLan
	[https://github.com/lovyan03/LovyanGFX.git#1.1.12](https://github.com/lovyan03/LovyanGFX.git#1.1.12)
