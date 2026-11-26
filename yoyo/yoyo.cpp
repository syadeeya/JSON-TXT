// Simple demo: read a text file and print it, with debug messages.
// Each line in illnesses.txt looks like:  Name: symptom, symptom, symptom

#include <iostream>   // for cout (printing)
#include <fstream>    // for ifstream (reading files)
#include <string>     // for string

// Debug switch: 1 = show debug messages, 0 = hide them.
#define DEBUG 1

int main()
{
    // 1. Open the file.
    std::ifstream file("assets/illnesses.txt");

    // 2. Check that it opened. If not, tell the user and stop.
    if (!file.is_open())
    {
        std::cout << "Error: could not open assets/illnesses.txt\n";
        return 1;
    }

#if DEBUG
    std::cout << "[DEBUG] File opened successfully.\n";
#endif

    // 3. Read the file one line at a time.
    std::string line;
    int lineNumber = 0;

    while (std::getline(file, line))
    {
        ++lineNumber;

#if DEBUG
        std::cout << "[DEBUG] Read line " << lineNumber
            << ", length = " << line.size() << "\n";
#endif

        std::cout << lineNumber << ": " << line << "\n";
    }

    // 4. Done.
    std::cout << "Total lines read: " << lineNumber << "\n";
    file.close();
    return 0;
}