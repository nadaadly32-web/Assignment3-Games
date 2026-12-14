# 🎮 Board Games Collection

### A C++ Object-Oriented Programming Group Project

<p align="center">
  <strong>One Framework. Eleven Games. Endless Ways to Play.</strong>
</p>

<p align="center">
  <img src="https://img.shields.io/badge/C%2B%2B-17-00599C?style=for-the-badge&logo=cplusplus&logoColor=white" alt="C++17"/>
  <img src="https://img.shields.io/badge/Paradigm-OOP-7B2CBF?style=for-the-badge" alt="OOP"/>
  <img src="https://img.shields.io/badge/Games-11-16A085?style=for-the-badge" alt="11 Games"/>
  <img src="https://img.shields.io/badge/Interface-Console%20%26%20GUI-0078D6?style=for-the-badge" alt="Console and GUI"/>
  <img src="https://img.shields.io/badge/Team-Project-E76F51?style=for-the-badge" alt="Team Project"/>
</p>

A collection of **11 unique board games**, brought together through a unified C++ framework.

Built with creativity and Object-Oriented Programming principles, this project explores reusable design, strategic AI, and interactive gaming experiences.

---

## 📑 Table of Contents
<div align="center">

| 🎮 Overview & Design | 🚀 Development & Team |
|:---:|:---:|
| [✨ Project Highlights](#-project-highlights) | [🚀 Getting Started](#-getting-started) |
| [🕹️ The Games](#-the-games) | [📁 Project Structure](#-project-structure) |
| [🏗️ Project Architecture](#-project-architecture) | [🧠 OOP Principles](#-object-oriented-programming-principles) |
| [🖥️ User Interfaces](#-user-interfaces) | [👥 Meet the Team](#-meet-the-team) |
| [🛠️ Technologies Used](#-technologies-used) | [🎯 What We Learned](#-what-we-learned) |
</div>

---

## ✨ Project Highlights

- **11 Different Games:** Explore a diverse collection of classic and creative board games.
- **Unified Game Framework:** All games are integrated through a shared framework.
- **Object-Oriented Design:** Demonstrates inheritance, polymorphism, encapsulation, and abstraction.
- **Multiple Playing Modes:** Supports human players, random computer opponents, and AI opponents in supported games.
- **Two Interfaces:** Includes a console-based application and a Windows graphical interface.
- **Game-Specific Logic:** Each game has its own board implementation, rules, valid moves, and winning conditions.
- **Artificial Intelligence:** Selected games feature intelligent computer players using Minimax-based algorithms.

---

## 🕹️ The Games

Our collection features eleven different games, each offering a unique experience.

| # | Game | Description |
|---|---|---|
| 1 | 🧱 **Obstacles Tic-Tac-Toe** | A Tic-Tac-Toe variation that introduces obstacles into the board. |
| 2 | ♾️ **Infinity Tic-Tac-Toe** | A dynamic variation with a limited number of marks, keeping the board constantly evolving. |
| 3 | 🌟 **Ultimate Tic-Tac-Toe** | A strategic game consisting of nine smaller Tic-Tac-Toe boards arranged into one larger board. |
| 4 | 🔤 **SUS** | A letter-based game where players compete to form the word SUS. |
| 5 | 🔵 **Four-In-A-Row** | A connection-based game where players aim to align four symbols. |
| 6 | ❎ **Five-by-Five Tic-Tac-Toe** | An expanded Tic-Tac-Toe experience played on a 5×5 board. |
| 7 | 📝 **Word Tic-Tac-Toe** | A word-based variation where players use letters to create valid words. |
| 8 | 💀 **Misere Tic-Tac-Toe** | A reverse-style Tic-Tac-Toe game where completing a line is something players must avoid. |
| 9 | 💎 **Diamond Tic-Tac-Toe** | A creative variation featuring a diamond-shaped playable board. |
| 10 | 🎯 **Four-by-Four Tic-Tac-Toe** | A variation featuring a 4×4 board and movable pieces. |
| 11 | 🔺 **Pyramid Tic-Tac-Toe** | A geometric Tic-Tac-Toe variation played on a pyramid-shaped board. |

---

## 🏗️ Project Architecture

> **Designed around one idea: Build once, reuse everywhere.**

Rather than developing eleven completely independent games, we created a shared framework that provides the foundation for all game implementations.

The project is built around `BoardGame_Framework.h`, which provides the essential components needed to manage different board games through a common architecture.

### 🧩 1. The Shared Framework

The framework acts as the backbone of the application. It separates general game functionality from individual game rules.

| Component | Responsibility |
|---|---|
| **Board** | An abstract base class responsible for board representation, dimensions, and game-related operations. |
| **Player** | Represents players and provides the foundation for different player types. |
| **Move** | Represents a move on the board, including support for piece-movement games. |
| **GameEngine** | Coordinates the game flow, manages turns, and handles game progression. |
| **ConsoleUI** | Provides reusable functionality for console interaction and player input. |
| **RandomPlayer** | Implements computer players that select random valid moves. |

### 🔧 2. Individual Game Implementations

Each game builds upon the shared framework while maintaining its own identity.

Every implementation handles its specific:

- Board representation and initialization.
- Valid move generation.
- Move validation and board updates.
- Winning and drawing conditions.
- Special rules and game mechanics.
- User interaction and player configuration.

This approach allows us to introduce completely different gameplay experiences without duplicating the entire game infrastructure.

### 🤖 3. Artificial Intelligence

To make the experience more challenging, selected games include intelligent computer opponents using different decision-making strategies.

Our AI implementations include:

- **Minimax:** Evaluates possible future moves to select strategic decisions.
- **Alpha-Beta Pruning:** Optimizes Minimax game-tree searching by eliminating branches that cannot influence the final decision.
- **Greedy with One-Ply Lookahead:** Evaluates the immediate outcomes of available moves and selects the move that appears most beneficial based on the current game state.

These algorithms demonstrate different approaches to decision-making and show how artificial intelligence can be integrated into the shared game architecture.

### 🔄 4. How Everything Works Together

The framework connects the different components into one consistent game flow:

```text
          GAME SELECTION
               |
               v
        PLAYER CONFIGURATION
               |
               v
          GAME ENGINE
               |
         +-----+-----+
         |           |
         v           v
      GAME BOARD   PLAYERS
         |           |
         |      +----+------+
         |      |    |      |
         |    HUMAN RANDOM  AI
         |      |    |      |
         +------+----+------+
               |
               v
         VALIDATE MOVE
               |
               v
          UPDATE BOARD
               |
               v
        CHECK GAME STATUS
               |
         +-----+-----+
         |           |
      Game Over   Continue
         |           |
         v           |
        RESULT <-----+
```

This modular structure makes the project easier to maintain, extend, and integrate with different user interfaces.

---

## 🖥️ User Interfaces

> **Two ways to play. One shared gaming experience.**

The project provides both a traditional console application and a graphical Windows application, allowing players to interact with the same collection of games through different interfaces.

### 💻 1. Console Application

**Terminal-Based Gaming Experience**

The console application provides a straightforward, menu-driven gaming experience.

Players can:

- Browse and select from the eleven available games.
- Configure their players before starting.
- Play through an interactive terminal interface.
- Follow turns and game progress through console messages.
- View game results and winning conditions.

**Main entry point:** `Main.cpp`

### 🪟 2. Windows Graphical Interface

**A More Visual and Interactive Experience**

For a more visual experience, we also developed a graphical interface using the **Windows API**.

Instead of interacting entirely through terminal commands, players can interact directly with the game through a graphical window.

**Key features include:**

- **Interactive Game Menu:** Choose between all eleven available games.
- **Clickable Game Boards:** Make moves directly by selecting board cells.
- **Player Configuration:** Choose between Human, Random, and Smart AI player types where supported.
- **Custom Player Names:** Enter names for human players.
- **Game Controls:** Restart a game or return to the main menu.
- **Live Game Updates:** Follow the current turn, game status, and relevant scores.
- **Game-Specific Interaction:** Supports special interactions such as selecting a piece and destination in Four-by-Four Tic-Tac-Toe.

**Main entry point:** `GUI_main.cpp`

### ⚙️ 3. Shared Game Logic

One of the important aspects of our implementation is that the graphical interface does not require a completely separate version of every game.

Both interfaces use the same game boards and underlying game logic.

This separation allows us to maintain consistent rules and gameplay while presenting different ways to interact with the application.

---

## 🛠️ Technologies Used

| Technology | Purpose |
|---|---|
| **C++17** | Core programming language |
| **Object-Oriented Programming** | Application architecture and reusable design |
| **STL** | Data structures and memory management |
| **Smart Pointers** | Resource and object ownership management |
| **Minimax Algorithm** | Intelligent move selection |
| **Alpha-Beta Pruning** | Optimization of game-tree search |
| **Windows API** | Graphical user interface |
| **Git & GitHub** | Version control and team collaboration |

---

## 🚀 Getting Started

Follow these steps to run the project locally.

### 📋 Prerequisites

Make sure you have:

- A C++ compiler supporting C++17 or later (such as MinGW-w64).
- Git (optional, for cloning the repository).
- Windows if you intend to run the graphical application.

### 1. Clone the Repository

```bash
git clone https://github.com/nadaadly32-web/Assignment3-Games.git
```

### 2. Navigate to the Project Directory

```bash
cd Assignment3-Games
```

### 3. Compile the Console Application

Using MinGW g++:

```bash
g++ -std=c++17 Main.cpp Obstacle_XO.cpp Infinity_XO.cpp Ultimate_XO.cpp SUS_game.cpp FourInRow_game.cpp Five_By_Five.cpp Word_Game.cpp Misere.cpp Diamond_Game.Cpp FourByFour_Game.cpp Pyramid_Game.cpp -o BoardGames.exe
```

### 4. Run the Application

```bash
./BoardGames.exe
```

### 5. Compile the Graphical Application (Windows)

The graphical application uses the Windows API and requires the Windows system libraries.

```bash
g++ -std=c++17 GUI_main.cpp Obstacle_XO.cpp Infinity_XO.cpp Ultimate_XO.cpp SUS_game.cpp FourInRow_game.cpp Five_By_Five.cpp Word_Game.cpp Misere.cpp Diamond_Game.Cpp FourByFour_Game.cpp Pyramid_Game.cpp -lgdi32 -luser32 -o BoardGamesGUI.exe
```

Run it using:

```bash
./BoardGamesGUI.exe
```

> **⚠️ Important:** Keep `dic.txt` in the application's working directory because the Word Tic-Tac-Toe game uses it as its dictionary.

---

## 📁 Project Structure

```text
Assignment3-Games/
│
├── BoardGame_Framework.h
│
├── Main.cpp
├── GUI_main.cpp
│
├── Obstacle_XO.h
├── Obstacle_XO.cpp
│
├── Infinity_XO.h
├── Infinity_XO.cpp
│
├── Ultimate_XO.h
├── Ultimate_XO.cpp
│
├── SUS_game.h
├── SUS_game.cpp
│
├── FourInRow_game.h
├── FourInRow_game.cpp
│
├── Five_By_Five.h
├── Five_By_Five.cpp
│
├── Word_Game.h
├── Word_Game.cpp
│
├── Misere.h
├── Misere.cpp
│
├── Diamond_Game.h
├── Diamond_Game.Cpp
│
├── FourByFour_Game.h
├── FourByFour_Game.cpp
│
├── Pyramid_Game.h
├── Pyramid_Game.cpp
│
└── dic.txt
```

---

## 🧠 Object-Oriented Programming Principles

A major objective of this project was to apply the four fundamental principles of Object-Oriented Programming.

### 1. Encapsulation

Game data and internal implementation details are organized within classes. Access to board states and game operations is controlled through appropriate member functions.

### 2. Inheritance

Individual game boards inherit from the shared `Board` class, while specialized player and interface classes extend the framework's base classes.

### 3. Polymorphism

Virtual functions allow the game engine to interact with different board and player implementations through common base-class interfaces.

### 4. Abstraction

The shared framework defines the essential operations required by a game without exposing the implementation details of every individual game.

Together, these principles make the project more organized, reusable, maintainable, and extensible.

---

## 👥 Meet the Team

Behind every successful collaborative project is a team willing to share ideas, solve challenges, and turn individual efforts into something bigger.

This project was developed by four contributors, each bringing their own perspective and effort to the development process.

| [![Joumana Abaza](https://avatars.githubusercontent.com/u/278538071?v=4)](https://github.com/joumana183) | | [![Jana Sherif](https://avatars.githubusercontent.com/u/309929490?v=4)](https://github.com/janasherif-coder) | | [![Nada Adly](https://avatars.githubusercontent.com/u/263402827?v=4)](https://github.com/nadaadly32-web) | | [![Contributor](https://avatars.githubusercontent.com/u/316737567?v=4)](https://github.com/sh9709035-png) |
|:---:|:---:|:---:|:---:|:---:|:---:|:---:|
| **[Joumana Abaza](https://github.com/joumana183)** | | **[Jana Sherif](https://github.com/janasherif-coder)** | | **[Nada Adly](https://github.com/nadaadly32-web)** | | **[sh9709035-png](https://github.com/sh9709035-png)** |

---

## 🎯 What We Learned

Throughout this project, we had the opportunity to put theoretical concepts into practice and develop skills beyond writing code.

Some of the most important experiences included:

- Designing reusable and extensible class structures.
- Applying the four OOP principles in a real-world programming project.
- Working with abstract classes, inheritance, and virtual functions.
- Managing dynamic memory and using smart pointers.
- Implementing different algorithms and game strategies.
- Integrating independently developed components into one application.
- Collaborating through Git and GitHub.
- Debugging, testing, and resolving integration challenges.

We learned that building a successful software project is not only about making individual components work, but also about making them work together.

---

## ❤️ A Final Note

What started as a programming assignment became an opportunity to explore creativity, strengthen our understanding of C++, and experience the challenges of collaborative software development.

Each game brought a different challenge, each implementation introduced something new to learn, and every integration step brought us closer to a unified application.

We are proud of the work we have accomplished together and the knowledge we gained throughout this journey.

**Eleven games, one framework, and a shared passion for building something meaningful.**

---

<p align="center">
  <strong>Made with ❤️ and C++ by our team.</strong>
</p>

<p align="center">
  <a href="https://github.com/nadaadly32-web/Assignment3-Games">
    <img src="https://img.shields.io/badge/Explore%20the-Repository-64748b?style=for-the-badge&logo=github&logoColor=white" alt="Explore Repository"/>
  </a>
</p>

<p align="center">
  ⭐ If you enjoyed exploring our project, consider giving it a star!
</p>
