#include <Arduino.h>
#include "NeoPixel.h"
#include "CONFIG.h"
#include "RECEPTOR.h"
#include "EMISSOR.h"



// RX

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



// TX

// volatile bool auxCaiu = false;
// void IRAM_ATTR auxDesceu() { auxCaiu = true; }

// int contador = 1;

// void setup() {
//   Serial.begin(BAUD_SERIAL);
//   delay(2000);

//   LoRaConfig cfg;
//   cfg.uartBaud    = LoRaUartBaud::Baud115200;
//   cfg.airDataRate = LoRaAirDataRate::Rate62_5k;
//   cfg.txPower     = LoRaTxPower::Level3_Low;

//   bool ok = LORA_configurar_modulo(cfg, false);
//   Serial.println(ok ? "MODULO RESPONDEU" : "MODULO NAO RESPONDEU");

//   Serial2.end();
//   Serial2.begin(115200, SERIAL_8N1, RX_CONFIG, TX_CONFIG);

//   LORA_iniciar_aux(AUX_CONFIG);
//   attachInterrupt(digitalPinToInterrupt(AUX_CONFIG), auxDesceu, FALLING);
// }

// void loop() {
//   LORA_aguardar_aux_livre(AUX_CONFIG, AUX_TIMEOUT_TX_MS);
//   auxCaiu = false;

//   Serial2.println("Pacote " + String(contador));
//   Serial2.flush();
//   delay(100);

//   Serial.print("Pacote " + String(contador));
//   if (!auxCaiu)
//     Serial.println(" -> SEM REACAO do modulo (AUX nao desceu)");
//   else if (digitalRead(AUX_CONFIG) == LOW)
//     Serial.println(" -> AUX preso em BAIXO");
//   else
//     Serial.println(" -> modulo reagiu (AUX desceu e subiu)");

//   contador++;
//   delay(1000);
// }