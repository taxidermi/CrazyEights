#include "Game.h"

#include "Utils/Utils.h"
#include "../template/Player.h"
#include "Bot.h"
#include "Round.h"
#include "Structs/Color.h"
#include "Utils/Console.h"
#include "Utils/Input.h"
#include "Utils/Math.h"
#include "Utils/String.h"

std::vector<Player*> Game::GetPlayers()
{
	return players;
}

void Game::ClearPlayers()
{
	// Reverse for loop, as a normal for loop causes the entire vector to be updated/shifted down, which is slower.
	for (int i = static_cast<int>(players.size()) - 1; i > 0; i--)
		delete players[i];
	players.clear();
	playerColorsAvailable = Colors::PlayerColors; // Reset available colors
}

Round* Game::GetCurrentRound() const
{
	return currentRound;
}

Color Game::GetRandomPlayerColor()
{
	if (playerColorsAvailable.empty()) // No colors available, default return to white
		return Colors::White;
	// Get and remove a random color from the available colors
	const int colorIndex = Utils::Math::RandRange(0, static_cast<int>(playerColorsAvailable.size()) - 1);
	const Color color = playerColorsAvailable[colorIndex];
	playerColorsAvailable.erase(playerColorsAvailable.begin() + colorIndex);
	return color;
}

void Game::CreateNewRound()
{
	if (currentRound != nullptr)
		delete currentRound;
	currentRound = new Round(players);
}

void Game::CreatePlayers(const int numOfPlayers)
{
	for (int i = 0; i < numOfPlayers; i++)
	{
		std::string playerName = "Player " + std::to_string(i + 1);
		while (true) // Loop until the player enters a valid name
		{
			playerName = Utils::Input::AskUserForInput<std::string>("Enter Player " +
				std::to_string(i + 1) + "'s name: "); // i + 1 because "i" starts at 0
			if (IsPlayerNameTaken(playerName)) // Name is already taken
				Utils::Console::PrintColoredText("'" + playerName + "' already taken!", Colors::Red);
			else // Name is valid, exit loop and create the player
				break;
		}
		players.push_back(new Player(playerName, GetRandomPlayerColor()));
	}
	std::cout << "Created ";
	Utils::Console::PrintColoredText(std::to_string(numOfPlayers), Colors::Green);
	std::cout << (numOfPlayers > 1 ? "players" : "player") << "!\n";
}

void Game::CreateBotPlayers(const int numOfBots)
{
	for (int i = 0; i < numOfBots; i++)
		players.push_back(new Bot(std::string("Bot " + std::to_string(i + 1)), GetRandomPlayerColor()));
	std::cout << "Created ";
	Utils::Console::PrintColoredText(std::to_string(numOfBots), Colors::Aqua);
	std::cout << (numOfBots > 1 ? "bots" : "bot") << "!\n";
}

Player* Game::GetPlayerWithHighestScore() const
{
	// Loop through all players and see if their score is higher than the highestScore value
	int highestScore = 0;
	Player* highestScoringPlayer = nullptr;
	for (Player* player : players)
	{
		if (player->GetScore() > highestScore)
		{
			highestScore = player->GetScore();
			highestScoringPlayer = player;
		}
	}
	return highestScoringPlayer;
}

bool Game::IsPlayerNameTaken(const std::string& name, const bool checkCase) const
{
	for (Player* player : players)
	{
		// Case check
		if (checkCase && Utils::String::ToLower(player->GetName()) == Utils::String::ToLower(name))
			return true;
		// No case check
		if (player->GetName() == name)
			return true;
	}
	return false;
}

void Game::PrintWelcomeMessage()
{
	Utils::Console::PrintSplitter('=', 80); // Top splitter
	const std::string title = "Welcome to Crazy Eights!";
	const int centerSpaces = (80 - static_cast<int>(title.size())) / 2;
	std::cout << std::string(centerSpaces, ' '); // Center the title/middle text
	Utils::Console::PrintColoredText("Welcome to", Colors::White);
	Utils::Console::PrintColorfulLine("Crazy Eights!");
	Utils::Console::PrintSplitter('=', 80); // Bottom splitter
}

void Game::PrintScoreboard() const
{
	Utils::Console::PrintTitle("Scoreboard", '-');
	// Sort players by highest score
	const std::vector<Player*> sortedPlayers = Player::SortPlayersByScore(players);
	for (int i = 0; i < sortedPlayers.size(); i++)
	{
		Player* player = sortedPlayers[i];
		std::cout << "[" << std::to_string(i + 1) << "] "; // "i + 1" to show where each player ranks
		Utils::Console::PrintColoredText(player->GetName(), player->GetPlayerColor(), false);
		std::cout << ", score: " << player->GetScore() << "\n";
	}
}

void Game::Run()
{
	// Start the running loop
	bool runningLoop = true;
	while (runningLoop)
	{
		Utils::Console::Clear();
		PrintWelcomeMessage();
		Utils::SleepForMs(750);
		switch (Utils::Input::AskUserForInput("Select an option [1] Play, [2] Rules [3] Exit: ",
			1, 3, true))
		{
			case 1: // Play
				StartGame();
				break;
			case 2: // Rules
				Utils::Console::PrintTitle("Rules", '-');
				Utils::Console::PrintAnimated("The short answer is: it's like UNO but without the PVP or the fun cards");
				Utils::SleepForMs(1500);
				Utils::Console::PrintAnimated("The actual answer is:");
				Utils::SleepForMs(300);
				Utils::Console::PrintAnimated("Each player starts with 5 cards, and the first player to empty "
								  "their hand wins!");
				Utils::Console::PrintAnimated("Each turn, the player must either place a card down that matches the "
								  "top card, or draw a card until they get a matching one.");
				Utils::Console::PrintAnimated("Eights are wild! They can be placed anytime, and once placed, "
								  "the player can choose the next matching suit.");
				Utils::Console::PrintAnimated("At the end of a round, every card in every player's hand is "
								  "added up and given to the winning player.");
				Utils::Console::PrintAnimated("The game (can) repeat until a player reaches the winning score "
								  "target, which is 50 times the number of players!");
				// Give user time to read, then wait for any key to be pressed to go back to the menu
				Utils::SleepForS(5);
				std::cout << "\nPress any key to continue...";
				Utils::Input::WaitForUserInput();
				break;
			case 3: // Exit
				std::cout << "Thank you for playing!\nExiting...\n";
				runningLoop = false;
				Utils::SleepForS(1);
				break;
			default:
				break;
		}
	}
	// Game is over and user wants to exit
	// No need to call Reset(), as it gets called at the end of StartGame()
}

void Game::Reset()
{
	ClearPlayers();
	if (currentRound != nullptr)
		delete currentRound;
}

void Game::StartGame()
{
	Reset(); // Clear any leftover players and the previous round, if it still exists
	Utils::Console::Clear();
	// Start by creating the players and bots (8 maximum). Both are added to the same players array.
	Utils::Console::PrintTitle("SETUP PLAYERS", '=');
	const int numOfPlayers = Utils::Input::AskUserForInput("Please enter the number of players (1-8): ",
		1, 8);
	CreatePlayers(numOfPlayers);
	// Ask to create any bots. If there is one player, force there to be a minimum number of 1
	const int numOfBots = Utils::Input::AskUserForInput("Please enter the number of bot players (" +
		std::string(numOfPlayers == 1 ? "1" : "0") + "-3): ",numOfPlayers == 1 ? 1 : 0, 8 - numOfPlayers);
	CreateBotPlayers(numOfBots);
	// The main gameplay loop (not the "game running" loop). Manages creating and running a game round, checking what
	// should be done afterward and if anyone has won
	while (true)
	{
		// Create and start a new round, using the players (and bots) that were created above
		CreateNewRound();
		currentRound->Run();
		// Wait for round to finish (while loop). Once round is finished, it gets cleaned up (not deleted) and this will continue
		// Print a round over title and the current scoreboard
		Utils::Console::PrintTitle("ROUND OVER", '=');
		PrintScoreboard();
		// Check if there is a winning player
		Player* highestScoringPlayer = GetPlayerWithHighestScore();
		if (highestScoringPlayer->GetScore() >= 50 * players.size())
		{
			// Print out a colorful win text, wait for user input and then exit the while loop to go back to the menu
			Utils::Console::PrintColoredText(highestScoringPlayer->GetName(), highestScoringPlayer->GetPlayerColor());
			Utils::Console::PrintColorfulAnimated("Wins! Score: " + std::to_string(highestScoringPlayer->GetScore()));
			Utils::SleepForS(3);
			std::cout << "Press any key to go back to the menu...";
			Utils::Input::WaitForUserInput();
			break; // Break out of this while loop, back to the menu
		}
		// There is no winning player, the game can continue
		// Ask user if they want to continue or exit
		std::cout << "The game is not over! No one has reached the winning score of ";
		Utils::Console::PrintColoredText(std::to_string(50 * players.size()), Colors::Green);
		std::cout << "yet!\n";
		const int userGameOption = Utils::Input::AskUserForInput("Would you like to continue? [1] Continue, [2] Exit: ",
			1, 2);
		if (userGameOption == 2) // Exit back to the menu
			break; // Break out of this while loop
		// else if (userGameOption == 1)
		// Continue - since we are in the while loop, it will go back to the top and restart the game, no further action needed
	}
	// Clean up the game. Will loop back to the runningLoop in Game::Run()
	Reset();
}
