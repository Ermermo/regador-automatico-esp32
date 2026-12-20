#include <WiFi.h>
#include <PubSubClient.h>

// CONFIGURACAO DA REDE
const char* ssid = "SEU_WIFI";
const char* password = "SUA_SENHA";

// CONFIGURACAO MQTT
const char* mqtt_server = "SEU_IP_DO_BROKER";
const int mqtt_port = 1883;

const char* topico_umidade = "horta/umidade";
const char* topico_comando = "horta/bomba/comando";

// PINOS
const int PINO_SENSOR = 39;  // VN / GPIO39
const int PINO_RELE = 23;

// TEMPORIZADORES
const unsigned long TEMPO_MAXIMO_BOMBA = 3000;
const unsigned long INTERVALO_LEITURA = 2000;

WiFiClient espClient;
PubSubClient client(espClient);

unsigned long tempoBomba = 0;
unsigned long ultimaLeitura = 0;

bool bombaLigada = false;

// LEITURA MEDIA DO SENSOR
int lerUmidade() {
    long soma = 0;

    for (int i = 0; i < 10; i++) {
        soma += analogRead(PINO_SENSOR);
        delay(10);
    }

    return soma / 10;
}

// CONTROLE DA BOMBA
void ligarBomba() {
    digitalWrite(PINO_RELE, HIGH);
    bombaLigada = true;
    tempoBomba = millis();

    Serial.println("BOMBA LIGADA");
}

void desligarBomba() {
    digitalWrite(PINO_RELE, LOW);
    bombaLigada = false;

    Serial.println("BOMBA DESLIGADA");
}

// RECEBIMENTO DE COMANDOS MQTT
void callback(char* topic, byte* payload, unsigned int length) {
    String comando = "";

    for (unsigned int i = 0; i < length; i++) {
        comando += (char)payload[i];
    }

    if (String(topic) == topico_comando) {
        if (comando == "1") {
            ligarBomba();
        } else if (comando == "0") {
            desligarBomba();
        }
    }
}

// CONEXAO WIFI
void conectarWiFi() {
    WiFi.begin(ssid, password);

    Serial.print("Conectando ao Wi-Fi");

    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }

    Serial.println("\nWi-Fi conectado");
    Serial.println(WiFi.localIP());
}

// CONEXAO MQTT
void reconectarMQTT() {
    while (!client.connected()) {
        Serial.print("Conectando ao MQTT...");

        if (client.connect("ESP32-Horta")) {
            Serial.println(" conectado!");
            client.subscribe(topico_comando);
        } else {
            Serial.print("Falha: ");
            Serial.println(client.state());
            delay(2000);
        }
    }
}

void setup() {
    Serial.begin(115200);

    pinMode(PINO_RELE, OUTPUT);
    digitalWrite(PINO_RELE, LOW);

    analogReadResolution(12);

    conectarWiFi();

    client.setServer(mqtt_server, mqtt_port);
    client.setCallback(callback);
}

void loop() {
    if (WiFi.status() != WL_CONNECTED) {
        conectarWiFi();
    }

    if (!client.connected()) {
        reconectarMQTT();
    }

    client.loop();

    // PUBLICACAO DA LEITURA DO SENSOR
    if (millis() - ultimaLeitura >= INTERVALO_LEITURA) {
        ultimaLeitura = millis();

        int leitura = lerUmidade();

        char mensagem[10];
        snprintf(mensagem, sizeof(mensagem), "%d", leitura);

        client.publish(topico_umidade, mensagem);

        Serial.print("Leitura do sensor: ");
        Serial.println(leitura);
    }

    // TEMPORIZADOR DE DESLIGAMENTO DA BOMBA
    if (bombaLigada &&
        millis() - tempoBomba >= TEMPO_MAXIMO_BOMBA) {
        desligarBomba();
    }
}
