#include "DHT.h"

// Configuração do DHT11
#define DHTPIN 4
#define DHTTYPE DHT11

// Configuração do Buzzer Ativo
#define BUZZER_PIN 18

// Limite de temperatura para acionar o alarme
const float TEMP_LIMITE = 32.0;

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(115200);

  // Configura o pino do buzzer como saída digital
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW); // Garante que o alarme inicie desligado

  dht.begin();
  Serial.println("Monitoramento de Temperatura iniciado...");
}

void loop() {
  delay(2000); // Aguarda intervalo de leitura do sensor

  float umidade = dht.readHumidity();
  float temperatura = dht.readTemperature();

  // Tratamento de falha de leitura
  if (isnan(umidade) || isnan(temperatura)) {
    Serial.println("Falha ao ler o sensor DHT11! Verifique as conexoes.");
    digitalWrite(BUZZER_PIN, LOW); // Desliga o buzzer se houver erro de leitura
    return;
  }

  // Exibe as leituras no Monitor Serial
  Serial.print("Umidade: ");
  Serial.print(umidade, 1);
  Serial.print("%  |  Temp: ");
  Serial.print(temperatura, 1);
  Serial.println(" °C");

  // Lógica de controle do alarme
  if (temperatura > TEMP_LIMITE) {
    digitalWrite(BUZZER_PIN, HIGH); // Liga o buzzer ativo (apito continuo)
    Serial.println("ALERTA: Temperatura critica ultrapassada!");
  } else {
    digitalWrite(BUZZER_PIN, LOW);  // Desliga o buzzer
  }
}
