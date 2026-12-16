/*
  CONTROLE ESP32 - Versao USB (cabo)
  Placa: ESP32-S3 (usa o USB nativo, nao precisa de biblioteca extra)

  O PC reconhece a placa como um controle de video game (gamepad).

  ANTES DE ENVIAR, em Tools:
    - Board: ESP32S3 Dev Module
    - USB Mode: USB-OTG (TinyUSB)      <-- importante
    - USB CDC On Boot: Enabled

  Ligacao:
    Joystick: GND->GND, +5V->3V3 (!), VRx->4, VRy->5, SW->15
    Botao A:  GPIO 6 e GND
    Botao B:  GPIO 7 e GND

  Botoes no PC:  A = botao 1,  B = botao 2,  clique do joystick = botao 3
*/

#include "USB.h"
#include "USBHIDGamepad.h"

USBHIDGamepad Gamepad;

// ---------- PINOS ----------
const int PINO_X  = 4;
const int PINO_Y  = 5;
const int PINO_SW = 15;
const int BOTAO_A = 6;
const int BOTAO_B = 7;

// ---------- AJUSTES ----------
const bool INVERTER_X = false;   // mude pra true se a direcao sair ao contrario
const bool INVERTER_Y = false;
const int  ZONA_MORTA = 150;     // ignora tremidinhas perto do centro (0 a 4095)

int centroX = 2048;
int centroY = 2048;

// le o valor "parado" do joystick na hora que liga
int calibrar(int pino) {
  long soma = 0;
  for (int i = 0; i < 32; i++) { soma += analogRead(pino); delay(5); }
  return soma / 32;
}

// converte a leitura (0 a 4095) num eixo de -127 a 127
int8_t eixo(int bruto, int centro, bool inverter) {
  int d = bruto - centro;
  if (abs(d) < ZONA_MORTA) return 0;

  long v;
  if (d > 0) v = (long)(d - ZONA_MORTA) * 127 / max(1, 4095 - centro - ZONA_MORTA);
  else       v = (long)(d + ZONA_MORTA) * 127 / max(1, centro - ZONA_MORTA);

  v = constrain(v, -127, 127);
  return inverter ? -v : v;
}

void setup() {
  pinMode(PINO_SW, INPUT_PULLUP);
  pinMode(BOTAO_A, INPUT_PULLUP);
  pinMode(BOTAO_B, INPUT_PULLUP);

  // nao mexa no joystick quando a placa ligar
  centroX = calibrar(PINO_X);
  centroY = calibrar(PINO_Y);

  Gamepad.begin();
  USB.begin();
}

int8_t   ultimoX = 0, ultimoY = 0;
uint32_t ultimosBotoes = 0;
unsigned long ultimoEnvio = 0;

void loop() {
  int8_t x = eixo(analogRead(PINO_X), centroX, INVERTER_X);
  int8_t y = eixo(analogRead(PINO_Y), centroY, INVERTER_Y);

  uint32_t botoes = 0;
  if (digitalRead(BOTAO_A) == LOW) botoes |= (1 << 0);  // botao 1
  if (digitalRead(BOTAO_B) == LOW) botoes |= (1 << 1);  // botao 2
  if (digitalRead(PINO_SW) == LOW) botoes |= (1 << 2);  // botao 3

  // so envia quando algo muda (ou a cada 50 ms, por garantia)
  bool mudou = (x != ultimoX) || (y != ultimoY) || (botoes != ultimosBotoes);
  if (mudou || millis() - ultimoEnvio > 50) {
    //          X  Y  Z  Rz Rx Ry  direcional   botoes
    Gamepad.send(x, y, 0, 0, 0, 0, HAT_CENTER, botoes);
    ultimoX = x; ultimoY = y; ultimosBotoes = botoes;
    ultimoEnvio = millis();
  }

  delay(5);  // ~200 leituras por segundo
}
