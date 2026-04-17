# Buzz Bombers: SFML Arcade Recreation
### CS1002: Programming Fundamentals | FAST-NUCES Islamabad

## Project Overview
This project is a recreation of the 1983 Buzz Bombers classic. Developed using C++ and SFML, it features a spray can defending a garden against swarms of bees. This implementation includes core mechanics and advanced Phase 2 features.

## Gameplay Mechanics
* **Spray Can:** Control movement with Arrow Keys. Each can holds 56 sprays.
* **Worker Bees:** Move in tiers and turn into yellow honeycombs when sprayed.
* **Killer Bees:** Fast-moving threats that turn into red honeycombs.
* **Hummingbird:** Friendly ally that clears honeycombs for bonus points.
* **Flowers:** Restrict movement; if trapped, the spray can is lost.

## Phase 2: Advanced Features
* **Boss Level (Level 4):** A final challenge with 20 regular bees, 15 fast bees, and 5 hives.
* **Infant Bee Mechanic:** Bees dynamically spawn from hives. If they reach the top, they mature into Hunter Bees. Hitting an infant results in a 500-point penalty.
* **Power-Ups:** Dropped in the Boss Level when the hummingbird eats honeycombs.
* **High-Score System:** Persistent top-10 leaderboard stored in a local file.

## Scoring System
| Action | Points |
| :--- | :--- |
| Hit a Worker Bee | 100 Points |
| Hit a Killer Bee | 1000 Points |
| Yellow Honeycomb (Eaten) | 500 - 1000 Points |
| Red Honeycomb (Eaten) | 1500 - 2000 Points |
| Level Completion (Per Hive) | 1000 - 2000 Points |

## Installation & Setup
1. Clone the repository to your local machine.
2. Ensure SFML 2.x is correctly linked in your project settings.
3. Keep Textures/, Music/, and font/ folders in the root directory.
4. Run the compiled executable to start the game.

## Author
**Abdul Mannan** FAST-NUCES, Islamabad