#include <iostream>
#include <limits>
#include "Board.h"
#include "Ship.h"
#include <vector>
#include <string>
#include <random>
#include <sstream>
#include "AI.h"

// Clear Input function
    // To ensure leftover input doesn't carry over
void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

// Read Integer function
    // Forces inputs to be exactly integers, as opposed to dropping trailing characters
bool readInt(int& value) {
    std::string line;
    if (!std::getline(std::cin, line)) {
        // Safety net
        return false;
    }

    try {
        size_t pos = 0;
        value = std::stoi(line, &pos);
        // Entire line must be a valid integer
            // Ensures trailing characters are invalid
        if (pos != line.size()) {
            return false;
        }
        return true;
    }
    catch (const std::invalid_argument&) {
        return false;
    }
    catch (const std::out_of_range&) {
        return false;
    }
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

    if (!readInt(choice) || choice < 1 || choice > 3) {
        return 0;   // invalid
    }
    return choice;
}

// Ship Setup
struct ShipInfo {
    std::string name;
    int length;
};

const std::vector<ShipInfo> SHIP_TYPES = {
    { "Carrier",    5 },
    { "Battleship", 4 },
    { "Cruiser",    3 },
    { "Submarine",  3 },
    { "Destroyer",  2 }
};

// Pause function
    // Waits on an enter input so each player can keep their boards hidden
void waitForEnter(const std::string& message = "Press Enter to continue...") {
    std::cout << message;
    std::string dummy;
    std::getline(std::cin, dummy);
}

// Clear Screen function
    // Moves lines down far enough that the previous console should be clear
    // Technically, players could cheat by scrolling back up in console window
void clearScreen() {
    std::cout << "\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n";
}

// Random Seed Function
    // Allows for random placement of ships in a later function
void seedRandom() {
    srand(static_cast<unsigned>(time(nullptr)));
}

// Random Ship Placement function
    // Randomly places ships
void placeShipsRandomly(Board& board, std::vector<Ship>& ships,
    const std::string& playerName, bool showBoard = true) {
    ships.reserve(SHIP_TYPES.size());

    // Will only show for player, not AI
    if (showBoard) {
        std::cout << "\n=== " << playerName << " - Auto-placing ships ===\n";
    }

    for (const auto& info : SHIP_TYPES) {
        ships.emplace_back(info.name, info.length);
        Ship& ship = ships.back();

        bool placed = false;
        // Safety net
            // Limits attempts to prevent infinite loop
        int attempts = 0;
        const int maxAttempts = 1000;

        while (!placed && attempts < maxAttempts) {
            int row = rand() % kGridSize;
            int col = rand() % kGridSize;
            bool horizontal = (rand() % 2) == 1;

            placed = board.placeShip(ship, row, col, horizontal);
            attempts++;
        }

        // Error feedback
        if (!placed && showBoard) {
            std::cout << "Failed to place " << info.name << " after many tries.\n";
        }
    }

    // Will only show for player, not AI
    if (showBoard) {
        std::cout << "Ships placed randomly!\n";
        board.display(true);
        waitForEnter();
    }
}

// Place Ships function
    // Gives option to manually or randomly places ships
void placeShipsForPlayer(Board& board, std::vector<Ship>& ships, const std::string& playerName) {
    std::cout << "\n=== " << playerName << " - Ship Placement ===\n";
    std::cout << "1. Place ships manually\n";
    std::cout << "2. Auto-place ships\n";

    int choice = 0;
    while (true) {
        std::cout << "Choice: ";
        if (readInt(choice) && (choice == 1 || choice == 2)) {
            break;
        }
        std::cout << "Invalid choice. Please enter 1 or 2.\n";
    }

    // Random placement
    if (choice == 2) {
        placeShipsRandomly(board, ships, playerName);
        return;
    }

    // Manual placement
    ships.reserve(SHIP_TYPES.size());

    for (const auto& info : SHIP_TYPES) {
        ships.emplace_back(info.name, info.length);

        bool placed = false;
        while (!placed) {
            board.display(true);

            std::cout << "\nPlacing " << info.name << " (length " << info.length << ")\n";
            int row, col, horiz;
            
            std::cout << "Enter start row (0-9): ";
            if (!readInt(row) || row < 0 || row > 9) {
                std::cout << "Invalid row. Try again.\n";
                continue;
            }

            std::cout << "Enter start col (0-9): ";
            if (!readInt(col) || col < 0 || col > 9) {
                std::cout << "Invalid column. Try again.\n";
                continue;
            }

            std::cout << "Horizontal? (1 = yes, 0 = no): ";
            if (!readInt(horiz) || (horiz != 0 && horiz != 1)) {
                std::cout << "Invalid orientation. Try again.\n";
                continue;
            }

            placed = board.placeShip(ships.back(), row, col, horiz == 1);
            if (!placed) {
                std::cout << "Cannot place there. Try again.\n";
            }
        }
    }

    std::cout << "\n" << playerName << " ships placed!\n";
    board.display(true);
    waitForEnter();
}

// Turn function
    // Usable for both players
bool takeTurn(Board& enemyBoard, const std::string& playerName) {
    clearScreen();
    std::cout << "=== " << playerName << "'s turn ===\n";
    std::cout << "Enemy board:\n";
    enemyBoard.display(false);

    int row, col;
    bool validShot = false;

    // Input target coordinates
    while (!validShot) {
        std::cout << "\nEnter row to shoot (0-9): ";
        if (!readInt(row) || row < 0 || row > 9) {
            std::cout << "Invalid row. Try again.\n";
            continue;
        }

        std::cout << "Enter col to shoot (0-9): ";
        if (!readInt(col) || col < 0 || col > 9) {
            std::cout << "Invalid column. Try again.\n";
            continue;
        }

        std::string result = enemyBoard.receiveShot(row, col);

        if (result == "invalid") {
            std::cout << "Already shot there or invalid. Try again.\n";
        }
        else {
            validShot = true;
            std::cout << "Result: " << result << "!\n";
            enemyBoard.display(false);

            if (result == "sunk") {
                std::cout << "You sunk a ship!\n";
            }
        }
    }

    waitForEnter("Press Enter to end your turn...");
    return enemyBoard.allShipsSunk();
}

// AI random shot helper function
    // Allows the AI to select random valid cell to shoot
std::pair<int, int> aiChooseShot(const Board& enemyBoard) {
    int row, col;
    bool valid = false;

    while (!valid) {
        row = rand() % kGridSize;
        col = rand() % kGridSize;

        // Check to see if cell was shot
            // This will actually be checked in the Player versus Computer function
        valid = true;
    }

    return { row, col };
}

// Play versus Computer function
    // Single-player mode against the AI
void playVsComputer() {
    Board playerBoard, aiBoard;
    std::vector<Ship> playerShips, aiShips;

    // Choose difficulty
    Difficulty diff = Difficulty::Easy;
    std::cout << "\n=== Difficulty ===\n";
    std::cout << "1. Easy   (random)\n";
    std::cout << "2. Medium (hunt after hit)\n";
    std::cout << "3. Hard   (parity + smart hunt)\n";

    int diffChoice = 0;
    while (true) {
        std::cout << "Choice: ";
        if (readInt(diffChoice) && diffChoice >= 1 && diffChoice <= 3) {
            break;
        }
        std::cout << "Invalid choice. Enter 1, 2, or 3.\n";
    }
    if (diffChoice == 2) diff = Difficulty::Medium;
    else if (diffChoice == 3) diff = Difficulty::Hard;

    // Create the AI with the selected difficulty
    AI ai(diff);

    // Player places ships
    clearScreen();
    placeShipsForPlayer(playerBoard, playerShips, "Player");

    // AI places ships randomly without showing the player
    placeShipsRandomly(aiBoard, aiShips, "Computer", false);

    bool playerTurn = true;
    bool gameOver = false;

    while (!gameOver) {
        if (playerTurn) {
            // Player's turn
            clearScreen();
            std::cout << "=== Your turn ===\n";
            std::cout << "Enemy board:\n";
            aiBoard.display(false);

            int row, col;
            bool validShot = false;

            // Keep asking until a valid shot is entered
            while (!validShot) {
                std::cout << "\nEnter row to shoot (0-9): ";
                if (!readInt(row) || row < 0 || row > 9) {
                    std::cout << "Invalid row. Try again.\n";
                    continue;
                }

                std::cout << "Enter col to shoot (0-9): ";
                if (!readInt(col) || col < 0 || col > 9) {
                    std::cout << "Invalid column. Try again.\n";
                    continue;
                }

                std::string result = aiBoard.receiveShot(row, col);

                if (result == "invalid") {
                    std::cout << "Already shot there or invalid. Try again.\n";
                }
                else {
                    validShot = true;
                    std::cout << "Result: " << result << "!\n";
                    aiBoard.display(false);

                    if (result == "sunk") {
                        std::cout << "You sunk a ship!\n";
                    }
                }
            }

            // Check if the player just won
            if (aiBoard.allShipsSunk()) {
                std::cout << "\n*** You win! ***\n";
                gameOver = true;
            }

            if (!gameOver) {
                waitForEnter("Press Enter for Computer's turn...");
            }
        }
        else {
            // AI's turn
            clearScreen();
            std::cout << "=== Computer's turn ===\n";

            // Ask the AI for its next shot and fire it
            auto [row, col] = ai.getNextShot();
            std::string result = playerBoard.receiveShot(row, col);
            ai.recordResult(row, col, result);

            std::cout << "Computer shoots at (" << row << ", " << col << ")\n";
            std::cout << "Result: " << result << "!\n";
            // Show the player's board with the new hit or miss
            playerBoard.display(true);

            if (result == "sunk") {
                std::cout << "Computer sunk one of your ships!\n";
            }

            // Check if the computer just won
            if (playerBoard.allShipsSunk()) {
                std::cout << "\n*** Computer wins! ***\n";
                gameOver = true;
            }

            if (!gameOver) {
                waitForEnter("Press Enter for your turn...");
            }
        }

        playerTurn = !playerTurn;
    }

    // Show final boards
    std::cout << "\nFinal boards:\n";
    std::cout << "Your board:\n";
    playerBoard.display(true);
    std::cout << "\nComputer's board:\n";
    aiBoard.display(true);

    waitForEnter("\nPress Enter to return to menu...");
}

// Play Two-Player function (hot-seat)
void playTwoPlayer() {
    std::cout << "\nStarting two-player game...\n";
    Board board1, board2;
    std::vector<Ship> ships1, ships2;

    // Place ships for player 1
    clearScreen();
    placeShipsForPlayer(board1, ships1, "Player 1");

    // Place ships for player 2
    clearScreen();
    placeShipsForPlayer(board2, ships2, "Player 2");

    bool player1Turn = true;
    bool gameOver = false;

    while (!gameOver) {
        // Player 1 turn
        if (player1Turn) {
            gameOver = takeTurn(board2, "Player 1");
            if (gameOver) {
                std::cout << "\n*** Player 1 wins! ***\n";
            }
        }
        // Player 2 turn
        else {
            gameOver = takeTurn(board1, "Player 2");
            if (gameOver) {
                std::cout << "\n*** Player 2 wins! ***\n";
            }
        }
        player1Turn = !player1Turn;
    }

    std::cout << "\nFinal boards:\n";
    std::cout << "Player 1:\n";
    board1.display(true);
    std::cout << "\nPlayer 2:\n";
    board2.display(true);

    waitForEnter("\nPress Enter to return to menu...");
}

int main()
{
    // Generate random seed for auto ship placement
    seedRandom();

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