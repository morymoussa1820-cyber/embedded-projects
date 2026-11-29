# Radar à ultrasons — STM32 NUCLEO-F446RE + Simulink

Radar qui balaie de 15° à 165° avec un servomoteur, mesure la distance avec un capteur HC-SR04, déclenche une alarme (buzzer + LED) quand un objet est à moins de 40 cm, et affiche le balayage en temps réel sur le PC.

**Le firmware est entièrement conçu en blocs Simulink : aucune ligne de C écrite à la main.** Les broches et les timers sont configurés dans STM32CubeMX, puis Simulink (Embedded Coder + STM32 Microcontroller Blockset) génère, compile et flashe le code.

> 📷 *Photo / vidéo du montage à ajouter ici.*

---

## Matériel

| Composant | Rôle |
| --- | --- |
| NUCLEO-F446RE (STM32F446RE, Cortex-M4) | Carte de commande |
| Servomoteur 9 g | Fait tourner le capteur (balayage) |
| HC-SR04 | Mesure de distance par ultrasons (2 cm à 4 m) |
| Buzzer actif | Alarme sonore |
| LED LD2 (intégrée, PA5) | Alarme visuelle |
| Câble USB (ST-LINK) | Flashage + liaison série vers le PC |

## Câblage

| Composant | Broche Nucleo | Broche STM32 | Périphérique utilisé |
| --- | --- | --- | --- |
| Servo — signal | D9 | PC7 | TIM3 CH2 (PWM 50 Hz) |
| HC-SR04 — TRIG | D7 | PA8 | TIM1 CH1 (PWM, impulsion 10 µs / 60 ms) |
| HC-SR04 — ECHO | D10 | PB6 | TIM4 CH1 en mode *PWM Input* |
| Buzzer (+) | D6 | PB10 | GPIO sortie |
| LED | — | PA5 | GPIO sortie (LED LD2) |
| PC | USB | PA2 / PA3 | USART2, 115 200 bauds |

Capteur et servo alimentés en 5 V, toutes les masses reliées.

## Principe

```mermaid
flowchart LR
    C[Compteur 0→149] --> A[Table : angle 15°→165°→15°]
    A --> S[PWM TIM3 → servo]
    T[PWM TIM1 → TRIG 10 µs] -.capteur.-> E[TIM4 PWM Input → durée écho en µs]
    E --> D[÷ 58 → distance en cm]
    D --> L{0 < d < 40 cm ?}
    L --> B[Buzzer + LED]
    A --> F[Trame 255, angle, distance]
    D --> F
    F --> U[USART2 → PC]
```

Le modèle tourne avec un pas fixe de **60 ms**. Le choix clé est de **faire travailler les timers matériels à la place du logiciel** :

- **TIM1** génère seul l'impulsion de déclenchement du capteur (10 µs toutes les 60 ms).
- **TIM4** en mode *PWM Input* remet son compteur à zéro au front montant de l'écho et capture la valeur au front descendant : il mesure donc directement la durée de l'écho, en µs.
- Avec un Prescaler de 15 sur une horloge à 16 MHz, 1 tick = 1 µs, ce qui rend tous les calculs directs. Par exemple, distance (cm) = durée (µs) / 58.

## Le modèle Simulink

[`simulink/radar_mory.slx`](simulink/radar_mory.slx) contient 4 chaînes de blocs :

1. **Balayage + servo** : *Counter Limited* → *1-D Lookup Table* → *Gain* + *Bias* (angle → rapport cyclique de 3 % à 12 %) → *PWM Output* TIM3.
2. **Capteur** : deux *Constant* → *PWM Output* TIM1 (TRIG) ; *Timer Capture* TIM4 CH2 → *Data Type Conversion* → *Gain* 1/58.
3. **Détection** : deux *Compare To Constant* (> 0 et < 40) → *Logical Operator* AND → deux *Digital Port Write* (buzzer, LED).
4. **Envoi PC** : trame de 3 octets `[255, angle, distance]` construite avec *Data Type Conversion*, *Saturation* et *Vector Concatenate*, puis envoyée par *UART/USART Write* (USART2).

## Configuration

**STM32CubeMX** ([`cubemx/radar_mory.ioc`](cubemx/radar_mory.ioc)) :
- MCU STM32F446RETx (et non la « Board » Nucleo, qui pré-configure des broches inutiles), horloge 16 MHz par défaut.
- SYS : Debug = Serial Wire, Timebase = **TIM6** (SysTick est réservé à Simulink).
- TIM3 : PSC 15, ARR 19 999. TIM1 : PSC 15, ARR 59 999, Pulse 10. TIM4 : PWM Input on CH1, PSC 15, ARR 65 535.
- Project Manager : *Do not generate the main()*, pilotes **LL**, *Visibility (Static)* décoché.

**Simulink** (Configuration Parameters) :
- Hardware board : STM32F4xx Based, avec le fichier .ioc indiqué dans *Build options*.
- Solver : Fixed-step, discrete, pas de 0.06 s, Stop time `inf`.
- USART2 Transmit mode : **Polling mode**.

## Utilisation

1. Ouvrir `simulink/radar_mory.slx` dans MATLAB/Simulink (R2026a) et indiquer le chemin du `.ioc` dans *Hardware Settings → Build options*.
2. Onglet **HARDWARE → Build, Deploy & Start**.
3. Ouvrir [`pc/radar.html`](pc/radar.html) dans Edge ou Chrome → **Connecter** → port STLink : le radar s'affiche en direct (Web Serial API).

Le dossier [`code_genere/`](code_genere/) contient, pour information, le C produit automatiquement par Simulink et CubeMX.

## Difficultés rencontrées

- **Blocs STM32 qui compilent mais plantent sur la carte.** Le package n'enregistre ses blocs (PWM, timers, UART) que lorsqu'on choisit la carte. Or un modèle copié ou renommé garde l'ancien nom dans ces déclarations, et le package l'ignore : le code d'initialisation des périphériques n'est alors pas inclus. Solution : créer le modèle, l'enregistrer avec son nom définitif, choisir la carte, puis seulement poser les blocs.
- **Aucune donnée reçue sur le PC.** L'USART2 était en mode interruption sans que l'interruption soit activée dans CubeMX. Le passage en *Polling mode* a résolu le problème.
- **Mesure de l'écho sans code.** La broche D8 n'est reliée à aucun timer utilisable en mode *PWM Input* en même temps que TIM1. L'écho a donc été déplacé sur D10 (TIM4).

## Suite prévue (V2)

- Écran OLED 0,91" (I2C) pour afficher distance et angle.
- Mode poursuite : la tourelle suit l'objet détecté (comparaison tout-ou-rien / P / PID, filtrage de la mesure).
- Liaison WiFi via un ESP32 pour afficher le radar à distance.

---

Projet réalisé par **Mory Moussa SYLLA**, étudiant en L3 EEA (Électronique, Énergie, Automatique) à l'Université de Lille.
