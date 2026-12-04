#include <Arduino.h>
#include "NeoPixel.h"
#include "CONFIG.h"
#include "RECEPTOR.h"
#include "EMISSOR.h"

// // /////////////////////////////////////////////
// /*                 RECEPTOR               */
// void setup(){
//     Serial.begin(BAUD_SERIAL);
//     LORA_iniciar_modulo_receptor();
    
//     LoRaConfig cfg;
//     cfg.uartBaud          = LoRaUartBaud::Baud115200;
//     cfg.enablePacketRssi  = true;
//     cfg.enableAmbientRssi = true;
//     cfg.address           = 0x0000;
//     cfg.airDataRate       = LoRaAirDataRate::Rate62_5k; // Mais velocidade, menos alcance
//     cfg.txPower           = LoRaTxPower::Level3_Low;   // 21 dBm de potência (versão 30 dBm)
//     if (LORA_configurar_modulo(cfg, true)) {
//       LORA_ler_configuracao();   // imprime o que o módulo realmente tem
//     }

//     // Depois da configuração o módulo já está em modo normal a 115200
//     Serial2.end();
//     Serial2.begin(115200, SERIAL_8N1, RX_RECEPTOR, TX_RECEPTOR);
    
//     iniciar_NeoPixel();
// }

// static unsigned long ultimoPacote = 0;

// void loop(){
//     LORA_printar_pacote();
//     int rssi = lerIntensidadePacote();
//     if (rssi != 0) {
//         ultimoPacote = millis();
//         atualizar_cor_RSSI(rssi);
//     }
//     if (ultimoPacote != 0 && millis() - ultimoPacote > 5000) {
//         atualizar_cor_RSSI(-120);   // sem sinal: vermelho
//     }
// }

/////////////////////////////////////////////
/*                 EMISSOR                 */
int contador = 1;

void setup() {
  Serial.begin(BAUD_SERIAL);

  LoRaConfig cfg;
  cfg.uartBaud          = LoRaUartBaud::Baud115200;
  cfg.enablePacketRssi  = true;
  cfg.enableAmbientRssi = true;
  cfg.address           = 0x0000;
  cfg.airDataRate       = LoRaAirDataRate::Rate62_5k; // Mais velocidade, menos alcance
  cfg.txPower           = LoRaTxPower::Level3_Low;   // 21 dBm de potência (versão 30 dBm)
  if (LORA_configurar_modulo(cfg, true)) {
    LORA_ler_configuracao();   // imprime o que o módulo realmente tem
  }

}

void loop() {
  String pacote = "TELEMETRIA_SOLARES | Pacote_ID: " + String(contador);
  
  LORA_enviar_pacote(pacote);
  
  contador++;
  delay(500);
}

// void setup(){
//   // Configura o módulo para baixa potência e sensibilidade
//   LoRaConfig cfg;
//   cfg.airDataRate       = LoRaAirDataRate::Rate62_5k; // Mais velocidade, menos alcance
//   cfg.txPower           = LoRaTxPower::Level3_Low;   // 21 dBm de potência (versão 30 dBm)
//   LORA_configurar_modulo(cfg);                       // true = grava na EEPROM (0xC0)

//   // Faz a leitura pra confirmar se os dados foram gravados corretamente
//   if (LORA_configurar_modulo(cfg, false)) {
//     LORA_ler_configuracao();   // imprime o que o módulo realmente tem
//   }
// }
