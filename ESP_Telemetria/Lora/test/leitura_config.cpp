// void setup() {
//   Serial.begin(BAUD_SERIAL);
//   delay(1000); // dá tempo de abrir o Monitor Serial antes de imprimir

//   LoRaConfig cfg;
//   cfg.address           = 0x0001;
//   cfg.enableAmbientRssi = true;
//   cfg.enablePacketRssi  = false;

//   if (LORA_configurar_modulo(cfg, false)) {
//     LORA_ler_configuracao();   // imprime o que o módulo realmente tem
//   }
// }