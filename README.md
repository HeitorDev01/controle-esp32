# 🎮 Controle de video game com ESP32-S3

Um controle feito em casa com **1 joystick + 2 botões**, que o PC, o celular ou o tablet Android reconhecem como um **gamepad de verdade**. Funciona por **Bluetooth** ou **cabo USB**, e vem com um jogo pra testar.

## 🕹️ Jogue o Brasas

**[▶ Jogar no navegador](https://SEU_USUARIO.github.io/controle-esp32/)**

Um jogo de arcade em pixel art feito pra testar o controle: um cavaleiro num cenário vulcânico enfrenta morcegos de fogo e lesmas de cinza. A tela inicial mostra o controle acendendo ao vivo, assim você vê na hora se tudo está funcionando.

| Comando | Ação |
|---|---|
| Joystick | Anda (pra cima também pula) |
| A | Espada |
| B | Pula |
| Clique do joystick | Pausa |

> Sem controle? Setas andam, **Z** ataca, **X** pula e **Espaço** pausa.

---

## 🧰 Peças

| Peça | Qtd |
|---|---|
| ESP32-S3 DevKit | 1 |
| Módulo joystick analógico (5 pinos: GND, +5V, VRx, VRy, SW) | 1 |
| Botão táctil (push button) | 2 |
| Protoboard | 1 |
| Jumpers macho-macho | 5 |
| Jumpers fêmea-macho (pro joystick) | 5 |
| Fita dupla face grossa (pra fixar o joystick) | opcional |
| Cabo USB-C **de dados** | 1 |

## 🔌 Onde cada fio vai

**Joystick**

| Joystick | ESP32-S3 |
|---|---|
| GND | GND |
| +5V | **3V3** ⚠️ |
| VRx | GPIO 4 |
| VRy | GPIO 5 |
| SW | GPIO 15 |

> ⚠️ Mesmo escrito +5V, ligue no **3V3**. Os pinos analógicos da ESP32 só aguentam 3,3V.

**Botões**

| Botão | Uma perna | Perna em diagonal |
|---|---|---|
| A | GPIO 6 | GND (linha − da protoboard) |
| B | GPIO 7 | GND (linha − da protoboard) |

**ESP32**

| Pino | Vai em |
|---|---|
| GND | Linha − da protoboard (onde os botões se encontram) |

> 💡 Encaixe cada botão **atravessando o vão do meio** da protoboard e use **duas pernas em diagonal**. Se usar duas pernas do mesmo lado, o botão fica "sempre apertado".

---

## 🚀 Passo a passo

### 1. Preparar a Arduino IDE (só na primeira vez)
1. Instale a **Arduino IDE 2** ([arduino.cc/en/software](https://www.arduino.cc/en/software)).
2. Em **File → Preferences → Additional boards manager URLs**, cole:
   ```
   https://espressif.github.io/arduino-esp32/package_esp32_index.json
   ```
3. No **Gerenciador de Placas**, instale **esp32 by Espressif Systems**.
4. Em **Tools**, escolha a placa **ESP32S3 Dev Module** e deixe **USB CDC On Boot** em **Enabled**.

### 2. Testar as peças
1. Envie [`teste_controles.ino`](teste_controles/teste_controles.ino).
2. Abra o **Serial Monitor** em **115200**.
3. Joystick parado: X e Y perto de **2000** (vai de 0 a 4095). Apertando A, B ou o clique, o valor muda de **0 pra 1**.

### 3. Escolher a versão do controle

| | 📶 Bluetooth | 🔌 USB |
|---|---|---|
| Código | [`controle_bluetooth.ino`](controle_bluetooth/controle_bluetooth.ino) | [`controle_usb.ino`](controle_usb/controle_usb.ino) |
| Biblioteca extra | ESP32-BLE-Gamepad | Nenhuma |
| Funciona em | PC, celular e tablet Android | PC (e Android com cabo OTG) |

#### 📶 Bluetooth (recomendado)
1. No **Gerenciador de Bibliotecas**, instale **ESP32-BLE-Gamepad** (by lemmingDev) e aceite instalar o **NimBLE-Arduino** junto.
2. Em **Tools → USB Mode**, deixe **Hardware CDC and JTAG**.
3. Envie o `controle_bluetooth.ino`. A primeira compilação pode levar alguns minutos.
4. No aparelho, abra o **Bluetooth**, procure **"Controle ESP32"** e pareie.

#### 🔌 USB
1. Em **Tools → USB Mode**, escolha **USB-OTG (TinyUSB)**.
2. Envie o `controle_usb.ino`.
3. O PC reconhece um **novo controle**.

> Pra enviar outro código depois da versão USB: segure **BOOT**, aperte e solte **RST**, solte **BOOT** e envie de novo.

### 4. Jogar
- Abra o **[Brasas](https://SEU_USUARIO.github.io/controle-esp32/)** no Chrome, aperte qualquer botão do controle e depois **A**.
- No Windows, também dá pra testar em `Win + R` → `joy.cpl`.

> ⚠️ **Não mexa no joystick enquanto a placa liga.** Nesse momento ela mede a posição "parada" dele.

---

## 🛠️ Problemas comuns

| Problema | Solução |
|---|---|
| Botão sempre em 1 | As pernas usadas são do mesmo par. Gire o botão 90° ou use pernas em diagonal |
| Clique sempre em 0 | Afunde a alavanca do joystick até sentir o clique. Confira o fio do SW no GPIO 15 |
| Personagem anda ao contrário | No código, mude `INVERTER_X` ou `INVERTER_Y` pra `true` |
| Personagem anda sozinho | Aumente a `ZONA_MORTA` no código |
| `BleGamepad.h: No such file` | Falta instalar a biblioteca **ESP32-BLE-Gamepad** |
| `Failed to connect` no envio | Segure **BOOT**, aperte e solte **RST**, solte **BOOT** e envie |
| Serial Monitor vazio | **USB CDC On Boot** em *Enabled* e **USB Mode** em *Hardware CDC and JTAG*. Envie de novo e aperte **RST** |
| "Controle não detectado" no jogo | Aperte qualquer botão do controle com a página aberta |
