#pragma once

#include <string>
#include <vector>
#include <utility>

// Coordinate to store ship position
using Coordinate = std::pair<int, int>;

class Ship {
public:
	// Constructor
		// Creates a ship with name and length parameters
	Ship(const std::string& name, int length);

	// Getters
		// Name
	const std::string& getName() const;
		// Length
	int getLength() const;
		// Number of times ship was hit
	int getHits() const;
		// Whether the ship was fully hit or not
	bool isSunk() const;
		// Returns the grid positions the ship occupies
	const std::vector<Coordinate>& getPositions() const;
		// Whether the ship is on the board or not
	bool isPlaced() const;

	// Setter
		// Sets the grid postions the ship occupies
	void setPositions(const std::vector<Coordinate>& positions);

	// Recieve Hit function
		// Checks to see if given coordinate hits the ship
	bool receiveHit(const Coordinate& coord);
	
	// Reset function
		// Will clear hit and positions on ship
	void reset();

private:
	// Name
	std::string name;
	// Length
	int length;
	// Number of times ship was hit
	int hits;
	// Grid positions the ship occupies
	std::vector<Coordinate> positions;
	// Whether the ship is on the board or not
	bool placed;
};