# yoyo

A C++ console program that loads game data from a **text file** and a **JSON file** and prints it to the screen.

![Console output](screenshot.png)

## What it does

- Reads `assets/illnesses.txt` line by line into a list
- Parses `assets/sprites.json` (spritesheet name, plus each sprite's name, position and size)
- Handles missing files and bad JSON with clear error messages

## Run it

1. Open `yoyo.slnx` in Visual Studio 2022+
2. Press **Ctrl+F5**

## Built with

C++17, [nlohmann/json](https://github.com/nlohmann/json)
