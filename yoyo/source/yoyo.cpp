// Reads assets/illnesses.txt and assets/sprites.json and prints both.

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include "json.hpp"   // nlohmann/json (single header file)

using json = nlohmann::json;

#define DEBUG 1

const std::string ASSET_DIR = "../assets/";  

// Reads a text file, one line per entry. Returns false if it can't open.
bool readTextFile(const std::string& path, std::vector<std::string>& lines)
{
    std::ifstream file(path);
    if (!file.is_open())
    {
        std::cout << "Error: could not open " << path << "\n";
        return false;
    }

    std::string line;
    while (std::getline(file, line))
    {
        if (!line.empty())          // skip blank lines
            lines.push_back(line);
    }
    return true;
}

// Reads the sprite JSON and prints each sprite. Returns false on failure.
bool readSprites(const std::string& path)
{
    std::ifstream file(path);
    if (!file.is_open())
    {
        std::cout << "Error: could not open " << path << "\n";
        return false;
    }

    json data;
    try
    {
        data = json::parse(file);
    }
    catch (const json::parse_error& e)
    {
        std::cout << "Error: bad JSON -> " << e.what() << "\n";
        return false;
    }

    std::string imageName = data["image"];
    std::cout << "Spritesheet image: " << imageName << "\n\n";

    int number = 0;
    for (const auto& sprite : data["sprites"])
    {
        ++number;

        std::string name = sprite["name"];
        int x = sprite["x"];
        int y = sprite["y"];
        int w = sprite["width"];
        int h = sprite["height"];

        std::cout << "Sprite " << number << ": " << name
            << " | position (" << x << ", " << y << ")"
            << " | size " << w << "x" << h << "\n";
    }

    std::cout << "\nTotal sprites: " << number << "\n";
    return true;
}

int main()
{
    // --- Text file ---
    std::vector<std::string> illnesses;
    if (!readTextFile(ASSET_DIR + "illnesses.txt", illnesses))
        return 1;

    std::cout << "=== Illnesses ===\n";
    for (size_t i = 0; i < illnesses.size(); ++i)
        std::cout << i + 1 << ". " << illnesses[i] << "\n";
    std::cout << "Total illnesses: " << illnesses.size() << "\n\n";

    // --- JSON file ---
    std::cout << "=== Sprites ===\n";
    if (!readSprites(ASSET_DIR + "sprites.json"))
        return 1;

    return 0;
}