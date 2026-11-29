# Radar à ultrasons — STM32 NUCLEO-F446RE + Simulink

Radar qui balaie de 15° à 165° avec un servomoteur, mesure la distance avec un capteur HC-SR04, déclenche une alarme (buzzer + LED) quand un objet est à moins de 40 cm, et affiche le balayage en temps réel sur le PC.

**Le firmware est entièrement conçu en blocs Simulink : aucune ligne de C écrite à la main.** Les broches et les timers sont configurés dans STM32CubeMX, puis Simulink (Embedded Coder + STM32 Microcontroller Blockset) génère, compile et flashe le code sur la carte.

<p align="center">
  <img src="media/demo_radar.gif" alt="Démonstration : balayage et affichage radar" width="300">
</p>

<p align="center">
  🎬 <a href="media/demo_radar.mp4"><b>Voir la vidéo de démonstration</b></a> (balayage, détection de la main, alarme et affichage radar sur le PC)
</p>

| Montage | Vue d'ensemble |
| --- | --- |
| ![Montage vu de dessus](images/montage_dessus.jpg) | ![Vue d'ensemble du montage](images/montage_vue2.jpg) |

*Capteur HC-SR04 fixé sur le palonnier du servomoteur, buzzer sur la plaque d'essai, NUCLEO-F446RE reliée au PC par USB.*

## Sommaire

1. [Matériel et câblage](#1-matériel-et-câblage)
2. [Principe de fonctionnement](#2-principe-de-fonctionnement)
3. [Le modèle Simulink, bloc par bloc](#3-le-modèle-simulink-bloc-par-bloc)
4. [Configuration STM32CubeMX](#4-configuration-stm32cubemx)
5. [Réglages du modèle Simulink](#5-réglages-du-modèle-simulink)
6. [Déployer et tester](#6-déployer-et-tester)
7. [Difficultés rencontrées](#7-difficultés-rencontrées)
8. [Suite prévue (V2)](#8-suite-prévue-v2)

---

## 1. Matériel et câblage

| Composant | Rôle |
| --- | --- |
| NUCLEO-F446RE (STM32F446RE, Cortex-M4) | Carte de commande |
| Servomoteur 9 g | Fait tourner le capteur (balayage) |
| HC-SR04 | Mesure de distance par ultrasons (2 cm à 4 m) |
| Buzzer actif | Alarme sonore |
| LED LD2 (intégrée, PA5) | Alarme visuelle |
| Câble USB (ST-LINK) | Flashage + liaison série vers le PC |

| Composant | Broche Nucleo | Broche STM32 | Périphérique utilisé |
| --- | --- | --- | --- |
| Servo — signal | D9 | PC7 | TIM3 CH2 (PWM 50 Hz) |
| HC-SR04 — TRIG | D7 | PA8 | TIM1 CH1 (PWM : impulsion de 10 µs toutes les 60 ms) |
| HC-SR04 — ECHO | D10 | PB6 | TIM4 CH1 en mode *PWM Input* |
| Buzzer (+) | D6 | PB10 | GPIO sortie |
| LED | — | PA5 | GPIO sortie (LED LD2 de la carte) |
| PC | USB | PA2 / PA3 | USART2, 115 200 bauds |

Capteur et servo alimentés en 5 V, toutes les masses (GND) reliées.

---

## 2. Principe de fonctionnement

```mermaid
flowchart LR
    C[Compteur 0→149] --> A[Table : angle 15°→165°→15°]
    A --> S[PWM TIM3 → servo]
    T[PWM TIM1 → TRIG 10 µs] -.capteur.-> E[TIM4 PWM Input → durée de l'écho en µs]
    E --> D[÷ 58 → distance en cm]
    D --> L{0 < d < 40 cm ?}
    L --> B[Buzzer + LED]
    A --> F[Trame 255, angle, distance]
    D --> F
    F --> U[USART2 → PC]
```

Le modèle s'exécute toutes les **60 ms**. L'idée clé du projet est de **faire travailler les timers matériels du STM32 à la place du logiciel** :

- **TIM1** génère tout seul l'impulsion de déclenchement du capteur (10 µs toutes les 60 ms). Aucun code ne gère le TRIG.
- **TIM4** en mode *PWM Input* remet son compteur à zéro au front montant de l'écho et mémorise sa valeur au front descendant. Il mesure donc directement **la durée de l'écho, en microsecondes**.
- **Base de temps commune** : horloge 16 MHz, avec un Prescaler de 15 → le timer compte à 16 MHz / 16 = 1 MHz, donc **1 tick = 1 µs**. Tous les calculs deviennent directs.

**Pourquoi diviser par 58 ?** Le son va à environ 340 m/s, soit 0,034 cm/µs. L'écho fait l'aller-retour, donc distance = durée × 0,034 / 2 = durée / 58 (en cm).

---

## 3. Le modèle Simulink, bloc par bloc

Fichier : [`simulink/radar_mory.slx`](simulink/radar_mory.slx)

![Modèle complet](images/modele_complet.png)

Le modèle est composé de **4 chaînes indépendantes**. Les blocs marqués **STM32** viennent du *STM32 Microcontroller Blockset* : ce sont eux qui pilotent le matériel.

### Chaîne 1 — Balayage et servo

![Chaîne servo](images/chaine1_servo.png)

| Bloc | Bibliothèque | Réglages | Rôle |
| --- | --- | --- | --- |
| **Compteur** | Simulink → Sources → *Counter Limited* | Upper limit = 149, Sample time = 0.06 | Compte 0, 1, 2… 149 puis recommence. 150 pas × 60 ms = un aller-retour complet en 9 s. |
| **Angle balayage** | Simulink → Lookup Tables → *1-D Lookup Table* | Breakpoints = `[0 75 149]`, Table = `[15 165 15]`, Extrapolation = Clip, Output = double | Transforme le compteur en triangle : 0 → 15°, 75 → 165°, 149 → 15°. On évite *Repeating Sequence*, qui est un bloc en temps continu et ne peut pas être généré pour la carte. |
| **deg vers pourcent** | Simulink → Math Operations → *Gain* | Gain = `9/180` | Convertit l'angle en rapport cyclique : 180° → 9 %. |
| **+3 pourcent** | Simulink → Math Operations → *Bias* | Bias = `3` | Décale de 3 %. Résultat : 0° → 3 % (0,6 ms) et 180° → 12 % (2,4 ms) sur une période de 20 ms, la plage standard d'un servo. |
| **Servo TIM3 CH2** | STM32 → *PWM Output* | Timer = TIM3, Channel 2 coché (Channel 1 décoché), Duty cycle unit = Percentage | Écrit le rapport cyclique dans TIM3 : le signal PWM 50 Hz sort sur D9. |

### Chaîne 2 — Mesure de distance (HC-SR04)

![Chaîne capteur](images/chaine2_capteur.png)

| Bloc | Bibliothèque | Réglages | Rôle |
| --- | --- | --- | --- |
| **10 us** | Simulink → Sources → *Constant* | Value = 10, type uint32, Sample time = 0.06 | Durée de l'impulsion TRIG, en ticks de 1 µs. |
| **Sortie ON** | Simulink → Sources → *Constant* | Value = true, type boolean, Sample time = 0.06 | Active la sortie de TIM1. |
| **Trigger TIM1 CH1** | STM32 → *PWM Output* | Timer = TIM1, Channel 1, Duty cycle unit = **Counts**, *Main output enable input* coché | Avec une période de 60 000 µs et une valeur de 10, TIM1 sort une impulsion de 10 µs toutes les 60 ms sur D7. TIM1 étant un timer « avancé », sa sortie reste bloquée tant que le bit MOE n'est pas mis à 1, d'où l'entrée *MOE* reliée à *Sortie ON*. |
| **Periode TIM4 CH1** | STM32 → *Timer Capture* | Timer = TIM4, Channel = CH1, Sample time = 0.06 | Active le canal 1 de TIM4, utilisé par le mode PWM Input. Sa valeur n'est pas utilisée. |
| **Ignore** | Simulink → Sinks → *Terminator* | — | Termine proprement la sortie inutilisée. |
| **Echo TIM4 CH2** | STM32 → *Timer Capture* | Timer = TIM4, Channel = CH2, Sample time = 0.06 | Lit la valeur capturée au front descendant de l'écho : **la durée de l'écho en µs**. |
| **en double** | Simulink → Signal Attributes → *Data Type Conversion* | Output = double | Le timer renvoie un entier (uint16) ; on passe en double pour le calcul. |
| **us vers cm** | Simulink → Math Operations → *Gain* | Gain = `1/58` | Convertit la durée en distance (cm). |

### Chaîne 3 — Détection et alarme

![Chaîne détection](images/chaine3_detection.png)

| Bloc | Bibliothèque | Réglages | Rôle |
| --- | --- | --- | --- |
| **plus de 0 cm** | Simulink → Logic and Bit Operations → *Compare To Constant* | Operator = `>`, Constant = 0 | Écarte les mesures nulles (pas d'écho). |
| **moins de 40 cm** | *Compare To Constant* | Operator = `<`, Constant = 40 | Seuil d'alarme. |
| **ET** | Simulink → Logic and Bit Operations → *Logical Operator* | Operator = AND | Alarme si 0 < distance < 40 cm. |
| **Buzzer PB10** | STM32 → *Digital Port Write* | Port = GPIOB, Pin = `[10]` | Allume le buzzer actif (D6). |
| **LED PA5** | STM32 → *Digital Port Write* | Port = GPIOA, Pin = `[5]` | Allume la LED verte de la carte. |

### Chaîne 4 — Envoi des mesures au PC

![Chaîne envoi PC](images/chaine4_envoi_pc.png)

| Bloc | Bibliothèque | Réglages | Rôle |
| --- | --- | --- | --- |
| **Debut trame 255** | *Constant* | Value = 255, type uint8, Sample time = 0.06 | Octet de début de trame, pour que le PC sache où commence chaque mesure. |
| **angle en octet** | *Data Type Conversion* | Output = uint8, saturation cochée | Angle (0 à 180) sur un octet. |
| **0 a 254 cm** | Simulink → Discontinuities → *Saturation* | Upper = 254, Lower = 0 | Limite la distance pour qu'elle ne vaille jamais 255 (réservé au début de trame). |
| **distance en octet** | *Data Type Conversion* | Output = uint8, saturation cochée | Distance sur un octet. |
| **Trame** | Simulink → Signal Routing → *Vector Concatenate* | Number of inputs = 3 | Assemble la trame `[255, angle, distance]`. |
| **Envoi PC USART2** | STM32 → *UART/USART Write* | Module = USART2, Blocking mode coché, timeout 0.01 | Envoie les 3 octets au PC par le câble USB (port COM virtuel du ST-LINK). |

Le PC décode cette trame dans [`pc/radar.html`](pc/radar.html) (Web Serial API, 115 200 bauds) et dessine le radar.

---

## 4. Configuration STM32CubeMX

Fichier : [`cubemx/radar_mory.ioc`](cubemx/radar_mory.ioc). C'est lui qui décide **quelles broches et quels périphériques existent** ; les blocs Simulink ne font que les utiliser.

**Choix de la puce.** Projet créé à partir du **MCU STM32F446RETx** (onglet *MCU/MPU Selector*), et non de la *Board* NUCLEO-F446RE, qui pré-configure des broches et une horloge inutiles ici. Horloge laissée par défaut : **HSI 16 MHz**.

![Brochage final](images/cubemx_pinout.png)

### SYS

Debug = **Serial Wire** (flashage par le ST-LINK) ; Timebase Source = **TIM6** (SysTick est réservé à l'ordonnanceur Simulink).

![SYS](images/cubemx_sys.png)

### Timers et USART

| Périphérique | Mode | Prescaler | Counter Period | Autre |
| --- | --- | --- | --- | --- |
| **TIM3** (PC7) | Channel2 = PWM Generation CH2 | 15 | 19 999 (20 ms → 50 Hz) | — |
| **TIM1** (PA8) | Channel1 = PWM Generation CH1 | 15 | 59 999 (60 ms) | Pulse = 10 (10 µs) |
| **TIM4** (PB6) | Internal Clock + Combined Channels = **PWM Input on CH1** | 15 | 65 535 | Slave Mode Reset / TI1FP1 réglés automatiquement par CubeMX |
| **USART2** (PA2/PA3) | Asynchronous | — | — | 115 200 bauds, 8N1 |
| **PB10, PA5** | GPIO_Output | — | — | — |

<details>
<summary>Captures des réglages (cliquer pour afficher)</summary>

**TIM3 — servo**
![TIM3](images/cubemx_tim3.png)

**TIM1 — TRIG**
![TIM1 mode](images/cubemx_tim1_mode.png) ![TIM1 pulse](images/cubemx_tim1_pulse.png)

**TIM4 — ECHO (PWM Input)**
![TIM4 mode](images/cubemx_tim4_mode.png) ![TIM4 paramètres](images/cubemx_tim4_params.png)

**USART2**
![USART2](images/cubemx_usart2.png)

</details>

### Project Manager (obligatoire pour Simulink)

- *Project* : Toolchain = STM32CubeIDE, **Do not generate the main()** coché (Simulink fournit son propre `main`), *Generate Under Root* décoché.
- *Advanced Settings* : tous les pilotes en **LL**, colonne **Visibility (Static)** entièrement décochée (Simulink doit pouvoir appeler les fonctions `MX_..._Init`).

![Project](images/cubemx_project.png)
![Advanced Settings](images/cubemx_advanced.png)

On enregistre le `.ioc` sans cliquer sur *Generate Code* : Simulink régénère le code CubeMX à chaque déploiement.

---

## 5. Réglages du modèle Simulink

Dans l'ordre (l'ordre compte, voir [Difficultés](#7-difficultés-rencontrées)) :

1. *Blank Model*, **enregistré tout de suite** sous son nom définitif.
2. *APPS → Run on Hardware Board* → **STM32F4xx Based**.
3. Ruban *HARDWARE* : **Stop Time = `inf`** (sinon le programme s'arrête sur la carte au bout de 10 s).
4. *Hardware Settings → Solver* : Fixed-step, **discrete**, pas = **0.06** s.

   ![Solver](images/simulink_solver.png)

5. *Hardware Implementation → Target hardware resources → Build options* : **STM32CubeMX project file** = le `.ioc`.

   ![Build options](images/simulink_build_options.png)

6. *Target hardware resources → UART/USART* : **USART2 Transmit mode = Polling mode**.

   ![USART](images/simulink_usart.png)

7. Seulement ensuite : poser et relier les blocs.

---

## 6. Déployer et tester

1. Carte branchée en USB, câblage conforme au tableau.
2. Onglet *HARDWARE* → **Build, Deploy & Start** (2 à 4 min). Si CubeMX affiche « Firmware Location Error », cliquer *OK*.
3. Attendre « Download verified successfully ».
4. Le servo balaie ; une main à moins de 40 cm déclenche buzzer + LED.
5. Ouvrir [`pc/radar.html`](pc/radar.html) dans Edge ou Chrome → **Connecter** → port STLink : le radar s'affiche en direct.

Le dossier [`code_genere/`](code_genere/) contient, pour information, le C produit automatiquement par Simulink (`radar_mory.c`) et par CubeMX (`main_cubemx.c`).

---

## 7. Difficultés rencontrées

| Symptôme | Cause | Solution |
| --- | --- | --- |
| Les blocs STM32 compilent mais la carte ne fait rien | Le package n'enregistre ses blocs (PWM, timers, UART) qu'au choix de la carte, avec le nom du modèle. Un modèle **copié ou renommé** garde l'ancien nom : ses blocs sont ignorés et leur code d'initialisation n'est pas inclus | Créer le modèle, l'enregistrer sous son nom définitif, choisir la carte, **puis** poser les blocs |
| Aucune donnée sur le PC | USART2 en mode interruption, interruption non activée dans CubeMX | *USART2 Transmit mode* = Polling mode |
| Impossible de mesurer l'écho sans code sur D8 | PA9 (D8) n'offre pas de timer utilisable en *PWM Input* en même temps que TIM1 | ECHO déplacé sur D10 (PB6 = TIM4 CH1) |
| Erreur « SysTick … timebase » | Base de temps HAL sur SysTick | SYS → Timebase Source = TIM6 |
| Erreur « static … visibility » | Fonctions `MX_..._Init` déclarées `static` | Décocher *Visibility (Static)* |
| Erreur « continuous sample time » | Bloc en temps continu (*Repeating Sequence*…) | Compteur + Lookup Table, tout en discret |

---

## 8. Suite prévue (V2)

- Écran OLED 0,91" (I2C) pour afficher distance et angle.
- Mode poursuite : la tourelle suit l'objet détecté, avec comparaison de lois de commande (tout-ou-rien, P, PID) et filtrage de la mesure.
- Liaison WiFi via un ESP32 pour afficher le radar à distance.

---

Projet réalisé par **Mory Moussa SYLLA**, étudiant en L3 EEA (Électronique, Énergie, Automatique) à l'Université de Lille.
