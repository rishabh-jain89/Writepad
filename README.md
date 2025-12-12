# Writepad 

A lightweight, robust, and tabbed text editor built with **C++** and the **Qt Framework**. Designed for speed and stability, Writepad offers a clean interface for plain text editing with persistent user preferences.

## Key Features

* **Tabbed Interface:** Work on multiple documents simultaneously.
* **Smart Safety:** * Auto-detects unsaved changes before closing tabs or the window.
    * Prevents accidental closure of the last tab (always keeps one open).
* **Persistent Customization:** Remembers your **Font** and **Theme** (background/text colors) across sessions.
* **Find & Replace:** Built-in tool to search and modify text quickly.
* **Distraction-Free:** Optimized for plain text editing (Rich text disabled for stability).

## Requirements

* **C++ Compiler** (GCC or Clang)
* **CMake** (Version 3.5 or higher)
* **Qt 5** (Widgets module)

## How to Build & Run

### Manual Build(CMake)
1. Clone the Repository
```bash
git clone https://github.com/rishabh-jain89/Writepad.git
cd Writepad
```
2. Make the script executable and Run it
```bash
chmod +x run.sh
./run.sh
```

## Project Structure
* **notepad.cpp/h:** Core logic for the main editor window and tab management.
* **findReplaceDialog.cpp/h:** GUI Dialog box for find and Replace feature.
* **main.cpp::** Application entry point.
* **run.sh:** Helper script to build and launch the app
* **CMakeLists.txt:** Build Configuration

## Future Improvements and Upcoming Features
* **Syntax Highlighting:** Support for code highlighting (C++, Python, HTML, etc.).
* **Line Numbers and Cursor Position:** A toggleable sidebar to show line numbers and bottombar for cursor position.
* **Recent Files:** A menu option to quickly reopen recently accessed documents. 
