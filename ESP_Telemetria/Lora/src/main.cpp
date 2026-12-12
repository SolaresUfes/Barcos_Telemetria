#include <Arduino.h>
#include "NeoPixel.h"
#include "CONFIG.h"
#include "RECEPTOR.h"
#include "EMISSOR.h"

// O papel da placa vem do ambiente do PlatformIO:
//   pio run -e emissor  -t upload   -> barco (manda um pacote a cada 500 ms)
//   pio run -e receptor -t upload   -> base  (mostra o pacote + RSSI e acende o NeoPixel)
#if !defined(PAPEL_EMISSOR) && !defined(PAPEL_RECEPTOR)
#error "Escolha o ambiente 'emissor' ou 'receptor' no PlatformIO."
#endif

// Configuração ÚNICA dos dois módulos: emissor e receptor precisam ter o mesmo canal,
// air data rate e endereço, senão um não escuta o outro.
static LoRaConfig configRadio() {
  LoRaConfig cfg;
  cfg.uartBaud          = LoRaUartBaud::Baud115200;   // tem que bater com BAUD_LORA
  cfg.airDataRate       = LoRaAirDataRate::Rate62_5k;
  cfg.txPower           = LoRaTxPower::Level3_Low;
  cfg.channel           = 65;      // 915.125 MHz
  cfg.address           = 0x0000;
  cfg.enableAmbientRssi = true;    // necessário pro comando de RSSI (C0 C1 C2 C3 00 02)
  cfg.enablePacketRssi  = false;   // sem byte extra no fim do pacote
  return cfg;
}

static void configurarRadio() {
  if (LORA_configurar_modulo(configRadio(), true)) {
    LORA_ler_configuracao();       // imprime o que o módulo realmente gravou
  } else {
    Serial.println("[ERRO] Modulo LoRa nao aceitou a configuracao. Confira RX/TX, M0/M1 e AUX.");
  }
}

#ifdef PAPEL_EMISSOR
/////////////////////////////////////////////
/*                 EMISSOR                 */
static int contador = 1;

void setup() {
  Serial.begin(BAUD_SERIAL);
  delay(2000);

  configurarRadio();
  LORA_iniciar_modulo_emissor();   // reabre a Serial2 em BAUD_LORA (115200)
}

void loop() {
  LORA_enviar_pacote("TELEMETRIA_SOLARES | Pacote_ID: " + String(contador));
  contador++;
  delay(500);
}
#endif

#ifdef PAPEL_RECEPTOR
/////////////////////////////////////////////
/*                 RECEPTOR                */
static unsigned long ultimoPacote = 0;
static unsigned long ultimoAviso  = 0;

void setup() {
  Serial.begin(BAUD_SERIAL);
  delay(2000);

  iniciar_NeoPixel();
  configurarRadio();
  LORA_iniciar_modulo_receptor();  // reabre a Serial2 em BAUD_LORA e liga a ISR do AUX
}

void loop() {
  LORA_printar_pacote();           // imprime ">> CHEGOU: ... | RSSI -xx dBm"

  int rssi = lerIntensidadePacote();
  if (rssi != 0) {
    ultimoPacote = millis();
    atualizar_cor_RSSI(rssi);
  }

  // Sem pacote há mais de 5 s: LED vermelho e aviso no monitor (prova que o receptor está vivo)
  if (millis() - ultimoPacote > 5000 && millis() - ultimoAviso > 5000) {
    ultimoAviso = millis();
    atualizar_cor_RSSI(-120);
    Serial.println("[RX] nenhum pacote nos ultimos 5 s...");
  }
}
#endif
