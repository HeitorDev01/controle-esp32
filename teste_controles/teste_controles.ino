/*
  CONTROLE ESP32 - Passo 1: teste dos botoes e do joystick
  Abra o Serial Monitor em 115200 e mexa em tudo.

  Esperado:
    - Joystick parado: X e Y perto de 2000 (vai de 0 a 4095)
    - Apertando A, B ou o clique do joystick: o valor muda de 0 pra 1
*/

const int PINO_X  = 4;   // joystick VRx
const int PINO_Y  = 5;   // joystick VRy
const int PINO_SW = 15;  // clique do joystick
const int BOTAO_A = 6;
const int BOTAO_B = 7;

void setup() {
  Serial.begin(115200);
  pinMode(PINO_SW, INPUT_PULLUP);
  pinMode(BOTAO_A, INPUT_PULLUP);
  pinMode(BOTAO_B, INPUT_PULLUP);
}

void loop() {
  Serial.printf("X:%4d  Y:%4d  Click:%d  A:%d  B:%d\n",
                analogRead(PINO_X),
                analogRead(PINO_Y),
                digitalRead(PINO_SW) == LOW,
                digitalRead(BOTAO_A) == LOW,
                digitalRead(BOTAO_B) == LOW);
  delay(100);
}
