# Sistema de Monitoramento de Temperatura com Alerta Sonoro (ESP32 + DHT11)

Este é o meu primeiro projeto de eletrônica e sistemas embarcados! Desenvolvi um sistema de monitoramento de temperatura e umidade em tempo real utilizando o microcontrolador ESP32, um sensor DHT11 e um alarme sonoro com buzzer ativo.

Quando a temperatura ambiente ultrapassa o limite de **32 °C**, o sistema dispara automaticamente um alerta sonoro contínuo e envia os logs de leitura via comunicação serial.

---

## 🛠️ Componentes Utilizados

- **Microcontrolador:** ESP32 DevKit v1 (30 pinos)
- **Sensor:** Módulo DHT11 (Temperatura e Umidade)
- **Atuador:** Buzzer Ativo (5V/3.3V)
- **Prototipagem:** Protoboard e Cabos Jumpers (Macho-Macho / Macho-Fêmea)

---

## 🔌 Eschema de Ligações (Pinagem)

| Componente | Pino do Componente | Pino no ESP32 | Função |
|---|---|---|---|
| **DHT11** | `S` (Sinal) | GPIO 4 | Leitura de Dados |
| **DHT11** | Pino Central (`+`) | 3V3 (ou 5V) | Alimentação |
| **DHT11** | `-` (GND) | Barramento GND | Terra |
| **Buzzer Ativo** | `+` (Sinal) | GPIO 18 | Controle do Alarme |
| **Buzzer Ativo** | `-` (GND) | Barramento GND | Terra |

> **Nota de montagem:** O barramento negativo da protoboard (linha azul) foi utilizado como ponto comum de GND para todos os componentes.

---

## 💻 Código Fonte

O projeto foi desenvolvido em C++ na **Arduino IDE**, utilizando as bibliotecas `DHT sensor library` e `Adafruit Unified Sensor`.

```cpp
#include "DHT.h"

// Definições de Pinos
#define DHTPIN 4
#define DHTTYPE DHT11
#define BUZZER_PIN 18

// Limite de temperatura para acionamento do alarme (°C)
const float TEMP_LIMITE = 32.0;

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(115200);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW); // Alarme inicia desligado

  dht.begin();
  Serial.println("--- Sistema de Monitoramento Iniciado ---");
}

void loop() {
  delay(2000); // Intervalo de leitura recomendado para o DHT11

  float umidade = dht.readHumidity();
  float temperatura = dht.readTemperature();

  // Tratamento de erros de leitura
  if (isnan(umidade) || isnan(temperatura)) {
    Serial.println("[ERRO] Falha ao ler o sensor DHT11! Verifique as conexões.");
    digitalWrite(BUZZER_PIN, LOW);
    return;
  }

  // Exibição dos dados no Monitor Serial
  Serial.print("Umidade: ");
  Serial.print(umidade, 1);
  Serial.print("%  |  Temperatura: ");
  Serial.print(temperatura, 1);
  Serial.println(" °C");

  // Lógica do alarme
  if (temperatura > TEMP_LIMITE) {
    digitalWrite(BUZZER_PIN, HIGH);
    Serial.println("⚠️ ALERTA: Temperatura limite ultrapassada!");
  } else {
    digitalWrite(BUZZER_PIN, LOW);
  }
}
