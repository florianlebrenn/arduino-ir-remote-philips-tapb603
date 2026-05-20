# AGENTS.md — Télécommande IR Arduino pour Philips TAPB603/10

> Fichier de contexte à destination d'un agent IA spécialisé Arduino.
> Objectif : générer, vérifier et améliorer le code Arduino de télécommande infrarouge
> pour la barre de son **Philips TAPB603/10** via le protocole **RC6**.

---

## 1. Objectif du projet

Créer une télécommande physique à base d'**Arduino Uno Rev3** qui envoie des commandes
infrarouges (protocole RC6) à la barre de son **Philips TAPB603/10**.
Le montage utilise des boutons poussoirs pour déclencher les commandes Volume+, Volume–,
Mute, Power, et tout autre contrôle utile extrait de la table des codes ci-dessous.

Source de vérité des codes IR : repo GitHub
`florianlebrenn/flipper0_remote_control_philips_tapb603_10`

---

## 2. Contraintes techniques critiques — à respecter impérativement

### 2.1 Protocole RC6 — PAS RC5

La TAPB603/10 utilise **RC6 Mode 0**, et non RC5. Toute référence à `sendRC5()`,
`DECODE_RC5`, ou aux codes Philips RC5 génériques doit être rejetée.

### 2.2 Adresse RC6 : `0x13`

L'adresse de la barre de son est `0x13` (19 en décimal). Ne jamais utiliser `0x10`
ou toute autre adresse sans vérification.

### 2.3 Double envoi obligatoire avec pause 300 ms

La TAPB603/10 **ignore fréquemment un envoi unique**. Chaque commande doit être
envoyée **deux fois** avec exactement **300 ms de pause** entre les deux envois.
Ce comportement est documenté dans les fichiers `.xr` du repo Flipper Zero source
(champ `time: 0.3`).

```cpp
// Patron obligatoire pour tout envoi
IrSender.sendRC6(RC6_ADDR, command, 0);  // 1er envoi
delay(300);                               // PAUSE CRITIQUE
IrSender.sendRC6(RC6_ADDR, command, 0);  // 2e envoi
delay(400);                               // anti-rebond
```

### 2.4 Bibliothèque : IRremote **v4** uniquement

- Include : `#include <IRremote.hpp>` (`.hpp`, pas `.h`)
- Defines requis pour l'émetteur : `#define SEND_PWM_BY_TIMER`
- Defines requis pour le récepteur seul : `#define DECODE_RC6`
- Ne jamais mélanger les API v3 et v4

### 2.5 Broche D3 obligatoire pour l'émetteur IR

IRremote v4 sur Arduino Uno utilise le **Timer 2**, physiquement lié à **D3**.
Brancher l'émetteur sur toute autre broche empêche la modulation 38 kHz.

---

## 3. Matériel

| Composant       | Référence / Détail                                    |
| --------------- | ----------------------------------------------------- |
| Microcontrôleur | Arduino Uno Rev3                                      |
| Émetteur IR     | Module MMMO 38 kHz (LED transparente/bleutée sur PCB) |
| Récepteur IR    | Module MMMO 38 kHz (boîtier noir opaque TSOP1838)     |
| Boutons         | Boutons poussoirs 4 pattes (x3 minimum)               |
| Connexions      | Fils Dupont mâle-femelle, breadboard sans soudure     |
| Alimentation    | Port USB Mac → 5 V / 500 mA                           |

---

## 4. Câblage complet

### Récepteur IR (phase de vérification)

| Module MMMO — Broche | Arduino Uno | Fil   |
| -------------------- | ----------- | ----- |
| S (Signal / OUT)     | **D2**      | Jaune |
| – (GND)              | GND         | Noir  |
| + (VCC)              | 5V          | Rouge |

### Émetteur IR (phase de télécommande)

| Module MMMO — Broche | Arduino Uno           | Fil    |
| -------------------- | --------------------- | ------ |
| S (Signal / IN)      | **D3 ⚠️ OBLIGATOIRE** | Orange |
| – (GND)              | GND                   | Noir   |
| + (VCC)              | 5V                    | Rouge  |

### Boutons poussoirs (INPUT_PULLUP — aucune résistance externe)

| Bouton            | Broche A | Broche B | Fil    |
| ----------------- | -------- | -------- | ------ |
| Volume +          | **D4**   | GND      | Vert   |
| Volume –          | **D5**   | GND      | Bleu   |
| Mute              | **D6**   | GND      | Violet |
| Power (optionnel) | **D7**   | GND      | Blanc  |

> Les broches d'entrée sont configurées en `INPUT_PULLUP` : état HIGH au repos,
> LOW quand le bouton est pressé. Pas de résistance externe requise.

---

## 5. Table des codes RC6 — Philips TAPB603/10

Adresse commune à toutes les commandes : **`0x13`**

| Fonction                | Cmd (hex) | Cmd (déc) | Constante C++ suggérée  |
| ----------------------- | --------- | --------- | ----------------------- |
| Power (On/Off)          | `0x0C`    | 12        | `CMD_POWER = 0x0C`      |
| Mute (sourdine)         | `0x0D`    | 13        | `CMD_MUTE = 0x0D`       |
| Volume +                | `0x10`    | 16        | `CMD_VOL_PLUS = 0x10`   |
| Volume –                | `0x11`    | 17        | `CMD_VOL_MOINS = 0x11`  |
| Source / Entrée         | `0xE8`    | 232       | `CMD_SOURCE = 0xE8`     |
| Dimmer (LED)            | `0xE9`    | 233       | `CMD_DIMMER = 0xE9`     |
| Play / Pause / Pair BT  | `0x5C`    | 92        | `CMD_PLAY_PAUSE = 0x5C` |
| Piste suivante (Next)   | `0x5B`    | 91        | `CMD_NEXT = 0x5B`       |
| Piste précédente (Prev) | `0x5A`    | 90        | `CMD_PREV = 0x5A`       |
| Dolby Atmos             | `0x15`    | 21        | `CMD_DOLBY = 0x15`      |
| Égaliseur               | `0x4E`    | 78        | `CMD_EQUALIZER = 0x4E`  |
| Grave (Bass)            | `0x1C`    | 28        | `CMD_BASS = 0x1C`       |
| Aigu (Treble)           | `0x1D`    | 29        | `CMD_TREBLE = 0x1D`     |

---

## 6. Architecture des sketches Arduino

Le projet se décompose en **trois sketches distincts** :

### `IRreceive_decode_rc6.ino` — Décodeur (phase 1)

**But :** vérifier que la télécommande Philips d'origine envoie bien du RC6 à l'adresse 0x13.

- Utilise uniquement le récepteur IR (D2)
- Décode et affiche chaque signal reçu dans le Moniteur Série (9600 baud)
- Confirme l'adresse 0x13 ou avertit si différente
- Define requis : `#define DECODE_RC6`

### `IR_telecommande_tapb603.ino` — Télécommande finale (phase 3)

**But :** contrôler la TAPB603/10 via 3 boutons physiques.

- Émetteur IR sur D3, boutons sur D4/D5/D6
- Implémente `sendTAPB603(uint8_t command)` avec le double envoi
- Defines requis : `#define SEND_PWM_BY_TIMER` + `#define DISABLE_CODE_FOR_RECEIVER`

### `test_emetteur_rc6.ino` — Test de l'émetteur (diagnostic)

**But :** vérifier que l'émetteur IR fonctionne en envoyant Volume+ toutes les 2 secondes.

- Aucun bouton requis
- Permet de tester avec le smartphone (caméra arrière visible en photo IR)

---

## 7. Patron de code de référence — fonction `sendTAPB603()`

```cpp
#define SEND_PWM_BY_TIMER
#define DISABLE_CODE_FOR_RECEIVER
#include <IRremote.hpp>

const int    IR_SEND_PIN = 3;      // D3 — Timer 2, OBLIGATOIRE
const uint8_t RC6_ADDR   = 0x13;  // Adresse Philips TAPB603/10

// Double envoi obligatoire — reproduit le comportement Flipper Zero (.xr time: 0.3)
void sendTAPB603(uint8_t command) {
  IrSender.sendRC6(RC6_ADDR, command, 0);  // 1er envoi
  delay(300);                               // Pause 300 ms — CRITIQUE
  IrSender.sendRC6(RC6_ADDR, command, 0);  // 2e envoi
  delay(400);                               // Anti-rebond post-envoi
}
```

---

## 8. Règles de style et conventions de code

- Langage : **Arduino C++** (`.ino`)
- Nommage : `CMD_*` pour les constantes de commande, `BTN_*` pour les broches de boutons
- Toujours déclarer les codes de commande comme `const uint8_t`
- Toujours déclarer les broches Arduino comme `const int`
- Commentaires en français
- Chaque fichier commence par un bloc de commentaire rappelant le protocole, l'adresse, la bibliothèque et le brochage

---

## 9. Dépannage — erreurs connues

| Symptôme                                  | Cause                                      | Correction                                                                |
| ----------------------------------------- | ------------------------------------------ | ------------------------------------------------------------------------- |
| Barre de son ne répond pas                | Émetteur pas sur D3 ou `sendRC5()` utilisé | Vérifier broche D3 + remplacer par `sendRC6()`                            |
| Réponse aléatoire (1 fois sur 2)          | Double envoi manquant ou pause < 300 ms    | Implémenter `sendTAPB603()` avec `delay(300)`                             |
| `"Protocole non-RC6"` dans Moniteur Série | Mauvaise télécommande ou RC5               | Utiliser `#define DECODE_ALL_PROTOCOLS` pour identifier le protocole réel |
| `"Address 0x10"` au lieu de `"0x13"`      | Télécommande d'un autre modèle Philips     | Adapter `RC6_ADDR` à la valeur affichée                                   |
| `IRremote.hpp not found`                  | Bibliothèque v3 ou non installée           | Installer/mettre à jour IRremote v4 dans le Gestionnaire de bibliothèques |
| Arduino non détecté sur Mac               | Driver CH340 manquant (clone)              | Installer depuis `github.com/WCHSoftGroup/ch340-driver`                   |
| Bouton déclenchement double               | Rebond mécanique                           | Augmenter `delay(400)` à `delay(600)` dans `sendTAPB603()`                |

---

## 10. Extensions possibles

Lors de l'ajout d'un bouton supplémentaire, suivre ce patron :

1. Câblage : broche A → D`n`, broche B → GND
2. Constante : `const int BTN_NOM = n;`
3. `setup()` : `pinMode(BTN_NOM, INPUT_PULLUP);`
4. `loop()` : `if (digitalRead(BTN_NOM) == LOW) { sendTAPB603(CMD_NOM); }`

Les codes disponibles non encore câblés sont : `CMD_POWER`, `CMD_SOURCE`, `CMD_PLAY_PAUSE`,
`CMD_NEXT`, `CMD_PREV`, `CMD_DOLBY`, `CMD_EQUALIZER`, `CMD_BASS`, `CMD_TREBLE`, `CMD_DIMMER`.
