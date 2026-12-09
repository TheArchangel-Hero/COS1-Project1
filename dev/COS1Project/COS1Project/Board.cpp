#include "Board.h"
#include <iostream>
#include <iomanip>

// Constructor
    // Creates an empty 10x10 board
Board::Board() : grid(kGridSize, std::vector<Cell>(kGridSize, Cell::Empty)) {}

// Checks if coordinates are on the board
bool Board::isOnBoard(int row, int col) const {
    return row >= 0 && row < kGridSize && col >= 0 && col < kGridSize;
}

// Valid placement check
    // Checks if a ship can be placed at the given position without going out of bounds or overlapping
bool Board::isValidPlacement(const Ship& ship, int row, int col, bool horizontal) const {
    int length = ship.getLength();

    for (int i = 0; i < length; ++i) {
        int r = horizontal ? row : row + i;
        int c = horizontal ? col + i : col;

        // Out of bounds
        if (!isOnBoard(r, c)) {
            return false;
        }

        // Already occupied by another ship
        if (grid[r][c] != Cell::Empty) {
            return false;
        }
    }
    return true;
}

// Placement function
    // Places a ship on the board if the position is valid
bool Board::placeShip(Ship& ship, int row, int col, bool horizontal) {
    if (!isValidPlacement(ship, row, col, horizontal)) {
        return false;
    }

    // Record the positions and mark the grid
    std::vector<Coordinate> positions;
    int length = ship.getLength();

    for (int i = 0; i < length; ++i) {
        int r = horizontal ? row : row + i;
        int c = horizontal ? col + i : col;

        grid[r][c] = Cell::Ship;
        positions.emplace_back(r, c);
    }

    ship.setPositions(positions);
    // Store pointer to check hits later
    ships.push_back(&ship);
    return true;
}

// Recieve Shot function
    // Processes a shot at coordinate (row, col)
    // Returns a string describing the result: "miss", "hit", "sunk", or "invalid"
std::string Board::receiveShot(int row, int col) {
    if (!isOnBoard(row, col)) {
        return "invalid";
    }

    Cell& cell = grid[row][col];

    // Already shot here
    if (cell == Cell::Hit || cell == Cell::Miss) {
        return "invalid";
    }

    // Miss
    if (cell == Cell::Empty) {
        cell = Cell::Miss;
        return "miss";
    }

    // Hit a ship
    if (cell == Cell::Ship) {
        cell = Cell::Hit;

        // Find which ship was hit and record it
        Coordinate coord{ row, col };
        for (Ship* ship : ships) {
            if (ship->receiveHit(coord)) {
                // Ship completely destroyed
                if (ship->isSunk()) {
                    return "sunk";
                }
                return "hit";
            }
        }
    }

    // Safety net
    return "invalid";
}

// True when every ship has been sunk
bool Board::allShipsSunk() const {
    if (ships.empty()) return false;
    for (const Ship* ship : ships) {
        if (!ship->isSunk()) {
            return false;
        }
    }
    return true;
}

// How many ships are still alive
int Board::getRemainingShips() const {
    int count = 0;
    for (const Ship* ship : ships) {
        if (!ship->isSunk()) {
            ++count;
        }
    }
    return count;
}

// Converts a cell into the character to print
char Board::cellToChar(Cell cell, bool showShips) const {
    switch (cell) {
    case Cell::Empty: return '.';
        // Hide ships on enemy view
    case Cell::Ship:  return showShips ? 'S' : '.';
    case Cell::Hit:   return 'X';
    case Cell::Miss:  return 'O';
    default:          return '?';
    }
}

// Prints the board with row/column labels
void Board::display(bool showShips) const {
    // Column headers 0-9
    std::cout << "   ";
    for (int c = 0; c < kGridSize; ++c) {
        std::cout << std::setw(2) << c << " ";
    }
    std::cout << "\n";

    // Row headers 0-9
    for (int r = 0; r < kGridSize; ++r) {
        std::cout << std::setw(2) << r << " ";
        for (int c = 0; c < kGridSize; ++c) {
            std::cout << " " << cellToChar(grid[r][c], showShips) << " ";
        }
        std::cout << "\n";
    }
}