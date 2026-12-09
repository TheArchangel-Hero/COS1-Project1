#include <iostream>
#include <limits>
#include "Board.h"
#include "Ship.h"

// Clear Input function
    // To ensure leftover input doesn't carry over
void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

// Show Menu function
    // Will show main menu and return user's choice
int showMenu() {
    int choice = 0;

    std::cout << "\n========== A GAME OF NAVAL COMBAT ==========\n";
    std::cout << "1. Play vs Computer\n";
    std::cout << "2. Two Player (hot-seat)\n";
    std::cout << "3. Quit\n";
    std::cout << "Enter choice: ";

    std::cin >> choice;

    // If clause to handle invalid input
    if (std::cin.fail()) {
        clearInput();
        return 0;
    }
    clearInput();
    return choice;
}

// Play versus Computer function
    // Placeholder
void playVsComputer() {
    std::cout << "\nStarting game vs Computer...\n";
    std::cout << "(Game loop not implemented yet)\n";
}

// Play Two-Player function (hot-seat)
    // Placeholder
void playTwoPlayer() {
    std::cout << "\nStarting two-player game...\n";
    std::cout << "(Game loop not implemented yet)\n";
}

int main()
{
    bool running = true;

    while (running) {
        int choice = showMenu();

        switch (choice) {
        case 1:
            playVsComputer();
            break;
        case 2:
            playTwoPlayer();
            break;
        case 3:
            std::cout << "\nThanks for playing!\n";
            running = false;
            break;
        default:
            std::cout << "\nInvalid choice. Please enter 1, 2, or 3.\n";
            break;
        }
    }

    return 0;
}