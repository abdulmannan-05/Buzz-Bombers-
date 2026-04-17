# ?? Buzz Bombers - SFML Recreation
### **CS1002: Programming Fundamentals (Fall 2024)**

<p align="center">
  <img src="https://img.shields.io/badge/C%2B%2B-00599C?style=for-the-badge&logo=c%2B%2B&logoColor=white" />
  <img src="https://img.shields.io/badge/SFML-8CC445?style=for-the-badge&logo=sfml&logoColor=white" />
</p>

---

## ?? Project Overview
[cite_start]This project is a recreation of the classic **Buzz Bombers** game released in 1983 by Mattel Electronics[cite: 10]. [cite_start]It features a spray can defending a garden against swarms of bees[cite: 10]. [cite_start]This implementation covers the core mechanics and advanced features introduced in **Phase 2**, including a high-score system and a custom Boss Level[cite: 127].

## ?? Gameplay Mechanics
* [cite_start]**The Spray Can:** Move left/right using arrow keys[cite: 32]. [cite_start]You start with three cans, each providing 56 sprays[cite: 33, 35].
* [cite_start]**Worker Bees (Yellow):** Move across tiers and turn into yellow honeycombs when sprayed[cite: 45, 46].
* [cite_start]**Killer Bees (White):** Fly much faster and turn into red honeycombs[cite: 49, 55].
* [cite_start]**The Hummingbird:** Your friend who eats honeycombs for points[cite: 61, 62].
* [cite_start]**Flowers:** Restrict player movement; if they trap your can, you lose a life[cite: 42, 43].

---

## ?? Advanced Features (Phase 2)
* [cite_start]**Boss Level (Level 4):** A final level with 20 regular bees, 15 fast bees, and 5 pre-generated hives[cite: 170, 172].
* **Infant Bee Mechanic:** Bees dynamically spawn from hives. [cite_start]If they reach the top, they mature into Hunter Bees[cite: 191, 197]. [cite_start]Hitting an Infant Bee results in a **500-point penalty**[cite: 200].
* **Power-Ups:** Dropped in the Boss Level when the Hummingbird eats honeycombs. [cite_start]Includes Speed and Height modifiers [cite: 171, 175-180, 182].
* [cite_start]**High-Score System:** Persistent top-10 leaderboard stored in a file[cite: 128, 137].

---

## ?? Scoring Chart
| Action | Points |
| :--- | :--- |
| Hitting a Worker Bee | [cite_start]100 Points [cite: 86] |
| Hitting a Killer Bee | [cite_start]1000 Points [cite: 86] |
| Eating a Yellow Honeycomb | [cite_start]500 - 1000 Points [cite: 86] |
| Eating a Red Honeycomb | [cite_start]1500 - 2000 Points [cite: 86] |
| Beehives (Completion Bonus) | [cite_start]1000 - 2000 Points [cite: 90-95] |

---

## ??? Installation & Setup
1.  **Clone the Repo:** `git clone https://github.com/abdulmannan-05/Buzz-Bombers.git`
2.  **Dependencies:** Ensure **SFML 2.x** is installed and linked in your IDE.
3.  **Compile:** Use the provided Visual Studio solution or a C++ compiler.
4.  **Run:** Execute the compiled `.exe` and ensure the `Textures/`, `Music/`, and `font/` folders are in the same directory.

---

## ????? Author
* **Abdul Mannan**
* **University:** FAST-NUCES, Islamabad