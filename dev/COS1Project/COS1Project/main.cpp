#include <iostream>
#include <limits>
#include "Board.h"
#include "Ship.h"
#include <vector>
#include <string>
#include <random>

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

    // Try/catch
    try {
        std::cin >> choice;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    catch (const std::ios_base::failure&) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        choice = 0;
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
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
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
    std::cout << "Choice: ";

    int choice = 1;
    // Try/catch
    try {
        std::cin >> choice;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    catch (const std::ios_base::failure&) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        choice = 1;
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
            
            // Try/catch
            try {
                std::cout << "Enter start row (0-9): ";
                std::cin >> row;
                std::cout << "Enter start col (0-9): ";
                std::cin >> col;
                std::cout << "Horizontal? (1 = yes, 0 = no): ";
                std::cin >> horiz;
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

                if (row < 0 || row > 9 || col < 0 || col > 9) {
                    std::cout << "Coordinates out of range. Try again.\n";
                    continue;
                }

                placed = board.placeShip(ships.back(), row, col, horiz == 1);
                if (!placed) {
                    std::cout << "Cannot place there. Try again.\n";
                }
            }
            catch (const std::ios_base::failure&) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Invalid input. Try again.\n";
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
        // Try/catch
        try {
            std::cout << "\nEnter row to shoot (0-9): ";
            std::cin >> row;
            std::cout << "Enter col to shoot (0-9): ";
            std::cin >> col;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            // Safety net
            if (row < 0 || row > 9 || col < 0 || col > 9) {
                std::cout << "Invalid coordinates. Try again.\n";
                continue;
            }

            std::string result = enemyBoard.receiveShot(row, col);

            // Check to see if coordinates have been targeted already or outside of bounds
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
        catch (const std::ios_base::failure&) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid coordinates. Try again.\n";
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
    // Singleplayer against AI mode
void playVsComputer() {
    Board playerBoard, aiBoard;
    std::vector<Ship> playerShips, aiShips;

    // Player places ships
    clearScreen();
    placeShipsForPlayer(playerBoard, playerShips, "Player");

    // AI places ships randomly without showing player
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

            while (!validShot) {
                // Try/catch
                try {
                    std::cout << "\nEnter row (0-9): ";
                    std::cin >> row;
                    std::cout << "Enter col (0-9): ";
                    std::cin >> col;
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

                    if (row < 0 || row > 9 || col < 0 || col > 9) {
                        std::cout << "Out of range. Try again.\n";
                        continue;
                    }

                    std::string result = aiBoard.receiveShot(row, col);

                    if (result == "invalid") {
                        std::cout << "Already shot there. Try again.\n";
                    }
                    else {
                        validShot = true;
                        std::cout << "Result: " << result << "!\n";
                        aiBoard.display(false);
                        if (result == "sunk") std::cout << "You sunk a ship!\n";
                        if (aiBoard.allShipsSunk()) {
                            gameOver = true;
                        }
                    }
                }
                catch (const std::ios_base::failure&) {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "Invalid input. Try again.\n";
                }
            }

            if (!gameOver) {
                waitForEnter("Press Enter for Computer's turn...");
            }
        }
        else {
            // AI's turn
            clearScreen();
            std::cout << "=== Computer's turn ===\n";

            bool validShot = false;
            int row, col;
            std::string result;

            while (!validShot) {
                row = rand() % kGridSize;
                col = rand() % kGridSize;
                result = playerBoard.receiveShot(row, col);

                if (result != "invalid") {
                    validShot = true;
                }
            }

            std::cout << "Computer shoots at (" << row << ", " << col << ")\n";
            std::cout << "Result: " << result << "!\n";
            // Show player's board with the new hit/miss
            playerBoard.display(true);

            if (result == "sunk") {
                std::cout << "Computer sunk one of your ships!\n";
            }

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
    // Try/catch
    std::cin.exceptions(std::ios_base::failbit);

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