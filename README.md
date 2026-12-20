# Regador Automático com ESP32, MQTT e Node-RED

Protótipo acadêmico de monitoramento da umidade do solo e acionamento de irrigação para uma planta, desenvolvido com ESP32, sensor capacitivo, MQTT e Node-RED.

## Sobre o projeto

O ESP32 realiza a leitura de um sensor capacitivo de umidade do solo e publica os valores por MQTT. O broker Eclipse Mosquitto recebe as mensagens e permite a integração com o Node-RED, utilizado para visualizar as leituras em um dashboard e enviar comandos de acionamento.

O projeto reúne montagem eletrônica, programação embarcada, comunicação em rede e integração entre hardware e software.

## Tecnologias e componentes

### Hardware
- ESP32 DevKit / ESP32-WROOM-32
- Sensor capacitivo de umidade do solo V1.2
- Transistor NPN 2N2222
- Módulo relé de 5 V
- Mini bomba submersível de 5 V
- Protoboard e jumpers

### Software
- C++ / Arduino
- Wi-Fi
- MQTT
- Eclipse Mosquitto
- Node-RED
- FlowFuse Dashboard

## Funcionamento

1. O sensor capacitivo fornece uma leitura analógica ao ESP32.
2. O ESP32 calcula a média de dez leituras e publica o valor bruto no tópico `horta/umidade`.
3. O Mosquitto atua como broker MQTT.
4. O Node-RED recebe os dados, converte a leitura para uma escala percentual experimental e apresenta as informações no dashboard.
5. O dashboard pode enviar comandos pelo tópico `horta/bomba/comando`.
6. O firmware recebe os comandos `1` (ligar) e `0` (desligar) e controla a saída do circuito de acionamento.

## Firmware

O código está em [`firmware/regador_automatico.ino`](firmware/regador_automatico.ino).

Antes de gravar o programa no ESP32, configure no início do arquivo:

- `SEU_WIFI`: nome da rede Wi-Fi.
- `SUA_SENHA`: senha da rede.
- `SEU_IP_DO_BROKER`: endereço IPv4 do computador que executa o Mosquitto.

O ESP32 e o computador que hospeda o broker precisam estar conectados à mesma rede local. Não use `localhost` ou `127.0.0.1` como endereço do broker no ESP32.

### Bibliotecas necessárias

- `WiFi` (incluída no pacote ESP32 para Arduino).
- `PubSubClient` (instalada pelo Gerenciador de Bibliotecas da Arduino IDE).

## Tópicos MQTT

| Tópico | Direção | Finalidade |
|---|---|---|
| `horta/umidade` | ESP32 → broker | Publicação da leitura bruta do sensor |
| `horta/bomba/comando` | dashboard → ESP32 | Comandos de acionamento e desligamento |

Payloads de comando:
- `1`: solicita ligar a bomba.
- `0`: solicita desligar a bomba.

## Limitações conhecidas

- A porcentagem exibida no dashboard é uma estimativa experimental, não uma medição calibrada de teor de água.
- A lógica de decisão automática por umidade apresentada como proposta na documentação não está implementada localmente neste firmware.
- O firmware possui um temporizador nominal de desligamento de 3 segundos, mas as rotinas de reconexão Wi-Fi/MQTT utilizam laços bloqueantes. Por isso, esse temporizador não deve ser tratado como uma proteção de segurança certificada ou garantida em qualquer falha de conexão.
- O acionamento físico da bomba precisa ser validado novamente antes de qualquer uso contínuo.
- A bomba utiliza alimentação externa adequada; não deve ser alimentada diretamente por um pino do ESP32.
- A configuração MQTT utilizada nos testes foi experimental. Para uso fora de uma rede controlada, configure autenticação, autorização e proteção de rede.

## Documentação

O artigo técnico completo em PDF deve ser colocado em `docs/artigo-projeto.pdf`.

## Estrutura do repositório

```text
regador-automatico-esp32/
├── README.md
├── docs/
│   └── artigo-projeto.pdf
└── firmware/
    └── regador_automatico.ino
```

## Contexto

Projeto acadêmico desenvolvido no contexto de Ciência da Computação (2026.2).
