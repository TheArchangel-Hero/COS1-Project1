#pragma once

#include "Ship.h"
#include <vector>
#include <string>

// Grid size
	// Classic game default is 10
constexpr int kGridSize = 10;

// Grid cell cases
enum class Cell {
	// empty cell
	Empty,
	// normal part of a ship
	Ship,
	// shot hit
	Hit,
	// shot missed
	Miss
};

class Board {
public:
	// Constructor
		// Creates an empty 10x10 board
	Board();

    // Placement function
        // Tries to place a ship starting at coordinate (row, col) in the given orientation
        // Returns true if placement succeeded
    bool placeShip(Ship& ship, int row, int col, bool horizontal);

    // Valid placement check
        // Checks if a ship can be placed at the given position without going out of bounds or overlapping
    bool isValidPlacement(const Ship& ship, int row, int col, bool horizontal) const;

    // Recieve Shot function
        // Processes a shot at coordinate (row, col)
        // Returns a string describing the result: "miss", "hit", "sunk", or "invalid"
    std::string receiveShot(int row, int col);

    // Returns true if every ship on this board has been sunk
    bool allShipsSunk() const;

    // Display function
        // Prints the board to the console
        // If showShips is true, ships are visible (player board)
        // If false, ships are hidden (enemy board — only hits/misses shown)
    void display(bool showShips) const;

    // Remaining Ships function
        // How many ships are not yet sunk
    int getRemainingShips() const;

private:
    // 2D grid of cells
    std::vector<std::vector<Cell>> grid;

    // Ships that belong to this board
    std::vector<Ship*> ships;

    // Converts a Cell to the character we print
    char cellToChar(Cell cell, bool showShips) const;

    // Checks if coordinates are on the board
    bool isOnBoard(int row, int col) const;
};