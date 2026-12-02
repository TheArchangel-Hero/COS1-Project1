#include "Ship.h"
#include <algorithm>

// Constructor for new ship
Ship::Ship(const std::string& name, int length)
	: name(name), length(length), hits(0), placed(false) {
}

// Getters
	// Name
const std::string& Ship::getName() const {
	return name;
}
	// Length
int Ship::getLength() const {
	return length;
}
	// Number of times ship was hit
int Ship::getHits() const {
	return hits;
}
	// Whether the ship was fully hit or not
	// True if ship is hit in every position it occupies
bool Ship::isSunk() const {
	return hits >= length && placed;
}
	// Returns the grid positions the ship occupies
const std::vector<Coordinate>& Ship::getPositions() const {
	return positions;
}
	// Whether the ship is on the board or not
bool Ship::isPlaced() const{
	return placed;
}

// Setter
	// Sets the grid postions the ship occupies
void Ship::setPositions(const std::vector<Coordinate>& pos) {
		// ignore invalid placement
	if (static_cast<int>(pos.size()) != length) {
		return;
	}
	positions = pos;
	placed = true;
	hits = 0;
}

// Recieve Hit function
	// Checks to see if given coordinate hits the ship
bool Ship::receiveHit(const Coordinate& coord) {
		// ignore unplaced or already sunken ship
	if (!placed || isSunk()) {
		return false;
	}

		// check for coordinate in ship's positions
	auto it = std::find(positions.begin(), positions.end(), coord);
		// hit
	if (it != positions.end()) {
		hits++;
		return true;
	}
		// miss
	return false;
}

// Reset function
	// Will clear hit and positions on ship
void Ship::reset() {
	hits = 0;
	positions.clear();
	placed = false;
}