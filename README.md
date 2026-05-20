# Télécommande IR Arduino — Philips TAPB603/10

Télécommande infrarouge physique pour la barre de son **Philips TAPB603/10**, réalisée avec un Arduino Uno Rev3. Utilise le protocole **RC6 Mode 0** et la bibliothèque IRremote v4.

Codes IR extraits et vérifiés depuis le repo Flipper Zero : [`florianlebrenn/flipper0_remote_control_philips_tapb603_10`](https://github.com/florianlebrenn/flipper0_remote_control_philips_tapb603_10)

---

## Matériel requis

| Composant                                 | Détail                                   |
| ----------------------------------------- | ---------------------------------------- |
| Arduino Uno Rev3                          | Carte principale                         |
| Module émetteur IR MMMO                   | LED transparente/bleutée sur PCB, 38 kHz |
| **v1** — Bouton poussoir 4 pattes         | × 1                                      |
| **v2** — Clavier matriciel 4×4 AZDelivery | Compatible Arduino                       |
| Fils Dupont mâle-femelle                  | Rouge, noir, orange + fils clavier       |
| Breadboard                                | Sans soudure                             |
| Câble USB-A / USB-B                       | Connexion Mac → Arduino                  |

---

## Câblage

> ⚠️ **Toujours débrancher le câble USB avant de modifier le câblage.**

**Pourquoi D3 est obligatoire :** IRremote v4 utilise le Timer 2 de l'Arduino Uno, physiquement câblé à D3, pour générer la modulation 38 kHz. Toute autre broche ne produit pas de signal IR valide.

### v1 — Émetteur IR + 1 bouton (`schema_montage.html`)

| Composant — Broche       | Arduino                        | Fil    |
| ------------------------ | ------------------------------ | ------ |
| Émetteur IR — S (Signal) | **D3** ← obligatoire (Timer 2) | Orange |
| Émetteur IR — – (GND)    | GND                            | Noir   |
| Émetteur IR — + (VCC)    | 5V                             | Rouge  |
| Bouton Vol+ — patte A    | **D4**                         | Vert   |
| Bouton Vol+ — patte B    | GND                            | Noir   |

### v2 — Émetteur IR + Clavier 4×4 (`schema_montage_v2.html`)

Les 8 broches du clavier se lisent de gauche à droite sur le connecteur : **R1 R2 R3 R4 C1 C2 C3 C4**.

| Composant — Broche    | Arduino              |
| --------------------- | -------------------- |
| Émetteur IR — S       | **D3** ← obligatoire |
| Émetteur IR — –       | GND                  |
| Émetteur IR — +       | 5V                   |
| Clavier R1 (broche 1) | D4                   |
| Clavier R2 (broche 2) | D5                   |
| Clavier R3 (broche 3) | D6                   |
| Clavier R4 (broche 4) | D7                   |
| Clavier C1 (broche 5) | D8                   |
| Clavier C2 (broche 6) | D9                   |
| Clavier C3 (broche 7) | D10                  |
| Clavier C4 (broche 8) | D11                  |

---

## Installation

### 1. Arduino IDE 2

Télécharger depuis [arduino.cc/en/software](https://www.arduino.cc/en/software).  
Premier lancement sur Mac : **clic droit → Ouvrir** (contournement Gatekeeper).

### 2. Bibliothèque IRremote v4

Dans Arduino IDE : **Outils → Gérer les bibliothèques** → rechercher `IRremote` → installer **IRremote by z3t0**, version **4.x.x** → "Install all" si les dépendances sont proposées.

> La bibliothèque doit être en v4. Le fichier à inclure est `IRremote.hpp` (`.hpp`, pas `.h`).

### 3. Bibliothèque Keypad (v2 uniquement)

**Outils → Gérer les bibliothèques** → rechercher `Keypad` → installer **"Keypad by Mark Stanley, Alexander Brevig"**.

### 3. Sélectionner la carte et le port

Menu déroulant en haut → "Select other board and port" → **Arduino Uno** → port `/dev/cu.usbmodem…` → OK.

---

## Structure du projet

```
arduino_remote_soundbar/
├── IR_telecommande_tapb603_bouton/
│   └── IR_telecommande_tapb603_bouton.ino  # v1 — 1 bouton, Volume+ uniquement
├── IR_telecommande_tapb603/
│   └── IR_telecommande_tapb603.ino         # v2 — Clavier 4×4, 13 commandes
├── schema_montage.html                      # Schéma v1 (bouton)
├── schema_montage_v2.html                   # Schéma v2 (clavier 4×4)
├── AGENTS.md                                # Contexte pour agent IA spécialisé Arduino
└── README.md                                # Ce fichier
```

---

## Sketches

### v1 — `IR_telecommande_tapb603_bouton.ino` — 1 bouton, Volume+

- Appui sur le bouton (D4) → envoi RC6 `0x10` à l'adresse `0x13`
- Portée constatée : ~50 cm avec le module MMMO
- Moniteur Série (9600 baud) : affiche `Volume+ envoye` à chaque appui
- Bibliothèque requise : IRremote v4 uniquement

### v2 — `IR_telecommande_tapb603.ino` — Clavier 4×4, 13 commandes

- 13 commandes accessibles depuis le clavier matriciel AZDelivery 4×4
- Moniteur Série affiche la commande envoyée à chaque appui
- Bibliothèques requises : IRremote v4 + Keypad

**Mapping des touches :**

```
┌──────┬──────┬──────┬──────┐
│  1   │  2   │  3   │  A   │
│ Vol+ │ Vol- │ Mute │Power │
├──────┼──────┼──────┼──────┤
│  4   │  5   │  6   │  B   │
│ Prev │ Play │ Next │ Src  │
├──────┼──────┼──────┼──────┤
│  7   │  8   │  9   │  C   │
│ Bass │  EQ  │ Treb │Dolby │
├──────┼──────┼──────┼──────┤
│  *   │  0   │  #   │  D   │
│ Dim  │  —   │  —   │  —   │
└──────┴──────┴──────┴──────┘
```

### Envoi simple vs double envoi (commun aux deux versions)

Le code utilise par défaut un **envoi unique**. Si la barre de son répond une fois sur deux, remplacer `sendTAPB603()` par :

```cpp
void sendTAPB603(uint8_t command) {
  IrSender.sendRC6(RC6_ADDR, command, 0); // 1er envoi
  delay(300);                              // pause obligatoire
  IrSender.sendRC6(RC6_ADDR, command, 0); // 2e envoi
  delay(400);                              // anti-rebond
}
```

---

## Tous les codes RC6 — TAPB603/10 (adresse `0x13`)

| Fonction               | Cmd (hex) | Constante C++    |
| ---------------------- | --------- | ---------------- |
| Power (On/Off)         | `0x0C`    | `CMD_POWER`      |
| Mute                   | `0x0D`    | `CMD_MUTE`       |
| Volume +               | `0x10`    | `CMD_VOL_PLUS`   |
| Volume –               | `0x11`    | `CMD_VOL_MOINS`  |
| Source / Entrée        | `0xE8`    | `CMD_SOURCE`     |
| Dimmer (LED)           | `0xE9`    | `CMD_DIMMER`     |
| Play / Pause / Pair BT | `0x5C`    | `CMD_PLAY_PAUSE` |
| Piste suivante         | `0x5B`    | `CMD_NEXT`       |
| Piste précédente       | `0x5A`    | `CMD_PREV`       |
| Dolby Atmos            | `0x15`    | `CMD_DOLBY`      |
| Égaliseur              | `0x4E`    | `CMD_EQUALIZER`  |
| Grave (Bass)           | `0x1C`    | `CMD_BASS`       |
| Aigu (Treble)          | `0x1D`    | `CMD_TREBLE`     |

### Ajouter une touche dans la v2

Les touches `0`, `#` et `D` sont libres. Ajouter un `case` dans le `switch` de `loop()` :

```cpp
case '0': sendTAPB603(CMD_NOM); Serial.println("Nom"); break;
```

---

## Dépannage

| Symptôme                                 | Cause                          | Solution                                                                                              |
| ---------------------------------------- | ------------------------------ | ----------------------------------------------------------------------------------------------------- |
| La barre de son ne répond pas            | Émetteur pas sur D3            | Vérifier le câblage — D3 uniquement                                                                   |
| La barre de son répond une fois sur deux | Envoi unique insuffisant       | Passer en double envoi (voir ci-dessus)                                                               |
| Volume monte de 2 rangs                  | Double envoi actif inutilement | Utiliser l'envoi simple                                                                               |
| Portée < 1 m                             | Module MMMO peu puissant       | Pointer directement vers la façade, vérifier que + est sur 5V                                         |
| Erreur `IR_SEND_PIN` à la compilation    | Variable redéfinie en conflit  | Ne pas déclarer `IR_SEND_PIN` — IRremote le gère via `SEND_PWM_BY_TIMER`                              |
| `IRremote.hpp not found`                 | Bibliothèque absente ou v3     | Installer/mettre à jour IRremote v4                                                                   |
| Arduino non détecté sur Mac              | Driver CH340 manquant (clone)  | Installer depuis [github.com/WCHSoftGroup/ch340-driver](https://github.com/WCHSoftGroup/ch340-driver) |
