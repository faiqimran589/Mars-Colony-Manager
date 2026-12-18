<div align="center">

# 🚀 Mars Colony Manager

**A Mars Colony Survival and Resource Management Simulation developed in C++, featuring SFML and OpenGL, with AI assistance for graphical development.**

![Language](https://img.shields.io/badge/language-C%2B%2B-00599C?logo=cplusplus&logoColor=white)
![Graphics](https://img.shields.io/badge/graphics-SFML%202.6.1-green)
![OpenGL](https://img.shields.io/badge/3D-OpenGL-blue)
![AI](https://img.shields.io/badge/graphics-AI%20assisted-purple)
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
10. [Graphics and AI-Assisted Development](#-graphics-and-ai-assisted-development)
11. [Getting Started](#-getting-started)
12. [Running the Game (.exe)](#-running-the-game-exe)
13. [Project Structure](#-project-structure)
14. [Team](#-team)
15. [GitHub Contribution Statistics](#-github-contribution-statistics)

---

## 🌍 Overview

**Mars Colony Manager** is a resource management simulation game where you command a small colony of **20 colonists** on Mars for **30 days (called sols)**.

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
| **Type** | Resource management and survival simulation game |
| **Language** | C++ |
| **Graphics** | SFML 2.6.1 and OpenGL |
| **Development assistance** | AI-assisted graphical development |
| **Course** | Programming Fundamentals |
| **Duration of a game** | 30 sols (days) |
| **Colony size** | 20 colonists (workers) |
| **Resources** | Oxygen, Water, Power, Food (each 0 to 100) |
| **Jobs** | Oxygen, Water, Power, Food, Repair |
| **Game modes** | Manual mode and Auto-run mode |
| **Level** | Single level: all resources start at 80, 30% daily event chance |
| **Player** | The player enters a commander name at the start |
| **Original code structure** | 35 functions in `main.cpp` |
| **Team** | 5 members |

### 🎯 Objectives

- Build a complete, original program that demonstrates logical thinking and problem-solving.
- Practice core Programming Fundamentals concepts: conditions, loops, functions, arrays, strings, searching, sorting, input checking and modular design.
- Make the program interactive and easy to demonstrate.
- Divide the original program into 35 small parts so every team member has a defined contribution.
- Extend the project with graphical elements and a more engaging game experience.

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
| **Manual mode** | You assign the 20 workers every day, see the status screen and the next random event. |
| **Auto-run mode** | You enter the starting plan and up to **3 balance rules** once. The program then simulates all 30 sols by itself and prints a day-by-day report and the final result. |

### ⚙️ Auto-Balance Rules

In auto-run mode you can write simple rules that the program checks every day:

```text
IF Oxygen < 30 THEN move 2 workers from Power to Oxygen
```

- Rules are checked inside the daily loop.
- Workers are moved only if the source job has enough people.
- The report records which rule was applied on each day.

---

## 📜 Game Rules

### Starting State

- All four resources start at **80** (valid range: **0 to 100**).
- **20 workers** are split among 5 jobs: Oxygen, Water, Power, Food and Repair.
- The total must equal exactly **20** (input is validated).

### Daily Update

| Resource | Daily change | Dependency |
|----------|--------------|------------|
| Oxygen | `+ oxygenWorkers - 4` | If **Power < 30**, production is halved |
| Water | `+ waterWorkers - 4` | If **Power < 30**, production is halved |
| Power | `+ powerWorkers - 3` | None (storms damage it) |
| Food | `+ foodWorkers - 4` | If **Water < 20**, production is halved |

After every update, each value is clamped between **0 and 100**.

> 💡 With 4 workers on each production job the colony is balanced. The remaining 4 workers can go to Repair or be moved to the weakest resource.

### Status Labels

| Value | Label |
|-------|-------|
| Below 20 | `CRITICAL` |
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

- **Lose:** Any resource reaches 0 on any sol.
- **Win:** The colony completes Sol 30.

```text
Score = (days survived × 10) + (average of the 4 resources) + (events survived × 5)
```

| Rank | Condition |
|------|-----------|
| 🥇 **Commander** | Survived 30 sols and score of 350 or more |
| 🥈 **Survivor** | Survived 30 sols with a lower score |
| 🥉 **Cadet** | Colony lost on Sol 15 or later |
| ❌ **Failed Mission** | Colony lost before Sol 15 |

---

## ✨ Features

### Essential

- **Commander name** read at the start and shown in reports.
- **Main menu** that repeats until the player exits.
- **Worker assignment** with input checking (total must be 20).
- **Status screen** with resource levels and labels.
- **Daily update engine** with production, consumption and dependency rules.
- **Random events** with messages and repair-crew damage reduction.
- **End check** for resource collapse or Sol 30 completion.
- **Auto-run mode** with a day-by-day report.
- **Final report** with result, events survived, weakest resource, score, rank and a tip.

### Additional Features

- **Auto-balance rules** (up to 3 IF-THEN rules).
- **Replay with same seed** via `srand()`.
- **Quick summary** option.
- **How to play** screen inside the program.
- **Graphical presentation** using SFML and OpenGL.
- **3D graphical elements** in the SFML/OpenGL version.
- **Visual assets** integrated into the project.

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
        G[Apply rules - auto mode only] --> H[Random event]
        H --> I[Daily update]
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

The original project was built for **Programming Fundamentals**, focusing on the basic tools of the course.

| Used | Not used in the original console implementation |
|------|-----------------------------------------------|
| Variables, constants (`const`) and data types | Structs |
| `if` / `else if` / `else`, `switch` | Classes |
| `for`, `while`, `do-while` loops | Pointers |
| Functions with parameters and return values | File handling |
| 1D arrays and strings | Recursion |
| Linear search and bubble sort | Advanced data structures |
| `rand()` / `srand()` / `time()` | — |
| Console input/output | — |

The original console program uses standard C++ headers such as `<iostream>`, `<iomanip>`, `<cstdlib>`, `<ctime>` and `<string>`. The graphical version additionally uses SFML and OpenGL.

---

## 🧠 C++ Concepts Used

| Concept | Where it is used |
|---------|------------------|
| Variables and data types | Day counter, scores, event values and menu choice |
| Constants (`const`) | Fixed rules such as 30 days, 20 workers and daily resource usage |
| Input/output (`cin`, `cout`, `iomanip`) | Menus, worker entry and aligned report columns with `setw` |
| Arithmetic and assignment operators | Daily update formulas, score and event chance |
| Relational and logical operators | Threshold checks, rule conditions and end conditions |
| `if` / `else if` / `else` | Status labels, power shortage effect and rank selection |
| Nested `if` | Auto rule conditions and worker availability |
| `switch` | Event text, applying events, rank names and main menu |
| `for` loop | Walking through arrays, drawing bars and report rows |
| `while` loop | Input checking and sol loop |
| `do-while` loop | Worker total validation, menu and play-again loops |
| `break` | Stop the sol loop as soon as the colony collapses |
| 1D arrays | `resource[]`, `workers[]`, `plan[]`, `fired[]`, rule arrays and `order[]` |
| Strings | Job names and `playerName` |
| Searching | Checking the first resource that reached 0 |
| Sorting | Sorting resources from weakest to strongest using bubble sort |
| Functions | Each task is separated into functions |
| Default arguments | `printBar` with a default width |
| Function prototypes | Modular structure with declarations at the top |
| Global and local variables | Shared colony state and temporary function values |
| Random numbers | Random events using `rand()`, `srand()` and `time()` |
| Input validation | Repeating input until valid values are entered |

---

## 🧱 How We Built It: the 35-Part Method

The original program is divided into **35 parts**, one function per part. The algorithm is written in plain words, one row at a time, so every member knows exactly what to implement.

- **Part 0** is the shared top of the file: includes, constants, arrays, variables and function prototypes. Wareesha pastes it once, and nobody changes a name without telling the team.
- **Parts 1 to 34** are the functions, written in part order. **Part 35** is `main()`, at the end of the file.
- Parts are handed out in a **loop of 5**: Part 1 goes to Faiq, Part 2 to Areeb, Part 3 to Eshaal, Part 4 to Abu Bakar, Part 5 to Wareesha, then Part 6 goes back to Faiq, and so on.
- Each member has a personal guide with their own 7 parts, and the team also has the full master guide.
- Every member's code is reviewed by another member, then the team merges and tests together.

| Member | Parts | Lines | Level |
|--------|-------|-------|-------|
| **Faiq** | 1, 6, 11, 16, 21, 26, 31 | 125 | Medium-Hard |
| **Areeb** | 2, 7, 12, 17, 22, 27, 32 | 112 | Medium-Hard |
| **Eshaal** | 3, 8, 13, 18, 23, 28, 33 | 107 | Medium |
| **Abu Bakar** | 4, 9, 14, 19, 24, 29, 34 | 121 | Medium |
| **Wareesha** | 5, 10, 15, 20, 25, 30, 35 (+ Part 0) | 126 | Medium-Hard |

---

## 🎨 Graphics and AI-Assisted Development

The project was initially developed as a C++ console-based simulation for the Programming Fundamentals course. It was later extended with graphical capabilities.

### Technologies Used

| Technology | Purpose |
|------------|---------|
| **C++** | Main programming language and game logic |
| **SFML 2.6.1** | Window creation, graphics, rendering and multimedia functionality |
| **OpenGL** | 3D graphics and rendering |
| **MinGW GCC 13.1.0** | C++ compiler used to build the Windows executable |
| **AI assistance** | Used to assist in adding graphical elements and improving the visual presentation of the game |

### SFML and OpenGL

SFML provides the multimedia functionality required to create a graphical window and display visual elements. OpenGL is used for 3D rendering.

The graphical version uses the SFML graphics, window and system libraries, along with OpenGL where required.

### AI-Assisted Graphics Development

AI tools were used to assist in adding graphical elements and enhancing the visual presentation of the game. The original game logic and Programming Fundamentals implementation were developed by the team.

---

## 🛠️ Getting Started

### Requirements for Developers

To compile and modify the source code, the following tools are required:

- **Visual Studio Code** or another C++ editor.
- **MinGW GCC 13.1.0 (64-bit, SEH)** compiler.
- **SFML 2.6.1** development files.
- **OpenGL** support.
- Windows operating system.

### Installation

1. Install MinGW GCC 13.1.0.
2. Extract MinGW to `C:\mingw64`.
3. Download SFML 2.6.1 compatible with MinGW GCC 13.1.0 (64-bit, SEH).
4. Extract SFML to `C:\SFML-2.6.1`.
5. Add the following folders to your system PATH:

```text
C:\mingw64\bin
C:\SFML-2.6.1\bin
```

### Build and Run

Open the project folder in the terminal and compile the graphical source file:

```powershell
g++ mars_sfml3d.cpp -o mars_sfml3d.exe -IC:\SFML-2.6.1\include -LC:\SFML-2.6.1\lib -lsfml-graphics -lsfml-window -lsfml-system -lopengl32
```

Set the runtime path and run:

```powershell
$env:Path = "C:\SFML-2.6.1\bin;C:\mingw64\bin;" + $env:Path
.\mars_sfml3d.exe
```

**Note:** The command above builds `mars_sfml3d.cpp`. If you are building a different source file or a combined project, the compilation command may need to be adjusted.

### Working Together on GitHub

All team members can collaborate through the GitHub repository.

```bash
git pull
# Make your changes
git add .
git commit -m "Describe your changes"
git push
```

Always pull the latest code before making changes and pushing your work.

---

## ▶️ Running the Game (.exe)

**You do not need to install VS Code, MinGW or SFML just to play the precompiled game**, provided the executable is packaged with its required runtime files.

If you only want to play the game:

1. Open the GitHub repository:
   https://github.com/faiqimran589/Mars-Colony-Manager
2. Download the project as a ZIP file.
3. Extract the ZIP file.
4. Open the extracted project folder.
5. Locate `mars_sfml3d.exe`.
6. Double-click the `.exe` file to launch the game.

### Important

For the game to run correctly:

- Keep the required SFML DLL files in the same folder as the `.exe`.
- Keep the `assets` folder in its expected location.
- Do not move or rename required asset files.
- If Windows shows a missing DLL error, the required runtime DLL has not been included or cannot be found.

The required SFML runtime DLLs for this graphics build include:

```text
sfml-graphics-2.dll
sfml-window-2.dll
sfml-system-2.dll
```

This means players can simply extract the project and launch the executable without setting up a C++ development environment.

---

## 📁 Project Structure

The project contains the original C++ implementation, the graphical source code, the executable and supporting assets.

```text
Mars-Colony-Manager/
│
├── main.cpp
├── mars_sfml3d.cpp
├── mars_sfml3d.exe
│
├── assets/
│   └── [Game images and other visual assets]
│
├── .vscode/
│   └── c_cpp_properties.json
│
└── README.md
```

*The exact files may vary depending on the latest version of the repository.*

---

## 👥 Team

The project was developed collaboratively by five team members.

### Original Programming Fundamentals Contributions

Each member was assigned seven functions through the 35-part method.

| Member | Parts | Functions |
|--------|-------|-----------|
| **Faiq** | 1, 6, 11, 16, 21, 26, 31 | `getValidInt`, `applyRules`, `printBar`, `printRule`, `generateEvent`, `autoRunMode`, `applyOneRule` |
| **Areeb** | 2, 7, 12, 17, 22, 27, 32 | `showMainMenu`, `getRule`, `printEventText`, `checkEnd`, `applyEvent`, `getResource`, `howToPlay` |
| **Eshaal** | 3, 8, 13, 18, 23, 28, 33 | `getWorkers`, `clamp`, `showStatus`, `resetGame`, `updateResources`, `getJobWorkers`, `calcScore` |
| **Abu Bakar** | 4, 9, 14, 19, 24, 29, 34 | `askYesNo`, `printName`, `printReportHeader`, `showFinalReport`, `simulateSol`, `addJobWorkers`, `getRank` |
| **Wareesha** | 5, 10, 15, 20, 25, 30, 35 | `askPlayAgain`, `printStatusLabel`, `printDayRow`, `setSeed`, `manualMode`, `moveWorkers`, `main` (and Part 0) |

### Graphical Development Responsibilities

| Member | Contribution |
|--------|--------------|
| **Abu Bakar** | Worked on the first half of the SFML graphical implementation. |
| **Eshaal** | Worked on the second half of the SFML graphical implementation. |
| **Areeb** | Added visual assets used in the project. |
| **Faiq** | Handled library setup, compiler configuration, SFML integration and OpenGL setup. |
| **Wareesha** | Contributed to the original shared project structure and 35-part implementation. |

**Course:** Programming Fundamentals  
**University:** NUTECH University  
**Semester:** 1

---

## 📊 GitHub Contribution Statistics

The following statistics represent each team member's activity in the project's GitHub repository.

| Team Member | GitHub Username | Commits | Lines Added (+) | Lines Deleted (-) |
|-------------|-----------------|--------:|---------------:|------------------:|
| **Faiq** | `faiqimran589` | 17 | 1,193 | 536 |
| **Areeb** | `Areeb5713` | 9 | 174 | 12 |
| **Wareesha** | `wareesha-spec` | 9 | 324 | 11 |
| **Eshaal** | `abbasieshaal316-jpg` | 6 | 1,467 | 13 |
| **Abu Bakar** | `muhammada2u21k1r-gif` | 5 | 1,667 | 18 |

### Overall Repository Activity

| Statistic | Total |
|-----------|------:|
| **Total commits** | 46 |
| **Lines added** | 4,825 |
| **Lines deleted** | 590 |

*Statistics are based on the GitHub contribution graph at the time of documentation. Lines added or deleted indicate repository changes and do not necessarily represent the overall effort or quality of an individual's contribution.*

---

<div align="center">

*Built with C++, teamwork, graphical development and a lot of oxygen management.* 🌌

</div>