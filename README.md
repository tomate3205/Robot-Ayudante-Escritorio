# Asistente de Escritorio Inteligente (ESP32)
#demo
[![Ver video del asistente de escritorio funcionando](https://img.youtube.com/vi/EVWx6uQl-nI/maxresdefault.jpg)](https://youtu.be/EVWx6uQl-nI)

Compañero de escritorio basado en **ESP32** desarrollado en **C++ (Arduino Framework)** que combina una interfaz expresiva en pantalla **OLED SSD1306**, monitoreo ambiental (**DHT22**) e integración en tiempo real con **Google Calendar**.

## Características principales

* **Interfaz animada en OLED:** Expresiones faciales dinámicas dibujadas con gráficos vectoriales (`Adafruit_GFX` / `Adafruit_SSD1306`).
* **Monitoreo ambiental:** Lectura de temperatura y humedad ambiente mediante sensor **DHT22**.
* **Integración con Google Calendar:** Conexión vía Wi-Fi y HTTPS para consultar y mostrar próximos eventos en pantalla.
* **Sincronización horaria:** Ajuste automático de fecha y hora mediante servidor **NTP**.

## Librerías utilizadas

* `Adafruit_GFX`
* `Adafruit_SSD1306`
* `DHT sensor library` / `Adafruit Unified Sensor`
* `ArduinoJson`
* `WiFi` / `HTTPClient` (incluidas en el core de ESP32)

## Cómo compilar y ejecutar

1. Clona este repositorio.
2. Abre la carpeta en **VS Code** con **PlatformIO**.
3. Configura tus credenciales de Wi-Fi y endpoint de Google Calendar antes de compilar.
4. Sube el firmware a tu placa **ESP32**.
