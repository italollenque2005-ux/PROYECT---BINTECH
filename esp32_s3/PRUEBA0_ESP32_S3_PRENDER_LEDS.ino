#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "ITALO Valente";
const char* password = "180820232Un1";
unsigned long ultimoComando = 0;
const unsigned long tiempoTimeout = 2000; // 2 segundos

WebServer server(80);

const int ledBotella = 4;   // cambia por tu pin
const int ledLata = 17;      // cambia por tu pin


void handleControl() {
  if (server.hasArg("estado")) {

    ultimoComando = millis();  // ← registramos último comando

    String estado = server.arg("estado");

    if (estado == "0") {
      digitalWrite(ledBotella, LOW);
      digitalWrite(ledLata, LOW);
    }
    else if (estado == "1") {
      digitalWrite(ledBotella, HIGH);
      digitalWrite(ledLata, LOW);
    }
    else if (estado == "2") {
      digitalWrite(ledBotella, LOW);
      digitalWrite(ledLata, HIGH);
    }
    else if (estado == "3") {
      digitalWrite(ledBotella, HIGH);
      digitalWrite(ledLata, HIGH);
    }

    server.send(200, "text/plain", "OK");
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(ledBotella, OUTPUT);
  pinMode(ledLata, OUTPUT);

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nConectado!");
  Serial.println(WiFi.localIP());

  server.on("/control", handleControl);
  server.begin();
}

void loop() {
  server.handleClient();

  // Si pasa mucho tiempo sin recibir comando → apagar LEDs
  if (millis() - ultimoComando > tiempoTimeout) {
    digitalWrite(ledBotella, LOW);
    digitalWrite(ledLata, LOW);
  }
}
