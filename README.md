# Dominoe-multithreaded-game
CSCI-300 Multi-threaded Dominoes Game Project
# Multi-threaded Dominoes Game 🎲 
**Team: Dawa Sherpa 
**Instructor: Dr. Adriano Cavalcanti

---

## 📋 About

A C++ implementation of dominoes with multi-threading and mutex synchronization. Two AI players compete automatically following standard domino rules.

---

## ✨ Features

- ✅ Multi-threading with `std::thread`
- ✅ Mutex protection for thread safety
- ✅ 4 core classes: CRandom, CDominoes, CPlayer, CTable
- ✅ Complete game logic (matching, drawing, passing, winning)
- ✅ Automatic piece flipping

---

## 🏗️ Classes

| Class | Purpose |
|-------|---------|
| **CRandom** | Randomization and shuffling |
| **CDominoes** | Domino pieces (28 pieces: 0-0 to 6-6) |
| **CPlayer** | Player management and actions |
| **CTable** | Game board (inherits from CRandom) |

---

## 🚀 Quick Start

### Compile:
```bash
cd src
g++ -std=c++17 -pthread dominoes.cpp -o dominoes
```

### Run:
```bash
# Windows:
dominoes.exe

# macOS/Linux:
./dominoes
```

---

## 📁 Structure

```
Dominoe-multithreaded-game/
├── src/
│   └── dominoes.cpp          # Source code
├── docs/
│   └── documentation.md      # Full documentation
├── presentation/
│   └── slides.pptx           # Presentation
└── README.md                 # This file
```

---

## 🎮 How It Works

1. **Setup:** 28 pieces shuffled, 7 dealt to each player
2. **Turns:** Players alternate in separate threads
3. **Play:** Match piece to train end, draw if can't, pass if no draw
4. **Win:** First to empty hand or fewer pieces when both pass

---

## 🔒 Thread Safety

All game state modifications protected by mutex:
```cpp
mutex gameMutex;
lock_guard<mutex> lock(gameMutex);  // Critical section
```

---

## 📊 Sample Output

```
=== GAME INITIALIZED ===
Player 2 goes first!

--- Player 2's Turn ---
Player 2 placed first piece: 5-6

--- Player 1's Turn ---
Player 1 plays: 6-4
Train: [5|6] [6|4]

🏆 Player 1 WINS! 🏆

---

## ✅ Requirements Met

- ✅ Multi-threading (3 pts)
- ✅ Mutex/critical sections (3 pts)
- ✅ GitHub usage (3 pts)
- ✅ All required classes
- ✅ Complete documentation

---

**Repository:** https://github.com/Dawa3/Dominoe-multithreaded-game
