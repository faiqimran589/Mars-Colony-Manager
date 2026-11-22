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
2. [Project Details](#-project-details)
3. [Game Modes](#-game-modes)
4. [Game Rules](#-game-rules)
5. [Features](#-features)
6. [Program Flow](#-program-flow)
7. [Programming Constraints](#-programming-constraints)
8. [C++ Concepts Used](#-c-concepts-used)
9. [How We Built It: the 35-Part Method](#-how-we-built-it-the-35-part-method)
10. [Getting Started](#-getting-started)
11. [Project Structure](#-project-structure)
12. [Team](#-team)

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

## 📋 Project Details

| Item | Details |
|------|---------|
| **Project name** | Mars Colony Manager |
| **Type** | Console-based resource management simulation game |
| **Language** | C++ (standard C++ only, no external libraries) |
| **Course** | Programming Fundamentals |
| **Duration of a game** | 30 sols (days) |
| **Colony size** | 20 colonists (workers) |
| **Resources** | Oxygen, Water, Power, Food (each 0 to 100) |
| **Jobs** | Oxygen, Water, Power, Food, Repair |
| **Game modes** | Manual mode and Auto-run mode |
| **Level** | Single level: all resources start at 80, 30% daily event chance |
| **Player** | The player enters a commander name at the start; it appears in the welcome message and the final report |
| **Code size** | 35 functions in one file (`main.cpp`), written line by line from an algorithm guide |
| **Team** | 5 members, 7 functions each |

### 🎯 Objectives

- Build a complete, original program that shows strong logical thinking rather than simple record keeping.
- Practice the core Programming Fundamentals concepts: conditions, loops, functions, arrays, strings, searching, sorting, input checking and modular design.
- Make the program fun to use and easy to demonstrate: a full 30-sol simulation runs in seconds in auto-run mode.
- Divide the program into 35 small parts (one function each) so every team member writes and tests exactly 7 parts.

### 🧩 How the Program Works

1. The player enters a commander name, then chooses a mode from the main menu.
2. Workers are assigned to the five jobs (the total must be exactly 20).
3. Each sol, the program applies any balance rules (auto-run only), may trigger a random event, then updates all four resources.
4. After each update, the program checks whether any resource has reached 0 or Sol 30 has been completed.
5. At the end, a final report shows the result, events survived, weakest resource, score, rank and a tip.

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

### Status Labels

| Value | Label |
|-------|-------|
| below 20 | `CRITICAL` |
| 20 to 49 | `LOW` |
| 50 and above | `OK` |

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

- **Commander name** read at the start and shown in the reports
- **Main menu** that repeats until the player exits
- **Worker assignment** with input checking (total must be 20)
- **Status screen** with ASCII bars and labels (`OK`, `LOW`, `CRITICAL`)
- **Daily update engine** with production, consumption and dependency rules
- **Random events** with messages and repair-crew damage reduction
- **End check** for resource collapse or Sol 30 completion
- **Auto-run mode** with a day-by-day table
- **Final report** with result, events survived, weakest resource, resources sorted from weakest to strongest, score, rank and a tip

### Optional

- **Auto-balance rules** (up to 3 IF-THEN rules)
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

## 🔒 Programming Constraints

This project is built for **Programming Fundamentals**, so it only uses the basic tools of the course.

| ✅ Used | ❌ Not used |
|--------|------------|
| Variables, constants (`const`) and data types | Structs |
| `if` / `else if` / `else`, `switch` | Classes |
| `for`, `while`, `do-while` loops | Pointers |
| Functions with parameters, return values and a default argument | File handling |
| 1D arrays and a string array (`getline` for the name) | Recursion |
| Linear search and bubble sort | External libraries |
| `rand()` / `srand()` / `time()` | Graphics or GUI |
| Console input/output only | |

The program uses **standard C++ only**: `<iostream>`, `<iomanip>`, `<cstdlib>`, `<ctime>` and `<string>`.

---

## 🧠 C++ Concepts Used

| Concept | Where it is used |
|---------|------------------|
| Variables and data types | Day counter, scores, event values, menu choice |
| Constants (`const`) | Fixed rules (30 days, 20 workers, daily use) and the codes 1 to 5 for Oxygen, Water, Power, Food and Repair |
| Input/output (`cin`, `cout`, `iomanip`) | Menus, worker entry, aligned report columns with `setw` |
| Arithmetic and assignment operators | Daily update formulas, score, event chance |
| Relational and logical operators | Threshold checks, rule conditions, end conditions |
| `if` / `else if` / `else` | Status labels, power shortage effect, rank selection |
| Nested `if` | Auto rule: used, then below threshold, then enough workers |
| `switch` | Event text, applying events, rank names, main menu |
| `for` loop | Walking through the arrays, drawing `#` bars, report rows |
| `while` loop | Input checking; the sol loop of both game modes |
| `do-while` loop | Ask again until the worker total is 20; menu and play-again loops |
| `break` | Stop the sol loop as soon as the colony collapses |
| 1D arrays | `resource[]`, `workers[]`, `plan[]`, `fired[]`, the six rule arrays and `order[]` (slot 0 is never used) |
| Strings | `names[]` for the five job names, and `playerName` read with `getline` |
| Searching | `checkEnd` looks for the first resource that reached 0 |
| Sorting | `showFinalReport` sorts the resources from weakest to strongest (bubble sort) |
| Functions with parameters and return values | Every task is its own function (35 in total) |
| Default arguments | `printBar` with a default width |
| Function prototypes | Modular structure with declarations at the top of the file |
| Global and local variables | Shared colony state vs temporary values inside functions |
| Random numbers (`rand`, `srand`, `time`) | Random events; saved seed for replay |
| Input validation | `getValidInt` repeats until the number is in range; worker total must equal 20 |

---

## 🧱 How We Built It: the 35-Part Method

The program is cut into **35 parts**, one function per part. The whole algorithm is written in plain words, **one row = one line of C++**, so every member knows exactly what to write.

- **Part 0** is the shared top of the file: includes, constants, arrays, variables and function prototypes. Wareesha pastes it once, and nobody changes a name without telling the team.
- **Parts 1 to 34** are the functions, written in part order. **Part 35** is `main()`, at the end of the file.
- Parts are handed out in a **loop of 5**: Part 1 goes to Faiq, Part 2 to Areeb, Part 3 to Eshaal, Part 4 to Abu Bakar, Part 5 to Wareesha, then Part 6 goes back to Faiq, and so on. Every member gets exactly 7 parts.
- Each member has a **personal guide** with only their own 7 parts, and the team also has the full **master guide**.
- Every member's code is **reviewed by another member** (Faiq by Wareesha, Areeb by Faiq, Eshaal by Areeb, Abu Bakar by Eshaal, Wareesha by Abu Bakar), then the team **merges and tests together**.

| Member | Parts | Lines | Level |
|--------|-------|-------|-------|
| **Faiq** | 1, 6, 11, 16, 21, 26, 31 | 125 | Medium-Hard |
| **Areeb** | 2, 7, 12, 17, 22, 27, 32 | 112 | Medium-Hard |
| **Eshaal** | 3, 8, 13, 18, 23, 28, 33 | 107 | Medium |
| **Abu Bakar** | 4, 9, 14, 19, 24, 29, 34 | 121 | Medium |
| **Wareesha** | 5, 10, 15, 20, 25, 30, 35 (+ Part 0) | 126 | Medium-Hard |

---

## 🛠️ Getting Started

### Requirements

- A C++ compiler such as **g++** (C++11 or later)
- Any terminal or console

### Build and Run

```bash
# Clone the repository
git clone https://github.com/faiqimran589/Mars-Colony-Manager.git
cd Mars-Colony-Manager

# Compile
g++ -std=c++11 -o mars_colony main.cpp

# Run (Linux / macOS)
./mars_colony

# Run (Windows)
mars_colony.exe
```

### Working Together on GitHub

All the code is in one file, `main.cpp`, so follow this routine to avoid conflicts:

```bash
git pull                              # get the latest code first
# ... write or fix your own parts in main.cpp ...
git add main.cpp
git commit -m "Add Part 17 checkEnd"  # say which parts you changed
git push                              # share it with the team
```

Only edit your own parts, and always `git pull` before you `git push`.

### How to Play

1. Enter your commander name, then choose **Manual mode** or **Auto-run mode** from the main menu.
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

```
Mars-Colony-Manager/
├── main.cpp        # All 35 parts of the program
└── README.md       # Project documentation
```

Inside `main.cpp` the order is always the same:

1. `#include` lines and `using namespace std;`
2. Constants
3. Arrays and variables
4. Function prototypes
5. Parts 1 to 34 as functions, in part order
6. `int main()` (Part 35) at the very end

---

## 👥 Team

Each member writes 7 functions, chosen by the loop of 5 described above.

| Member | Parts | Functions |
|--------|-------|-----------|
| **Faiq** | 1, 6, 11, 16, 21, 26, 31 | `getValidInt`, `applyRules`, `printBar`, `printRule`, `generateEvent`, `autoRunMode`, `applyOneRule` |
| **Areeb** | 2, 7, 12, 17, 22, 27, 32 | `showMainMenu`, `getRule`, `printEventText`, `checkEnd`, `applyEvent`, `getResource`, `howToPlay` |
| **Eshaal** | 3, 8, 13, 18, 23, 28, 33 | `getWorkers`, `clamp`, `showStatus`, `resetGame`, `updateResources`, `getJobWorkers`, `calcScore` |
| **Abu Bakar** | 4, 9, 14, 19, 24, 29, 34 | `askYesNo`, `printName`, `printReportHeader`, `showFinalReport`, `simulateSol`, `addJobWorkers`, `getRank` |
| **Wareesha** | 5, 10, 15, 20, 25, 30, 35 | `askPlayAgain`, `printStatusLabel`, `printDayRow`, `setSeed`, `manualMode`, `moveWorkers`, `main` (and Part 0) |

**Course:** Programming Fundamentals · **University:** NUTECH University · **Semester:** 1

---

<div align="center">

*Built with C++ and a lot of oxygen management.* 🌌

</div>
