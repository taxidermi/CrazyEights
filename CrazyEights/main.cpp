#include "src/Game.h"
#include "src/Utils/Input.h"
#include "src/Utils/Math.h"
#include "src/Utils/Utils.h"
#include "template/Player.h"

int main()
{
	// Seed random num generator at the start
	srand(time(nullptr));
	Game* game = new Game();
	game->Setup();
	return 0;
}
