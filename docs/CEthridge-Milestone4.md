I fixed an issue where the player could not win against the AI, as the function did not check if the player had sunk all of the AI ships.

I updated input validation to use getline and stoi instead of cin.clear(), cin.ignore, etc. within the try/catch method.

I added an AI class and implemented different levels of difficulty for the AI to use within the Player versus Computer game mode. Instead of only targeting randomly, the AI can now hunt adjacent cells for ships as well as utilize a basic parity search for more optimal scanning of the grid.