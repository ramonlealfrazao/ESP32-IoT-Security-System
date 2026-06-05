#include <Arduino.h>
#include <WiFi.h>

// ==========================
// CONFIGURAÇÕES WIFI
// ==========================
const char* ssid = "Dispositivo_Seguro_CESAR";
const char* password = "seguranca123";

// ==========================
// PINOS DOS LEDs
// ==========================
const int LED_VERDE    = 32; // Conexão autorizada
const int LED_AMARELO  = 18; // Aguardando conexão
const int LED_VERMELHO = 26; // Bloqueio de segurança

// ==========================
// ANTI BRUTE FORCE
// ==========================
const unsigned long TEMPO_LIMITE_DEFESA = 60000; // 60 segundos

unsigned long tempoInicial = 0;
bool defesaAtivada = false;
bool clienteConectado = false;

// ==========================
// FUNÇÕES AUXILIARES
// ==========================

void apagarTodosLEDs() {
    digitalWrite(LED_VERDE, LOW);
    digitalWrite(LED_AMARELO, LOW);
    digitalWrite(LED_VERMELHO, LOW);
}

void estadoAguardandoConexao() {
    digitalWrite(LED_VERDE, LOW);
    digitalWrite(LED_AMARELO, HIGH);
    digitalWrite(LED_VERMELHO, LOW);
}

void estadoConectado() {
    digitalWrite(LED_VERDE, HIGH);
    digitalWrite(LED_AMARELO, LOW);
    digitalWrite(LED_VERMELHO, LOW);
}

void estadoBloqueado() {

    digitalWrite(LED_VERDE, LOW);
    digitalWrite(LED_AMARELO, LOW);

    // Pisca o LED vermelho
    for (int i = 0; i < 10; i++) {
        digitalWrite(LED_VERMELHO, HIGH);
        delay(150);

        digitalWrite(LED_VERMELHO, LOW);
        delay(150);
    }

    // Mantém vermelho aceso
    digitalWrite(LED_VERMELHO, HIGH);
}

// ==========================
// SETUP
// ==========================

void setup() {

    Serial.begin(115200);
    delay(1000);

    Serial.println("\n==================================");
    Serial.println(" SISTEMA IOT SEGURO - CESAR");
    Serial.println("==================================");

    pinMode(LED_VERDE, OUTPUT);
    pinMode(LED_AMARELO, OUTPUT);
    pinMode(LED_VERMELHO, OUTPUT);

    // Teste dos LEDs
    apagarTodosLEDs();

    digitalWrite(LED_VERDE, HIGH);
    delay(300);

    digitalWrite(LED_VERDE, LOW);
    digitalWrite(LED_AMARELO, HIGH);
    delay(300);

    digitalWrite(LED_AMARELO, LOW);
    digitalWrite(LED_VERMELHO, HIGH);
    delay(300);

    apagarTodosLEDs();

    // Inicia AP
    WiFi.mode(WIFI_AP);
    WiFi.softAP(ssid, password);

    Serial.print("SSID: ");
    Serial.println(ssid);

    Serial.println("Sistema aguardando conexão...");
    Serial.println("Proteção Anti-Brute Force: 60 segundos");

    tempoInicial = millis();

    // Estado inicial
    estadoAguardandoConexao();
}

// ==========================
// LOOP PRINCIPAL
// ==========================

void loop() {

    if (defesaAtivada) {
        return;
    }

    int dispositivosConectados = WiFi.softAPgetStationNum();

    // --------------------------
    // CLIENTE CONECTADO
    // --------------------------
    if (dispositivosConectados > 0) {

        if (!clienteConectado) {

            clienteConectado = true;

            Serial.println("\n[INFO] Cliente conectado com sucesso.");
            Serial.println("[INFO] Sistema operando normalmente.");

            estadoConectado();
        }

        return;
    }

    // --------------------------
    // AGUARDANDO CONEXÃO
    // --------------------------
    estadoAguardandoConexao();

    // --------------------------
    // TEMPO ESGOTADO
    // --------------------------
    if (millis() - tempoInicial >= TEMPO_LIMITE_DEFESA) {

        defesaAtivada = true;

        Serial.println("\n==================================");
        Serial.println(" ALERTA DE SEGURANÇA");
        Serial.println("==================================");
        Serial.println("Tempo limite excedido.");
        Serial.println("Possível tentativa de Brute Force.");
        Serial.println("Desativando interface Wi-Fi...");

        WiFi.softAPdisconnect(true);

        estadoBloqueado();

        Serial.println("Sistema isolado e protegido.");
    }

    delay(500);
}
