// ──────────────────────────────────────────────────────────────────────
// Télécommande IR — Philips TAPB603/10 — Clavier matriciel 4×4
// Protocole : RC6 Mode 0 | Adresse : 0x13
// Bibliothèques : IRremote v4 + Keypad by Mark Stanley
// Émetteur IR : D3 (Timer 2, obligatoire)
// Clavier 4×4 AZDelivery : Lignes → D4/D5/D6/D7 | Colonnes → D8/D9/D10/D11
// ──────────────────────────────────────────────────────────────────────
// Mapping des touches :
//   1=Vol+   2=Vol-   3=Mute    A=Power
//   4=Prev   5=Play   6=Next    B=Source
//   7=Bass   8=EQ     9=Treble  C=Dolby
//   *=Dim    0=—      #=—       D=—
// ──────────────────────────────────────────────────────────────────────

#define SEND_PWM_BY_TIMER         // Modulation 38 kHz via Timer matériel
#define DISABLE_CODE_FOR_RECEIVER // On n'utilise pas le récepteur ici
#include <IRremote.hpp>
#include <Keypad.h>

// ── Broche émetteur IR ────────────────────────────────────────────────
// IR_SEND_PIN = 3 défini automatiquement par IRremote via SEND_PWM_BY_TIMER

// ── Adresse et commandes RC6 — TAPB603/10 ────────────────────────────
const uint8_t RC6_ADDR       = 0x13;
const uint8_t CMD_VOL_PLUS   = 0x10;
const uint8_t CMD_VOL_MOINS  = 0x11;
const uint8_t CMD_MUTE       = 0x0D;
const uint8_t CMD_POWER      = 0x0C;
const uint8_t CMD_SOURCE     = 0xE8;
const uint8_t CMD_PLAY_PAUSE = 0x5C;
const uint8_t CMD_NEXT       = 0x5B;
const uint8_t CMD_PREV       = 0x5A;
const uint8_t CMD_DOLBY      = 0x15;
const uint8_t CMD_EQUALIZER  = 0x4E;
const uint8_t CMD_BASS       = 0x1C;
const uint8_t CMD_TREBLE     = 0x1D;
const uint8_t CMD_DIMMER     = 0xE9;

// ── Configuration clavier 4×4 ─────────────────────────────────────────
const byte ROWS = 4;
const byte COLS = 4;

char keys[ROWS][COLS] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};

byte rowPins[ROWS] = {4, 5, 6, 7};    // Lignes R1→R4 : D4, D5, D6, D7
byte colPins[COLS] = {8, 9, 10, 11};  // Colonnes C1→C4 : D8, D9, D10, D11

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

void setup() {
  Serial.begin(9600);
  IrSender.begin(DISABLE_LED_FEEDBACK);
  Serial.println("=== Telecommande TAPB603/10 — Clavier 4x4 pret ===");
  Serial.println("1=Vol+  2=Vol-  3=Mute   A=Power");
  Serial.println("4=Prev  5=Play  6=Next   B=Source");
  Serial.println("7=Bass  8=EQ    9=Treble C=Dolby");
  Serial.println("*=Dim   0=--    #=--     D=--");
}

// ── Envoi RC6 simple ──────────────────────────────────────────────────
// Si la barre répond une fois sur deux, activer le double envoi :
//   IrSender.sendRC6(RC6_ADDR, command, 0); delay(300);
//   IrSender.sendRC6(RC6_ADDR, command, 0); delay(400);
void sendTAPB603(uint8_t command) {
  IrSender.sendRC6(RC6_ADDR, command, 0);
  delay(400); // anti-rebond post-envoi
}

void loop() {
  char key = keypad.getKey();
  if (!key) return; // aucune touche pressée

  switch (key) {
    case '1': sendTAPB603(CMD_VOL_PLUS);   Serial.println("Vol+");    break;
    case '2': sendTAPB603(CMD_VOL_MOINS);  Serial.println("Vol-");    break;
    case '3': sendTAPB603(CMD_MUTE);       Serial.println("Mute");    break;
    case 'A': sendTAPB603(CMD_POWER);      Serial.println("Power");   break;
    case '4': sendTAPB603(CMD_PREV);       Serial.println("Prev");    break;
    case '5': sendTAPB603(CMD_PLAY_PAUSE); Serial.println("Play");    break;
    case '6': sendTAPB603(CMD_NEXT);       Serial.println("Next");    break;
    case 'B': sendTAPB603(CMD_SOURCE);     Serial.println("Source");  break;
    case '7': sendTAPB603(CMD_BASS);       Serial.println("Bass");    break;
    case '8': sendTAPB603(CMD_EQUALIZER);  Serial.println("EQ");      break;
    case '9': sendTAPB603(CMD_TREBLE);     Serial.println("Treble");  break;
    case 'C': sendTAPB603(CMD_DOLBY);      Serial.println("Dolby");   break;
    case '*': sendTAPB603(CMD_DIMMER);     Serial.println("Dimmer");  break;
    default:  Serial.print("Touche non assignee : "); Serial.println(key); break;
  }
}
