# Space Wars - 2 Player Space Battle

Ένα 2-player space shooter γραμμένο σε **C++** με τη βιβλιοθήκη **SGG**. Δύο διαστημόπλοια μάχονται με laser, αποφεύγοντας μετεωρίτες, σε 3 επίπεδα δυσκολίας.

## Screenshots

### Main Menu
![Main Menu](screenshots/menu.png)

### Επιλογή Δυσκολίας
![Select Difficulty](screenshots/difficulty.png)

### Gameplay
![Gameplay](screenshots/gameplay.png)

## Πώς να τρέξεις

1. Extract το zip σε φάκελο
2. Άνοιξε `SpaceWars.sln` στο Visual Studio 2022
3. **Debug | x64** -> **F5**

## Ροή παιχνιδιού

1. **Main Menu** - ENTER ξεκινάει
2. **Name Entry** - Γράψε το όνομα κάθε παίκτη + ENTER
3. **Difficulty** - Επέλεξε Easy/Medium/Hard με Up/Down + ENTER
4. **Countdown** - 3, 2, 1, FIGHT!
5. **Gameplay** - Μάχη με laser, μετεωρίτες
6. **End Screen** - 3 επιλογές:
   - NEXT ROUND: Ξαναπαίξε (κρατάει score)
   - CHANGE LEVEL: Αλλαγή δυσκολίας
   - MAIN MENU: Πίσω στην αρχή

## Controls

| Παίκτης | Κίνηση | Shoot |
|---------|--------|-------|
| P1 | W A S D | R |
| P2 | Arrows | L |

Στα μενού: **Up/Down** επιλογή, **ENTER** επιβεβαίωση, **ESC** πίσω

## Δυσκολία

| Level | Μετεωρίτες | Ταχύτητα spawn |
|-------|-----------|---------------|
| Easy | Max 2 | Κάθε 4 sec |
| Medium | Max 4 | Κάθε 2.5 sec |
| Hard | Max 7 | Κάθε 1.5 sec |

## Αρχεία κώδικα

| Αρχείο | Τι κάνει |
|--------|---------|
| main.cpp | Entry point (WinMain, χωρίς console) |
| gamestate.h/cpp | Manager: μενού, names, difficulty, gameplay, end screen, score |
| gameobject.h/cpp | Base class για όλα τα game objects |
| level.h/cpp | Background + update/draw παικτών |
| player.h/cpp | Player 1: WASD + R, laser, collision |
| player2.h/cpp | Player 2: Arrows + L, laser, collision |
| Bullet.h/cpp | Laser beam: glow, κίνηση, collision |
| Asteroid.h/cpp | Μετεωρίτης: spawn, κίνηση, bounce, damage |
| util.h | SETCOLOR macro |
| utility.h | checkCollision function |

## Δομή φακέλων

```
SpaceWars/
├── SpaceWars.sln          <- Ανοίγεις ΑΥΤΟ
├── SpaceWars/             <- Source code (.cpp, .h)
├── bin/assets/            <- Εικόνες, ήχοι, font
├── bin/*.dll              <- Runtime DLLs
├── include/sgg/           <- SGG library headers
├── lib/                   <- SGG library files
└── README.md              <- Αυτό το αρχείο
```
