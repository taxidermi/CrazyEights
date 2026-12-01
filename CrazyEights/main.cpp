#include <ctime>

#include "src/Game.h"

int main()
{
	// Seed random num generator at the start
	srand(static_cast<unsigned int>(time(nullptr)));
	// Disable output buffer, "sleep_for()" calls now work in certain terminal (more specifically, certain IDEs and Linux)
	setvbuf(stdout, nullptr, _IONBF, 0);
	// Create a new game object and start running
	Game* game = new Game();
	game->Run();
	// Run() executes the game loop. Once the game is finished (meaning the user has quit), the program should be closed.
	delete game; // Delete the game object before exiting
	return 0;
}
