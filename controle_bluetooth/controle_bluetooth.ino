/*
  CONTROLE ESP32 - Versao Bluetooth (sem fio)
  Placa: ESP32-S3

  Aparece no PC ou no celular como "Controle ESP32" na lista de Bluetooth.

  Bibliotecas (Gerenciar Bibliotecas):
    - ESP32-BLE-Gamepad (by lemmingDev)
    - NimBLE-Arduino (by h2zero)   <- normalmente e instalada junto

  Ligacao:
    Joystick: GND->GND, +5V->3V3 (!), VRx->4, VRy->5, SW->15
    Botao A:  GPIO 6 e GND
    Botao B:  GPIO 7 e GND

  Botoes:  A = botao 1,  B = botao 2,  clique do joystick = botao 3
*/

#include <BleGamepad.h>

BleGamepad controle("Controle ESP32", "DIY", 100);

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

int calibrar(int pino) {
  long soma = 0;
  for (int i = 0; i < 32; i++) { soma += analogRead(pino); delay(5); }
  return soma / 32;
}

// converte a leitura (0 a 4095) num eixo de -127 a 127
int eixo(int bruto, int centro, bool inverter) {
  int d = bruto - centro;
  if (abs(d) < ZONA_MORTA) return 0;

  long v;
  if (d > 0) v = (long)(d - ZONA_MORTA) * 127 / max(1, 4095 - centro - ZONA_MORTA);
  else       v = (long)(d + ZONA_MORTA) * 127 / max(1, centro - ZONA_MORTA);

  v = constrain(v, -127, 127);
  return inverter ? -v : v;
}

// a biblioteca usa eixos de 0 a 32767 (centro = 16384)
int16_t paraBle(int v) {
  return (int16_t)((long)(v + 127) * 32767 / 254);
}

void apertaOuSolta(uint8_t botao, bool apertado) {
  if (apertado) controle.press(botao);
  else          controle.release(botao);
}

void setup() {
  Serial.begin(115200);
  pinMode(PINO_SW, INPUT_PULLUP);
  pinMode(BOTAO_A, INPUT_PULLUP);
  pinMode(BOTAO_B, INPUT_PULLUP);

  // nao mexa no joystick quando a placa ligar
  centroX = calibrar(PINO_X);
  centroY = calibrar(PINO_Y);

  BleGamepadConfiguration config;
  config.setAutoReport(false);   // a gente envia tudo junto, uma vez por ciclo
  config.setButtonCount(3);
  config.setHatSwitchCount(0);
  config.setWhichAxes(true, true, false, false, false, false, false, false);  // so X e Y
  controle.begin(&config);

  Serial.println("Esperando conexao Bluetooth: procure 'Controle ESP32'");
}

bool estavaConectado = false;

void loop() {
  bool conectado = controle.isConnected();
  if (conectado != estavaConectado) {
    Serial.println(conectado ? "Conectado!" : "Desconectado");
    estavaConectado = conectado;
  }
  if (!conectado) { delay(100); return; }

  int x = eixo(analogRead(PINO_X), centroX, INVERTER_X);
  int y = eixo(analogRead(PINO_Y), centroY, INVERTER_Y);
  controle.setLeftThumb(paraBle(x), paraBle(y));

  apertaOuSolta(BUTTON_1, digitalRead(BOTAO_A) == LOW);
  apertaOuSolta(BUTTON_2, digitalRead(BOTAO_B) == LOW);
  apertaOuSolta(BUTTON_3, digitalRead(PINO_SW) == LOW);

  controle.sendReport();
  delay(10);  // ~100 envios por segundo
}
