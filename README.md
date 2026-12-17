# RTOS µC/OS-II sur Nios II (Altera DE2-115)

Application temps réel multitâches développée en C sous **µC/OS-II** sur un processeur softcore **Nios II** (FPGA **Cyclone IV `EP4CE115F29C7N`**, carte **Altera DE2-115**). Ce dépôt regroupe les réalisations, analyses et démonstrations.

## Présentation et objectifs

L'objectif de ce travail pratique est de prendre en main une architecture matérielle embarquée existante basée sur Nios II et de mettre en œuvre les mécanismes fondamentaux d'un système d'exploitation temps réel (**RTOS**) :

- Déployer une architecture matérielle Nios II sur FPGA et développer des applications sous **Nios II Software Build Tools for Eclipse**.
- Créer, configurer, ordonnancer et analyser des tâches multitâches sous **µC/OS-II** (priorités, périodicités, suivi CPU et cycle de vie).
- Gérer l'accès concurrent à une ressource matérielle partagée (**écran LCD**) à l'aide de **sémaphores**.
- Assurer la régularité temporelle d'un système de **comptage et d'affichage sur LEDs (`LEDG`)** et sur console JTAG UART.

## Environnement matériel et logiciel

| Composant | Détails |
| :--- | :--- |
| **Carte de développement** | Terasic / Altera **DE2-115** |
| **FPGA** | Intel / Altera **Cyclone IV E (`EP4CE115F29C7N`)** |
| **Processeur softcore** | **Nios II** (architecture `DE2_115_SOPC`, programmée via **USB-Blaster / JTAG**) |
| **RTOS** | **µC/OS-II** (inclus dans le BSP Nios II) |
| **Outils** | **Quartus II**, **Nios II Software Build Tools for Eclipse** |
| **Langage** | C embarqué (accès matériel via HAL Altera / `altera_avalon_pio_regs.h`) |

> **Note sur la plateforme matérielle :** L'architecture de démonstration matérielle d'origine (`DE2_115_NIOS_DEVICE_LED`, incluant le fichier `.v`, le projet `.qpf`/`.qsf` et les fichiers générés `.sopcinfo`/`.sof`) provient du CD fourni par Terasic avec la carte DE2-115. Elle n'est **pas redistribuée** dans ce dépôt afin de respecter ses conditions de licence.

## Structure du dépôt

```text
RTOS-uCOS-II-NIOS-II-DE2-115/
├── README.md
├── .gitignore
├── src/
│   ├── part1_tasks/
│   │   ├── hello_ucosii.c           # Création de tâches, priorités et délais
│   │   └── hello2_ucosii.c          # 4 tâches, périodicités, statistiques CPU, version & suppression
│   ├── part2_semaphore_lcd/
│   │   ├── semaphore.c              # Riri / Fifi / Loulou + sémaphore LCDSem
│   │   ├── LCD.c                    # Driver LCD (origine Altera, modifié par Ingo Sander)
│   │   └── LCD.h
│   └── part3_counter_led/
│       └── compteur.c               # Compteur temps réel et affichage sur LEDG / console
├── config/
│   ├── settings.bsp                 # Configuration du BSP et des services µC/OS-II activés
│   └── system.h                     # Définitions matérielles et adresses de base (LEDG_BASE, LCD_BASE...)
└── docs/
    ├── compte_rendu.pdf             # À retirer si non inclus
    └── screenshots/                 # Captures console, LCD et LEDs
```


> Les sous-dossiers de `src/` correspondent à des exercices indépendants contenant chacun leur propre fonction `main()`. Un seul exercice doit être compilé à la fois dans un projet applicatif Eclipse.

## Travaux réalisés

### Partie 1 — Gestion et ordonnancement des tâches

- **Prise en main (`hello_ucosii.c`) :** analyse et commentaire complet du code source, en particulier des paramètres de `OSTaskCreateExt()`, du démarrage de l'ordonnanceur via `OSStart()` et de la mise en sommeil via `OSTimeDlyHMSM()`. Identification de la tâche la plus prioritaire (en µC/OS-II, une valeur numérique de priorité plus faible correspond à une priorité plus élevée).
- **Multitâche et priorités (`hello2_ucosii.c`) :** ajout de `task3` (priorité `3`) et `task4` (priorité `4`), puis modification de l'ordre des priorités afin de vérifier le changement d'ordre d'exécution sur la console.
- **Périodicités différenciées :** configuration de périodes distinctes (1 s pour `task1`, 2 s pour `task2`, 3 s pour `task3` et `task4`).
- **Statistiques temps réel :** ajout d'une tâche dédiée à l'affichage du taux d'utilisation CPU, du nombre de tâches actives et du nombre de changements de contexte par seconde (`OSCPUUsage`, `OSTaskCtr`, `OSCtxSwCtr`).
- **Cycle de vie d'une tâche :** désactivation des quatre tâches initiales et création d'une tâche unique affichant la version de l'OS (`OSVersion()`) avant de s'autodétruire (`OSTaskDel()`).

### Partie 2 — Accès à une ressource partagée (LCD) et sémaphores

- **Mise en évidence du conflit :** intégration des pilotes `LCD.c` / `LCD.h` et création de trois tâches **Riri** (priorité `1`), **Fifi** (priorité `2`) et **Loulou** (priorité `3`) écrivant chacune leur nom sur la ligne 1 et `"tout va bien..."` sur la ligne 2. Sans synchronisation (avec ou sans écriture initiale dans `main()`), les écritures se préemptent et s'entremêlent à l'écran.
- **Exclusion mutuelle (`OSSemPend` / `OSSemPost`) :** déclaration globale du gestionnaire `OS_EVENT *LCDSem;` et initialisation par `OSSemCreate(1)` (en convention µC/OS-II, `1` indique la ressource libre et `0` la ressource occupée). L'encadrement de la section critique par `OSSemPend()` et `OSSemPost()` garantit un affichage lisible à tour de rôle.
- **Comparaison avec `OSSemAccept()` :** mise en œuvre de l'appel non bloquant `OSSemAccept()`. Contrairement à `OSSemPend()`, cette fonction retourne immédiatement `0` si le sémaphore est indisponible sans suspendre la tâche :
  - **Avec test de la valeur de retour (`if (OSSemAccept(LCDSem) > 0)`) :** avec des périodes identiques, la tâche la plus prioritaire (`Riri`) accède systématiquement à l'écran tandis que `Fifi` et `Loulou` sautent l'affichage (famine d'accès au LCD).
  - **Sans test de la valeur de retour :** perte de l'exclusion mutuelle et nouveau mélange des textes sur l'écran.

### Partie 3 — Comptage régulier et affichage sur LEDs (`compteur.c`)

- **Version initiale :** `task2` (priorité `2`) incrémente un compteur toutes les secondes ; `task1` (priorité `1`) écrit la valeur sur les LEDs vertes (`LEDG_BASE`) et l'affiche sur la console toutes les 3 secondes.
- **Observations :** affichage par sauts de `3` (`0, 3, 6, ...`), dérive lente due aux délais relatifs (`OSTimeDlyHMSM`) et gigue causée par la préemption de `task2` par `task1` lors des appels lents `printf()` sur le JTAG UART.
- **Solutions mises en œuvre pour un comptage régulier :**
  1. **Inversion des priorités :** attribution d'une priorité supérieure à la tâche de comptage `task2` par rapport à la tâche d'affichage `task1`.
  2. **Cadencement absolu :** calcul des échéances exactes via `OSTimeGet()` et `OSTimeDly()` (`OS_TICKS_PER_SEC`) afin d'éviter la dérive cumulative.
  3. **Synchronisation inter-tâches :** ajout d'un sémaphore de synchronisation (`CountSem`) entre `task2` (`OSSemPost`) et `task1` (`OSSemPend`) pour déclencher un affichage régulier sans perturber le comptage.

## Démonstration et résultats

Les preuves d'exécution sur la carte **DE2-115** (captures d'écran de la console Nios II, de l'écran LCD et des LEDs `LEDG`, ainsi que les vidéos/GIF de démonstration) sont regroupées dans le dossier [`docs/`](docs/) 

**Captures d'écran (Parties 1, 2 et 3) ** 
**Vidéos / GIF de démonstration ** 

## Reproduire le projet sur carte DE2-115

1. **Architecture matérielle (Quartus II) :** copier le projet de démonstration `DE2_115_NIOS_DEVICE_LED` depuis les ressources Terasic DE2-115, ouvrir `DE2_115_NIOS_DEVICE_LED.qpf`, compiler pour générer le fichier `.sof`, puis programmer le FPGA via **Tools → Programmer** (**USB-Blaster / JTAG**).
2. **Projet logiciel (Nios II Eclipse) :** définir un workspace sans espace ni accent, créer un projet via **File → New → Nios II Application and BSP from Template** en sélectionnant `DE2_115_SOPC.sopcinfo` et le modèle **Hello MicroC/OS-II**.
3. **Intégration d'une partie :** remplacer le fichier source d'exemple par celui de la partie souhaitée (`src/part1_tasks/`, `src/part2_semaphore_lcd/` ou `src/part3_counter_led/`), ajuster le `Makefile` (`C_SRCS`) si nécessaire, vérifier que les services µC/OS-II requis sont activés dans le BSP, puis lancer **Build All** et **Run** sur la cible **Nios II Hardware**.

## Crédits et licences

- **Templates logiciels :** fichiers de base soumis à la licence d'origine d'**Altera Corporation** (conservée dans les fichiers `.c`).
- **Driver LCD :** `LCD.c` / `LCD.h` issus d'Altera et adaptés par Ingo Sander.
- **Plateforme matérielle de référence :** démonstration `DE2_115_NIOS_DEVICE_LED` par **Terasic Technologies Inc.** (non incluse dans ce dépôt).
