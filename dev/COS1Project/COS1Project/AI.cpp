#include "AI.h"
#include <cstdlib>
#include <algorithm>
#include <iostream>

// Direction vectors used when hunting adjacent cells
const std::vector<std::pair<int, int>> AI::directions = {
    { -1, 0 },{ 1, 0 },{ 0, -1 },{ 0, 1 }
};

// Constructor
    // Stores the chosen difficulty
AI::AI(Difficulty difficulty) : difficulty(difficulty) {}

// Chooses the next shot based on current mode and state
    // Prefers hunting targets when available, otherwise falls back to search
std::pair<int, int> AI::getNextShot() {
    // Prefer hunting targets if it has any
    if (hunting && !targetQueue.empty()) {
        return getHuntShot();
    }

    // Otherwise search according to difficulty
    if (difficulty == Difficulty::Hard) {
        return getParityShot();
    }
    return getRandomShot();
}

// Updates internal state after a shot result is known
    // Switches into or out of hunting mode as needed
void AI::recordResult(int row, int col, const std::string& result) {
    shotCells.insert({ row, col });

    if (result == "miss") {
        return;
    }

    if (result == "hit") {
        currentShipHits.emplace_back(row, col);
        hunting = true;

        if (currentShipHits.size() == 1) {
            // First hit on a new ship will queue the four adjacent cells
            addAdjacentTargets(row, col);
        }
        else {
            // Additional hit will try to extend in the known direction
            addDirectionalTargets();
        }
    }
    else if (result == "sunk") {
        // Once ship is destroyed AI will return to normal search
        clearHunt();
    }
}

// Easy mode
    // Picks a completely random cell that has not been shot yet
std::pair<int, int> AI::getRandomShot() {
    int row, col;
    do {
        row = rand() % kGridSize;
        col = rand() % kGridSize;
    } while (shotCells.count({ row, col }));
    return { row, col };
}

// Hard mode search
    // Prefers cells where row + col is even
    // Falls back to pure random if the pattern is exhausted
std::pair<int, int> AI::getParityShot() {
    std::vector<std::pair<int, int>> candidates;
    for (int r = 0; r < kGridSize; ++r) {
        for (int c = 0; c < kGridSize; ++c) {
            if (shotCells.count({ r, c })) continue;
            if ((r + c) % 2 == 0) {
                candidates.emplace_back(r, c);
            }
        }
    }

    if (candidates.empty()) {
        return getRandomShot();
    }

    int idx = rand() % static_cast<int>(candidates.size());
    return candidates[idx];
}

// Medium and Hard hunting
    // Takes the next cell from the target queue
    // If the queue is empty but AI still has known hits, it will rebuild targets around them
    // Only falls back to search after a ship is sunk
std::pair<int, int> AI::getHuntShot() {
    // Remove any targets that have already been shot
    targetQueue.erase(
        std::remove_if(targetQueue.begin(), targetQueue.end(),
            [this](const auto& t) { return shotCells.count(t) > 0; }),
        targetQueue.end()
    );

    // If queue is empty but AI still has hits that haven't sunk a ship, rebuild around them
    if (targetQueue.empty() && !currentShipHits.empty()) {
        for (const auto& hit : currentShipHits) {
            addAdjacentTargets(hit.first, hit.second);
        }
        // Re-clear queue
        targetQueue.erase(
            std::remove_if(targetQueue.begin(), targetQueue.end(),
                [this](const auto& t) { return shotCells.count(t) > 0; }),
            targetQueue.end()
        );
    }

    if (targetQueue.empty()) {
        // No remaining targets and no known hits, revert to search
        hunting = false;
        return getNextShot();
    }

    auto shot = targetQueue.back();
    targetQueue.pop_back();
    return shot;
}

// Queues the four cells surrounding a hit
void AI::addAdjacentTargets(int row, int col) {
    for (const auto& [dr, dc] : directions) {
        int nr = row + dr;
        int nc = col + dc;
        if (isValidAndUnshot(nr, nc)) {
            targetQueue.emplace_back(nr, nc);
        }
    }
}

// Extends the hunt in both directions once two hits are in line
void AI::addDirectionalTargets() {
    if (currentShipHits.size() < 2) return;

    // Determine the direction from the first two hits
    int dr = 0, dc = 0;
    const auto& a = currentShipHits[0];
    const auto& b = currentShipHits[1];
    if (a.first == b.first) dc = (b.second > a.second) ? 1 : -1;
    else if (a.second == b.second) dr = (b.first > a.first) ? 1 : -1;
    else return;

    // Find the current ends of the hit group and extend both ways
    auto minmax = std::minmax_element(currentShipHits.begin(), currentShipHits.end(),
        [&](const auto& x, const auto& y) {
            return (dr != 0) ? x.first < y.first : x.second < y.second;
        });

    int r1 = minmax.first->first - dr;
    int c1 = minmax.first->second - dc;
    int r2 = minmax.second->first + dr;
    int c2 = minmax.second->second + dc;

    if (isValidAndUnshot(r1, c1)) targetQueue.emplace_back(r1, c1);
    if (isValidAndUnshot(r2, c2)) targetQueue.emplace_back(r2, c2);
}

// Checks that a cell is on the board and has not been shot yet
bool AI::isValidAndUnshot(int row, int col) const {
    return row >= 0 && row < kGridSize &&
        col >= 0 && col < kGridSize &&
        shotCells.count({ row, col }) == 0;
}

// Resets hunting state after a ship is sunk
    // Returns the AI to its normal search pattern
void AI::clearHunt() {
    hunting = false;
    targetQueue.clear();
    currentShipHits.clear();
}