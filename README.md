<div align="center">

# 🚀 Mars Colony Manager

**A console-based resource management simulation written in C++**

![Language](https://img.shields.io/badge/language-C%2B%2B-00599C?logo=cplusplus&logoColor=white)
![Interface](https://img.shields.io/badge/interface-console-black)
![Course](https://img.shields.io/badge/course-Programming%20Fundamentals-orange)
![University](https://img.shields.io/badge/NUTECH-Semester%201-blue)

*Keep 20 colonists alive on Mars for 30 sols. One empty tank and the mission is over.*

</div>

---

## 📑 Table of Contents

1. [Overview](#-overview)
2. [Game Modes](#-game-modes)
3. [Game Rules](#-game-rules)
4. [Features](#-features)
5. [Program Flow](#-program-flow)
6. [Sample Output](#-sample-output)
7. [Programming Constraints](#-programming-constraints)
8. [C++ Concepts Used](#-c-concepts-used)
9. [Getting Started](#-getting-started)
10. [Project Structure](#-project-structure)
11. [Team](#-team)

---

## 🌍 Overview

**Mars Colony Manager** is a text-only simulation game. You command a small colony of **20 colonists** on Mars for **30 days (called sols)**.

The colony depends on four resources:

| Resource | Role |
|----------|------|
| 🫁 **Oxygen** | Breathable air |
| 💧 **Water** | Drinking water and farming |
| ⚡ **Power** | Runs life support and production |
| 🌾 **Food** | Feeds the colony |

Every sol, colonists consume resources, workers produce them, and random events such as dust storms or equipment failures disturb the balance.

- If **any resource reaches 0**, the colony is **lost**.
- If the colony **reaches Sol 30**, the mission **succeeds** and a score and rank are shown.

---

## 🎮 Game Modes

| Mode | How it works |
|------|--------------|
| **Manual mode** | You assign the 20 workers every day, see the status screen and the next random event. Direct control. |
| **Auto-run mode** | You enter the starting plan and up to **3 balance rules** once. The program then simulates all 30 sols by itself and prints a day-by-day report and the final result. |

### ⚙️ Auto-Balance Rules (signature feature)

In auto-run mode you can write simple rules that the program checks every day:

```
IF Oxygen < 30 THEN move 2 workers from Power to Oxygen
```

- Rules are checked inside the daily loop.
- Workers are moved **only if the source job has enough people**.
- The report records which rule was applied on each day.

---

## 📜 Game Rules

### Starting State

- All four resources start at **80** (valid range: **0 to 100**).
- **20 workers** are split among 5 jobs: Oxygen, Water, Power, Food, Repair.
- The total must equal exactly **20** (input is validated).

### Daily Update

| Resource | Daily change | Dependency |
|----------|--------------|------------|
| Oxygen | `+ oxygenWorkers - 4` | If **Power < 30**, production is halved |
| Water | `+ waterWorkers - 4` | If **Power < 30**, production is halved |
| Power | `+ powerWorkers - 3` | None (storms damage it) |
| Food | `+ foodWorkers - 4` | If **Water < 20**, production is halved |

After every update, each value is clamped between **0 and 100**.

> 💡 With 4 workers on each production job the colony is exactly balanced. The remaining 4 workers can go to Repair or be moved to the weakest resource.

### Random Events

Each day there is a **30% chance** of an event. If one happens, it is chosen with `rand() % 5`:

| Event | Effect (before repair reduction) |
|-------|----------------------------------|
| 🌪️ Dust storm | Power −25 |
| 🔧 Equipment failure | Oxygen −20 |
| 💦 Water leak | Water −20 |
| 🦠 Crop disease | Food −20 |
| 🚢 Supply ship arrives | Water +15 and Food +15 *(good event)* |

**Repair workers** add no resource, but each Repair worker reduces event damage by **10%**, up to a maximum of **50%**.

### Win, Lose, Score and Rank

- **Lose:** any resource reaches 0 on any sol.
- **Win:** the colony completes Sol 30.

```
Score = (days survived × 10) + (average of the 4 resources) + (events survived × 5)
```

| Rank | Condition |
|------|-----------|
| 🥇 **Commander** | Survived 30 sols and score of **350 or more** |
| 🥈 **Survivor** | Survived 30 sols with a lower score |
| 🥉 **Cadet** | Colony lost on Sol **15 or later** |
| ❌ **Failed Mission** | Colony lost **before** Sol 15 |

---

## ✨ Features

### Essential

- **Main menu** that repeats until the player exits
- **Worker assignment** with input validation (total must be 20)
- **Status screen** with ASCII bars and labels (`OK`, `LOW`, `CRITICAL`)
- **Daily update engine** with production, consumption and dependency rules
- **Random events** with messages and repair-crew damage reduction
- **End check** for resource collapse or Sol 30 completion
- **Auto-run mode** with a day-by-day table
- **Final report** with result, events survived, weakest resource, score, rank and a tip

### Optional

- **Auto-balance rules** (up to 3 IF-THEN rules)
- **Compare two plans** using the same random seed
- **Replay with same seed** via `srand()`
- **Quick summary** option (final result only)
- **How to play** screen inside the program

---

## 🔄 Program Flow

Both modes share the same daily engine. Auto-run mode adds the rule step and repeats without asking the player.

```mermaid
flowchart TD
    A[Main Menu] --> B[Manual Mode]
    A --> C[Auto-Run Mode]
    B --> D[Assign workers each day]
    C --> E[Set plan and rules once]
    D --> F
    E --> F

    subgraph F [Daily Loop - same engine for both modes]
        direction TB
        G[Apply rules<br/>auto mode only] --> H[Random event<br/>chance based]
        H --> I[Daily update<br/>produce and consume]
        I --> J[Show day log]
        J --> K{Any resource at 0?}
        K -- No --> G
    end

    K -- Yes --> L[Colony lost]
    K -- Sol 30 reached --> M[Colony survives]
    L --> N[Final report and rank]
    M --> N
```

---

## 🖥️ Sample Output

### Main Menu

```
==============================================
         MARS COLONY MANAGER - v1.0
==============================================
 1. Manual mode (decide every day)
 2. Auto-run mode (plan once, run 30 days)
 3. Compare two plans
 4. How to play
 0. Exit
----------------------------------------------
Enter your choice: _
```

### Manual Mode: Daily Status

```
================ SOL 7 / 30 ================
 Oxygen [#######---] 72%  OK
 Water  [#####-----] 48%  LOW
 Power  [######----] 60%  OK
 Food   [####------] 41%  LOW
----------------------------------------------
 Workers: Oxygen 4 | Water 5 | Power 4 | Food 5 | Repair 2
 EVENT: Dust storm! Power -25 (repair crew reduced it to -20)
----------------------------------------------
 Assign workers for Sol 8 (total must be 20)
 Oxygen workers: _
```

### Auto-Run Setup

```
--------------- AUTO-RUN SETUP ---------------
 Workers (total 20): Oxygen 4 Water 5 Power 4 Food 5 Repair 2
 Balance rules (up to 3):
  Rule 1: IF Oxygen < 30 THEN move 2 workers from Power to Oxygen
  Rule 2: IF Water < 25 THEN move 1 worker from Repair to Water
  Rule 3: (none)
 Run simulation? (y/n): y
```

### Auto-Run Report

```
=============== AUTO-RUN REPORT ===============
 Day  Oxygen  Water  Power  Food  Event / rule applied
   1      76     76     77    76  -
   2      72     73     74    72  -
   3      68     70     49    68  Dust storm (Power -25)
   4      64     67     46    64  -
   5      60     64     29    60  Low power: production halved
  ...
  29      41     38     52    35  -
  30      38     34     50    31  -
```

### Final Result

**Success**

```
================ FINAL RESULT ================
 Result : COLONY SURVIVED 30 SOLS
 Events survived : 7   Rules applied: 5
 Weakest resource: Food 31% (Sol 30)
 Score : 372
 Rank  : COMMANDER
 Tip   : Food was your weakest resource.
 Play again? (y/n): _
```

**Failure**

```
================ FINAL RESULT ================
 Result : COLONY LOST ON SOL 18 (Water = 0)
 Events survived : 4   Rules applied: 2
 Weakest resource: Water 0% (Sol 18)
 Score : 211
 Rank  : CADET
 Tip   : Put more workers on Water.
 Play again? (y/n): _
```

---

## 🔒 Programming Constraints

This project is built for **Programming Fundamentals**, so it follows strict rules.

| ✅ Allowed | ❌ Not allowed |
|-----------|----------------|
| Variables and data types | Arrays |
| `if` / `else`, `switch` | Structs |
| `for`, `while`, `do-while` loops | Classes |
| Functions (including pass by reference) | Pointers |
| `rand()` / `srand()` | File handling |
| Console input/output only | Recursion |

The program uses **standard C++ only**, with no GUI and no external libraries.

---

## 🧠 C++ Concepts Used

| Concept | Where it is used |
|---------|------------------|
| Variables and data types | Resource levels, day counter, worker counts, score, menu choice |
| Constants (`const`) | Fixed rules: 30 days, 20 workers, daily consumption values |
| Input/output (`cin`, `cout`, `iomanip`) | Menus, worker entry, aligned report columns with `setw` |
| Arithmetic and assignment operators | Daily update formulas, score, event chance |
| Relational and logical operators | Threshold checks, rule conditions, end conditions |
| `if` / `else if` / `else` | Status labels, power shortage effect, rank selection |
| Nested `if` | Auto rule: used, then below threshold, then enough workers |
| `switch` | Main menu choice, event type |
| `for` loop | 30-day simulation, drawing `#` bars, report rows |
| `while` loop | Repeat menu until exit; run while colony is alive |
| `do-while` loop | Ask again until worker total equals 20 |
| `break` / `continue` | Stop the simulation when the colony collapses |
| Functions (`void` and return type) | Every task is its own function |
| Parameters and return values | Passing resources to display and score functions |
| Pass by reference | Moving workers, applying events |
| Global and local variables | Shared colony state vs temporary calculations |
| Default arguments | Bar drawing with a default width |
| Function prototypes | Modular structure with declarations at the top |
| Random numbers (`rand`, `srand`, `time`) | Random events; fixed seed for replay |
| Ternary operator | Clamping a value between 0 and 100 |
| Type casting | Average of resources for the score |
| Input validation (`cin.fail`, `cin.clear`, `cin.ignore`) | Rejecting letters and negative numbers |

---

## 🛠️ Getting Started

### Requirements

- A C++ compiler such as **g++** (C++11 or later)
- Any terminal or console

### Build and Run

```bash
# Clone the repository
git clone <your-repository-url>
cd mars-colony-manager

# Compile
g++ -std=c++11 -o mars_colony main.cpp

# Run (Linux / macOS)
./mars_colony

# Run (Windows)
mars_colony.exe
```

> Replace `main.cpp` with your actual file name if it differs.

### How to Play

1. Choose **Manual mode** or **Auto-run mode** from the main menu.
2. Assign all **20 workers** across Oxygen, Water, Power, Food and Repair.
3. Keep every resource above **0** until **Sol 30**.
4. Check your **score and rank** in the final report.

**Tips**

- Four workers on each production job keeps the colony balanced.
- Use Repair workers to soften bad events.
- Watch Power: below 30, Oxygen and Water production is halved.
- Watch Water: below 20, Food production is halved.

---

## 📁 Project Structure

> Update this section to match your final files.

```
mars-colony-manager/
├── main.cpp        # Source code
└── README.md       # Project documentation
```

---

## 👥 Team

> Team details will be added here.

| Member | Role | Responsibilities |
|--------|------|------------------|
| *TBD* | *TBD* | *TBD* |
| *TBD* | *TBD* | *TBD* |
| *TBD* | *TBD* | *TBD* |
| *TBD* | *TBD* | *TBD* |
| *TBD* | *TBD* | *TBD* |

**Course:** Programming Fundamentals · **University:** NUTECH University · **Semester:** 1

---

<div align="center">

*Built with C++ and a lot of oxygen management.* 🌌

</div>
