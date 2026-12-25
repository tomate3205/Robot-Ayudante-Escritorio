# Asistente de Escritorio Inteligente (ESP32)

Compañero de escritorio basado en **ESP32** desarrollado en **C++ (Arduino Framework)** que combina una interfaz expresiva en pantalla **OLED SSD1306**, monitoreo ambiental (**DHT11**) e integración en tiempo real con **Google Calendar**.

## Demo

[![Ver video del asistente de escritorio funcionando](https://img.youtube.com/vi/EVWx6uQl-nI/maxresdefault.jpg)](https://youtu.be/EVWx6uQl-nI)

## Características principales

* **Interfaz animada en OLED:** Expresiones faciales dinámicas (despierto, cerrando ojos, dormido con animación de respiración y despertando) dibujadas con gráficos vectoriales (`Adafruit_GFX` / `Adafruit_SSD1306`).
* **Monitoreo ambiental:** Lectura de temperatura y humedad ambiente en tiempo real mediante sensor **DHT11**.
* **Integración con Google Calendar:** Conexión vía Wi-Fi y HTTPS a Google Apps Script para consultar y mostrar el próximo evento, con fecha y hora divididas en pantalla.
* **Sincronización horaria:** Ajuste automático de fecha y hora mediante servidor **NTP** (zona horaria Chile `CLT4CLST`).
* **Cambio de pantalla manual y automático:** Rotación automática entre los 3 modos (cara animada, clima y calendario) o cambio instantáneo mediante pulsador con anti-rebote.

## Componentes y conexión (Pinout)
<img width="649" height="603" alt="image" src="https://github.com/user-attachments/assets/7d97ff7a-921e-4883-b98d-e044e61fcda5" />


| Componente | Pin del componente | Pin en ESP32 | Notas |
| :--- | :--- | :--- | :--- |
| **Pantalla OLED SSD1306 (I2C)** | `VCC` | `3V3` | Alimentación 3.3V |
| | `GND` | `GND` | Tierra |
| | `SDA` | `GPIO 21` | Datos I2C (dirección `0x3C`) |
| | `SCL` | `GPIO 22` | Reloj I2C |
| **Sensor DHT11** | `VCC` | `3V3` | Alimentación 3.3V |
| | `GND` | `GND` | Tierra |
| | `DATA` | `GPIO 4` | Lectura digital de temperatura y humedad |
| **Pulsador** | Terminal 1 | `GPIO 19` | Configurado con `INPUT_PULLUP` interno |
| | Terminal 2 | `GND` | Tierra (activo en nivel `LOW`) |

## Librerías utilizadas

* `Adafruit_GFX`
* `Adafruit_SSD1306`
* `DHT sensor library` / `Adafruit Unified Sensor`
* `ArduinoJson`
* `WiFi` / `HTTPClient` / `WiFiClientSecure` / `time.h` (incluidas en el core de ESP32)

## Cómo compilar y ejecutar

1. Clona este repositorio.
2. Abre la carpeta del proyecto en **VS Code** con **PlatformIO**.
3. En `src/main.cpp`, reemplaza `TU_WIFI`, `TU_PASSWORD` y `TU_URL_GOOGLE_APPS_SCRIPT` por tus credenciales reales.
4. Compila y sube el firmware a tu placa **ESP32**.
