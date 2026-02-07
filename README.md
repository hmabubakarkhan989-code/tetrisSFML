# Tetris Game in C++ (SFML)

This is a graphical Tetris game developed in C++ using the SFML library. The game uses a 20x10 grid and applies Object-Oriented Programming (OOP) concepts.

---

## Features
- Graphical Tetris gameplay using SFML
- 20x10 grid
- Block movement, rotation, and collision detection
- Line clearing and scoring system
- Modular OOP design for maintainable code

---

## Prerequisites
- **Visual Studio 2019/2022** (or newer)
- **SFML library** (version 2.5.1 recommended)
- Windows OS (or compatible system)

---

## Setup Instructions

1. **Download SFML:**
   - Go to [SFML Downloads](https://www.sfml-dev.org/download.php)
   - Choose the **Visual C++ version** matching your Visual Studio

2. **Extract SFML:**
   - Extract SFML to a folder, e.g., `C:\SFML`

3. **Configure Visual Studio:**
   - Open your Tetris project in Visual Studio
   - Go to **Project → Properties**
   - Set **Include Directories** to the SFML `include` folder
   - Set **Library Directories** to the SFML `lib` folder
   - Add necessary **SFML .lib files** to Linker → Input  
     Example: `sfml-graphics.lib; sfml-window.lib; sfml-system.lib`

4. **Copy DLLs:**
   - Copy required `.dll` files from SFML `bin` folder into your project folder (where `.exe` is generated)

5. **Build and Run:**
   - Build your project in **Debug** or **Release**
   - Run the `.exe` to play the game

---

## Controls
- **Arrow Keys:** Move and rotate blocks  
- **Esc:** Exit the game  

---

## Optional Notes
- You can change grid size or speed in `Game.cpp`  
- For issues with SFML linking, ensure **Correct Visual Studio version** matches SFML version
