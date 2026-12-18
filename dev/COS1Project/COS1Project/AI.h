#pragma once

#include "Board.h"
#include <vector>
#include <utility>
#include <set>
#include <random>

enum class Difficulty {
    // AI will target randomly
    Easy,
    // AI will target randomly until it hits, then hunt adjacent cells for more hits until sinking a ship
    Medium,
    // AI will target using a parity search, then hunt adjacent cells for more hits until sinking a ship
    Hard
};

class AI {
public:
    explicit AI(Difficulty difficulty = Difficulty::Easy);

    // Will return the next cell the AI wants to target depending on difficulty
        // Guaranteed to be a cell it has not already targeted
    std::pair<int, int> getNextShot();

    // Will allow AI to store shot results and update next target based on results
    void recordResult(int row, int col, const std::string& result);

    // Getter for difficulty
    Difficulty getDifficulty() const { return difficulty; }

private:
    Difficulty difficulty;

    // Cells the AI has already shot
    std::set<std::pair<int, int>> shotCells;

    // Hunting state (used by Medium and Hard)
    bool hunting = false;
    // Cells to try next
    std::vector<std::pair<int, int>> targetQueue;
    // Hits on the ship the AI is currently hunting
    std::vector<std::pair<int, int>> currentShipHits;

    // Direction helpers
    static const std::vector<std::pair<int, int>> directions;

    // Easy
    std::pair<int, int> getRandomShot();
    // Hard
    std::pair<int, int> getParityShot();
    // Medium and Hard
    std::pair<int, int> getHuntShot();

    // Adds adjacent cells to target queue
    void addAdjacentTargets(int row, int col);
    // Adds cells in line after two adjacent cells are hits
    void addDirectionalTargets();
    // Ensures cells are valid targets
    bool isValidAndUnshot(int row, int col) const;
    // Return to standard targeting for difficulty mode
    void clearHunt();
};