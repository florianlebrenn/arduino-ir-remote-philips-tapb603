// ──────────────────────────────────────────────────────────────────────
// Télécommande IR — Philips TAPB603/10 — Version minimale (1 bouton)
// Protocole : RC6 Mode 0 | Adresse : 0x13
// Bibliothèque : IRremote v4 (#include <IRremote.hpp>)
// Émetteur IR : D3 (Timer 2, obligatoire)
// Bouton Volume+ : D4 → GND (INPUT_PULLUP, sans résistance externe)
// ──────────────────────────────────────────────────────────────────────

#define SEND_PWM_BY_TIMER         // Modulation 38 kHz via Timer matériel
#define DISABLE_CODE_FOR_RECEIVER // On n'utilise pas le récepteur ici
#include <IRremote.hpp>

// ── Broche émetteur IR ────────────────────────────────────────────────
// IR_SEND_PIN = 3 défini automatiquement par IRremote via SEND_PWM_BY_TIMER

// ── Adresse RC6 de la TAPB603/10 ─────────────────────────────────────
const uint8_t RC6_ADDR     = 0x13; // Adresse spécifique Philips TAPB603/10
const uint8_t CMD_VOL_PLUS = 0x10; // Volume+

// ── Broche du bouton poussoir ─────────────────────────────────────────
const int BTN_VOL_PLUS = 4;        // D4 → GND

void setup() {
  Serial.begin(9600);
  IrSender.begin(DISABLE_LED_FEEDBACK);
  pinMode(BTN_VOL_PLUS, INPUT_PULLUP); // HIGH au repos, LOW quand pressé
  Serial.println("=== Telecommande TAPB603/10 — Volume+ pret ===");
}

// ── Envoi simple ──────────────────────────────────────────────────────
// Si la barre répond une fois sur deux, activer le double envoi :
//   IrSender.sendRC6(RC6_ADDR, command, 0); delay(300);
//   IrSender.sendRC6(RC6_ADDR, command, 0); delay(400);
void sendTAPB603(uint8_t command) {
  IrSender.sendRC6(RC6_ADDR, command, 0); // envoi unique
  delay(400);                              // anti-rebond post-envoi
}

void loop() {
  if (digitalRead(BTN_VOL_PLUS) == LOW) {
    sendTAPB603(CMD_VOL_PLUS);
    Serial.println("Volume+ envoye");
  }
}
