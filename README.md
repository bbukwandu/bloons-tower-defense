# Bloons Tower Defense

A console-based tower defense game in C++ inspired by Bloons Tower Defense.
Built for CMSC 202 (Computer Science II) at UMBC.

## What it does

The player buys and places monkeys on a path to stop waves of bloons from
reaching the end. Each round spawns more bloons with increasing health.
Popping bloons earns money to buy and upgrade monkeys.

## Gameplay

Starting resources:
- **100 lives**
- **10 money**
- **Path length: 3 locations**

Each round:
1. New bloons spawn at the start of the path
2. Monkeys attack bloons at their location
3. Popped bloons earn money
4. Surviving bloons move forward
5. Bloons reaching the end deal damage equal to their health

## Menu Options

| Option | Description |
|---|---|
| 1 | View Map |
| 2 | Buy New Monkey |
| 3 | Improve Existing Monkey |
| 4 | Progress Round |
| 5 | Check Stats |
| 6 | Quit |

## Monkey Types

| Monkey | Cost | Damage | Attack Style |
|---|---|---|---|
| Dart | 2 | 1 | Hits first bloon at its location |
| Boomerang | 4 | 1 | Hits all bloons at its location twice |
| Bomb | 6 | 1 | Hits all bloons at its location |

## Bloon Health and Colors

| Color | Health |
|---|---|
| Red | 1 |
| Blue | 2 |
| Green | 3 |
| Yellow | 4 |
| Pink | 5 |
| Black | 6+ |

Bloons change color as they take damage. A yellow bloon (4 HP) taking 2 damage
becomes blue (2 HP).

## Round Progression

Each round spawns one bloon per health level up to the current round number:
- Round 1: 1 red bloon
- Round 2: 1 red + 1 blue
- Round 3: 1 red + 1 blue + 1 green
- And so on...

## Class Hierarchy
Bloon (abstract base)
└── Basic
Monkey (abstract base)
├── Dart
├── Boomerang
└── Bomb
Game (manages all game state)

## Project Structure

| File | Description |
|---|---|
| `Bloon.h` / `Bloon.cpp` | Abstract base class for all bloons |
| `Basic.h` / `Basic.cpp` | Basic bloon implementation |
| `Monkey.h` / `Monkey.cpp` | Abstract base class for all monkeys |
| `Dart.h` / `Dart.cpp` | Dart monkey — single target |
| `Boomerang.h` / `Boomerang.cpp` | Boomerang monkey — hits twice |
| `Bomb.h` / `Bomb.cpp` | Bomb monkey — area of effect |
| `Game.h` / `Game.cpp` | Game loop, state management, and logic |
| `proj4.cpp` | Entry point |
| `proj4_sample1.txt` | Sample game output |

## How to Build and Run

```bash
# Build
make proj4

# Run
make run

# Check for memory leaks
make val
```

## Technical Concepts

- Inheritance and polymorphism
- Abstract base classes
- Pure virtual functions
- Virtual destructors
- Dynamic memory management
- Vectors of pointers
- Object-oriented game design
- Resource management
- Simulation loops
- Game state tracking
- Operator overloading

## Course

CMSC 202 — Computer Science II, University of Maryland Baltimore County (UMBC)