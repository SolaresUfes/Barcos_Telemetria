#include <Arduino.h>
#include "NeoPixel.h"
#include "CONFIG.h"
#include "RECEPTOR.h"
#include "EMISSOR.h"


void setup() {
  Serial.begin(BAUD_SERIAL);
  delay(2000);

  LoRaConfig cfg;
  cfg.uartBaud    = LoRaUartBaud::Baud115200;
  cfg.airDataRate = LoRaAirDataRate::Rate62_5k;
  cfg.txPower     = LoRaTxPower::Level3_Low;
  if (LORA_configurar_modulo(cfg, true)) {
    LORA_ler_configuracao();   // imprime o que o módulo realmente tem
  }

  // reabre a serial do LoRa na mesma velocidade gravada no modulo
  Serial2.end();
  Serial2.begin(115200, SERIAL_8N1, RX_CONFIG, TX_CONFIG);
}

void loop() {
  if (Serial2.available()) {
    Serial.write(Serial2.read());
  }
}