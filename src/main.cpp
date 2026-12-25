#include <Arduino.h>
#include <DHT.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <WiFi.h>
#include <ArduinoJson.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <time.h>

const char* ssid= "TU_WIFI";
const char* password= "TU_PASSWORD";
const char* urlCalendario= "TU_URL_GOOGLE_APPS_SCRIPT";
const int pinDHT=4;
const int pulsador=19;
const int anchoPantalla= 128;
const int altoPantalla= 64;
const int oledReset=-1;
const uint8_t DIRECCION_I2C = 0x3C;
const int sdasensor=21;
const int sclsensor=22;
const int primeraDuracion=20000;
const int segundaDuracion=10000;
const int terceraDuracion=10000;
#define SENSOR DHT11
bool pulsadorantes= true;
int nEstado= 0;
String proxEvento= "Cargando...";
String proxFecha= "";
String proxHora= "N/A";

Adafruit_SSD1306 oled(anchoPantalla, altoPantalla, &Wire, oledReset);

DHT dht(pinDHT, SENSOR);
unsigned long tiempoanterior=0;
unsigned long tiemporebote=0;
unsigned long actualizarCalendario=0;
unsigned long actualtres=0;
const unsigned long intervalo=2000;
bool ojoscerrados= false;

void conectarInternet() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  Serial.print("Conectando al Wifi");

  int intentos=0;
  while (WiFi.status() != WL_CONNECTED && intentos<20) {
    delay(500);
    Serial.print(".");
    intentos ++;
  }

  if(WiFi.status() == WL_CONNECTED) {
    Serial.println("\nConectado! IP: " + WiFi.localIP().toString());
  }
  else {
    Serial.println("\nNo se pudo conectar al Wifi");
  }
}

String formatearFecha(String fechaRaw) {
  const char* meses[] = {"", "Ene", "Feb", "Mar", "Abr", "May", "Jun",
                             "Jul", "Ago", "Sep", "Oct", "Nov", "Dic"};
  int dia = 0, mes = 0;

  if (fechaRaw.length() >= 10 && fechaRaw.charAt(4) == '-') {
    mes = fechaRaw.substring(5, 7).toInt();
    dia = fechaRaw.substring(8, 10).toInt();
  }
  else if (fechaRaw.length() >= 5 && (fechaRaw.charAt(2) == '/' || fechaRaw.charAt(2) == '-')) {
    dia = fechaRaw.substring(0, 2).toInt();
    mes = fechaRaw.substring(3, 5).toInt();
  }

  if (mes >= 1 && mes <= 12 && dia >= 1 && dia <= 31) {
    return String(dia) + " " + meses[mes];
  }
  return fechaRaw;
}

void Calendario() {
  if(WiFi.status() == WL_CONNECTED) {
    WiFiClientSecure client;
    client.setInsecure();
    HTTPClient http;
    http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
    http.begin(client, urlCalendario);
    int codigorespuesta= http.GET();
    Serial.print("Codigo respuesta: ");
    Serial.println(codigorespuesta);
    if(codigorespuesta==200) {
      String respuesta= http.getString();
      Serial.println("Texto completo recibido: ");
      Serial.print(respuesta);
      JsonDocument doc;
      DeserializationError error=deserializeJson(doc, respuesta);
      if(error) {
        Serial.print("Error al leer el documento: ");
        Serial.println(error.c_str());
      }
      else {
        const int Eventos= doc["count"];
        if(Eventos > 0){
          proxEvento= doc["events"][0]["title"].as<String>();
          String fechaRaw= doc["events"][0]["date"].as<String>();
          proxFecha= formatearFecha(fechaRaw);
          proxHora= doc["events"][0]["time"].as<String>();
        }
        else {
          proxEvento= "No hay eventos cercanos";
          proxFecha= "";
          proxHora= "";
        }
      }
    }
    http.end();
  }
}

void mostrarCalendario() {
  oled.clearDisplay();
  oled.setTextColor(SSD1306_WHITE);

  int16_t x1, y1;
  uint16_t w, h;

  oled.setTextSize(1);
  const char* titulo = "PROXIMO EVENTO";
  oled.getTextBounds(titulo, 0, 0, &x1, &y1, &w, &h);
  oled.setCursor((anchoPantalla - w) / 2, 2);
  oled.print(titulo);

  oled.drawLine(10, 13, anchoPantalla - 10, 13, SSD1306_WHITE);

  if (proxEvento.length() <= 10) {
    oled.setTextSize(2);
    oled.getTextBounds(proxEvento, 0, 0, &x1, &y1, &w, &h);
    oled.setCursor((anchoPantalla - w) / 2, 20);
  } else {
    oled.setTextSize(1);
    oled.getTextBounds(proxEvento, 0, 0, &x1, &y1, &w, &h);
    int posX = (w < anchoPantalla) ? (anchoPantalla - w) / 2 : 0;
    oled.setCursor(posX, 22);
  }
  oled.println(proxEvento);

  if (proxFecha != "" || proxHora != "") {
    oled.drawLine(10, 40, anchoPantalla - 10, 40, SSD1306_WHITE);
    oled.drawLine(64, 43, 64, 61, SSD1306_WHITE);

    oled.setTextSize(1);
    oled.getTextBounds(proxFecha, 0, 0, &x1, &y1, &w, &h);
    oled.setCursor((64 - w) / 2, 49);
    oled.print(proxFecha);

    oled.setTextSize(1);
    oled.getTextBounds(proxHora, 0, 0, &x1, &y1, &w, &h);
    oled.setCursor(64 + (64 - w) / 2, 49);
    oled.print(proxHora);
  }

  oled.display();
}

void dibujarHoraEsquina() {
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo, 10)) {
    return;
  }

  char horaStr[6];
  strftime(horaStr, sizeof(horaStr), "%H:%M", &timeinfo);

  oled.setTextSize(1);
  oled.setTextColor(SSD1306_WHITE);
  oled.setCursor(96, 0);
  oled.print(horaStr);
}

void datosDHT() {
  if(millis()-tiempoanterior >= intervalo) {
    tiempoanterior=millis();
    float Temperatura= dht.readTemperature();
    float Humedad= dht.readHumidity();
    if (isnan(Temperatura) || isnan(Humedad)) {
      Serial.println("Error de lectura DHT");
      return;
    }
    oled.clearDisplay();
    oled.setTextColor(SSD1306_WHITE);

    oled.setTextSize(1);
    oled.setCursor(0, 8);
    oled.print("Temp:");

    oled.setTextSize(2);
    oled.setCursor(0, 20);
    oled.print(Temperatura, 1);
    oled.print(" C");

    oled.setTextSize(1);
    oled.setCursor(0, 42);
    oled.print("Humedad:");

    oled.setTextSize(2);
    oled.setCursor(0, 50);
    oled.print(Humedad, 1);
    oled.print(" %");
    dibujarHoraEsquina();
    oled.display();
  }
}

enum EstadoCara { DESPIERTO, CERRANDO_OJOS, DORMIDO, DESPERTANDO };
EstadoCara estadoCara = DESPIERTO;
unsigned long tiempoEstado = 0;
unsigned long tiempoFrame = 0;
int pasoAnimacion = 0;

void dibujarcara(bool ojoscerrados) {
  oled.clearDisplay();
}

void dibujarRubor() {
  oled.drawLine(14, 45, 16, 41, SSD1306_WHITE);
  oled.drawLine(18, 45, 20, 41, SSD1306_WHITE);
  oled.drawLine(22, 45, 24, 41, SSD1306_WHITE);

  oled.drawLine(104, 45, 106, 41, SSD1306_WHITE);
  oled.drawLine(108, 45, 110, 41, SSD1306_WHITE);
  oled.drawLine(112, 45, 114, 41, SSD1306_WHITE);
}

void dibujarOjosBase(int radioPupila) {
  oled.fillCircle(38, 28, 17, SSD1306_WHITE);
  oled.fillCircle(38, 29, radioPupila, SSD1306_BLACK);
  oled.fillCircle(34, 25, 3, SSD1306_WHITE);
  oled.fillCircle(41, 32, 1, SSD1306_WHITE);

  oled.fillCircle(90, 28, 17, SSD1306_WHITE);
  oled.fillCircle(90, 29, radioPupila, SSD1306_BLACK);
  oled.fillCircle(86, 25, 3, SSD1306_WHITE);
  oled.fillCircle(93, 32, 1, SSD1306_WHITE);
}

void actualizarCara() {
  unsigned long ahora = millis();

  switch (estadoCara) {
    case DESPIERTO:
      if (ahora - tiempoEstado >= 4000) {
        estadoCara = CERRANDO_OJOS;
        tiempoEstado = ahora;
        pasoAnimacion = 0;
      }
      break;

    case CERRANDO_OJOS:
      if (ahora - tiempoFrame >= 80) {
        tiempoFrame = ahora;
        pasoAnimacion += 4;
        if (pasoAnimacion >= 34) {
          estadoCara = DORMIDO;
          tiempoEstado = ahora;
          pasoAnimacion = 0;
        }
      }
      break;

    case DORMIDO:
      if (ahora - tiempoFrame >= 120) {
        tiempoFrame = ahora;
        pasoAnimacion++;
      }
      if (ahora - tiempoEstado >= 2000) {
        estadoCara = DESPERTANDO;
        tiempoEstado = ahora;
      }
      break;

    case DESPERTANDO:
      if (ahora - tiempoEstado >= 600) {
        estadoCara = DESPIERTO;
        tiempoEstado = ahora;
      }
      break;
  }

  oled.clearDisplay();

  if (estadoCara == DESPIERTO) {
    dibujarOjosBase(10);
    oled.drawLine(26, 11, 38, 8, SSD1306_WHITE);
    oled.drawLine(38, 8, 48, 11, SSD1306_WHITE);
    oled.drawLine(79, 11, 89, 8, SSD1306_WHITE);
    oled.drawLine(89, 8, 101, 11, SSD1306_WHITE);
    oled.drawCircleHelper(64, 46, 6, 4 | 8, SSD1306_WHITE);
  }
  else if (estadoCara == CERRANDO_OJOS) {
    dibujarOjosBase(10);
    oled.fillRect(18, 10, 92, pasoAnimacion, SSD1306_BLACK);
    oled.drawLine(21, 10 + pasoAnimacion, 55, 10 + pasoAnimacion, SSD1306_WHITE);
    oled.drawLine(73, 10 + pasoAnimacion, 107, 10 + pasoAnimacion, SSD1306_WHITE);
    oled.drawCircleHelper(64, 46, 5, 4 | 8, SSD1306_WHITE);
  }
  else if (estadoCara == DORMIDO) {
    oled.fillRoundRect(22, 30, 32, 4, 2, SSD1306_WHITE);
    oled.fillRoundRect(74, 30, 32, 4, 2, SSD1306_WHITE);

    oled.drawCircle(64, 52, 2, SSD1306_WHITE);

    int ciclo = pasoAnimacion % 10;
    int radioGlobo = (ciclo < 5) ? (3 + ciclo) : (12 - ciclo);
    int cx = 64 + radioGlobo;
    int cy = 38 + (radioGlobo / 2);

    oled.fillCircle(cx, cy, radioGlobo, SSD1306_BLACK);
    oled.drawCircle(cx, cy, radioGlobo, SSD1306_WHITE);
    if (radioGlobo >= 5) {
      oled.drawPixel(cx - radioGlobo / 2, cy - radioGlobo / 2, SSD1306_WHITE);
      oled.drawPixel(cx - radioGlobo / 2 + 1, cy - radioGlobo / 2, SSD1306_WHITE);
    }
  }
  else if (estadoCara == DESPERTANDO) {
    dibujarOjosBase(5);
    oled.drawLine(24, 11, 38, 8, SSD1306_WHITE);
    oled.drawLine(38, 8, 50, 11, SSD1306_WHITE);
    oled.drawLine(78, 11, 90, 8, SSD1306_WHITE);
    oled.drawLine(90, 8, 104, 11, SSD1306_WHITE);
    oled.drawCircle(64, 50, 4, SSD1306_WHITE);
  }

  dibujarRubor();
  dibujarHoraEsquina();
  oled.display();
}

void setup() {
  pinMode(pulsador, INPUT_PULLUP);
  Serial.begin(115200);
  delay(1000);
  dht.begin();
  Serial.println("Inicio de lecturas");
  Wire.begin(sdasensor, sclsensor);
  if (!oled.begin(SSD1306_SWITCHCAPVCC, DIRECCION_I2C)) {
    Serial.println("Error: no se encontró la pantalla OLED");
    while (true);
  }
  oled.ssd1306_command(SSD1306_SETCONTRAST);
  oled.ssd1306_command(50);

  oled.ssd1306_command(0xD9);
  oled.ssd1306_command(0x22);

  oled.ssd1306_command(0xDB);
  oled.ssd1306_command(0x20);
  tiempoEstado=millis();
  actualizarCara();
  conectarInternet();
  configTzTime("CLT4CLST,M9.1.6/24,M4.1.6/24", "pool.ntp.org", "time.nist.gov");
  Calendario();
  actualtres=millis();
  actualizarCalendario=millis();
}

void loop() {
  if(nEstado==0) {
    actualizarCara();
    if(millis()-actualtres > primeraDuracion) {
      actualtres=millis();
      nEstado=1;
    }
  }

  if(nEstado==1) {
    datosDHT();
    if(millis()-actualtres > segundaDuracion) {
      actualtres=millis();
      nEstado=2;
    }
  }

  if(nEstado==2) {
    mostrarCalendario();
    if(millis()-actualtres > terceraDuracion) {
      nEstado=0;
      actualtres=millis();
    }
  }

  bool estadoactual = digitalRead(pulsador);
  if (estadoactual == LOW && pulsadorantes == HIGH && millis() - tiemporebote >= 200) {
    tiemporebote = millis();
    actualtres = millis();
    if(nEstado==0) {
      nEstado=1;
    }
    else if(nEstado==1) {
      nEstado=2;
    }
    else {
      nEstado=0;
    }
  }
  pulsadorantes = estadoactual;

  if(millis()-actualizarCalendario >= 600000) {
    actualizarCalendario= millis();
    Calendario();
  }
}