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

Game::Game()
{
	playerColorsAvailable = Colors::PlayerColors;
}

Game::~Game()
{
	ClearPlayers();
	delete round;
}

std::vector<Player*> Game::GetPlayers()
{
	return players;
}

void Game::ClearPlayers()
{
	for (int i = static_cast<int>(players.size()) - 1; i > 0; i--)
		delete players[i];
	players.clear();
}

Round* Game::GetRound() const
{
	return this->round;
}

Color Game::GetRandomPlayerColor()
{
	if (playerColorsAvailable.empty())
		return Colors::White;
	const int colorIndex = Utils::Math::RandRange(0, static_cast<int>(playerColorsAvailable.size()) - 1);
	const Color color = playerColorsAvailable[colorIndex];
	playerColorsAvailable.erase(playerColorsAvailable.begin() + colorIndex);
	return color;
}

void Game::CreateNewRound()
{
	/*if (round != nullptr)
		delete round;*/
	round = new Round(players);
}

void Game::CreatePlayers(const int numOfPlayers)
{
	for (int i = 0; i < numOfPlayers; i++)
	{
		std::string playerName = "Player " + std::to_string(i + 1);
		// Loop until the player enters a valid name
		while (true)
		{
			playerName = Utils::Input::AskUserForInput<std::string>("Enter Player " +
				std::to_string(i + 1) + "'s name: "); // i + 1 because i starts at 0
			if (IsPlayerNameTaken(playerName)) // Name is already taken
				Utils::Console::PrintColoredText("'" + playerName + "' already taken!", Colors::Red);
			else // Name is valid, create player
				break;
		}
		players.push_back(new Player(playerName, GetRandomPlayerColor()));
	}
	std::string output = "Created " + std::to_string(numOfPlayers) + " player";
	if (numOfPlayers > 1)
		output += 's';
	std::cout << output << "!\n";
}

void Game::CreateBotPlayers(const int numOfBots)
{
	for (int i = 0; i < numOfBots; i++)
		players.push_back(new Bot(std::string("Bot " + std::to_string(i + 1)), GetRandomPlayerColor()));
	std::string output = "Created " + std::to_string(numOfBots) + " bot";
	if (numOfBots > 1)
		output += 's';
	std::cout << output << "!\n";
}

Player* Game::GetPlayerWithHighestScore() const
{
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
	Utils::Console::PrintSplitter('=', 80);
	const std::string title = "Welcome to Crazy Eights!";
	const int centerSpaces = (80 - static_cast<int>(title.size())) / 2;
	std::cout << std::string(centerSpaces, ' ');
	Utils::Console::PrintColoredText("Welcome to", Colors::White);
	Utils::Console::PrintColorfulLine("Crazy Eights!");
	Utils::Console::PrintSplitter('=', 80);
}

void Game::PrintScoreboard() const
{
	Utils::Console::PrintTitle("Scoreboard", '-');
	// Sort players by highest score
	const std::vector<Player*> sortedPlayers = Player::SortPlayersByScore(players);
	for (int i = 0; i < sortedPlayers.size(); i++)
	{
		Player* player = sortedPlayers[i];
		std::cout << "[" << std::to_string(i + 1) << "] ";
		Utils::Console::PrintColoredText(player->GetName(), player->GetPlayerColor(), false);
		std::cout << ", score: " << player->GetScore() << "\n";
	}
}

void Game::Setup()
{
	// Start the running loop
	bool runningLoop = true;
	while (runningLoop)
	{
		Utils::Console::Clear();
		PrintWelcomeMessage();
		Utils::SleepForMs(750);
		switch (Utils::Input::AskUserForInput("Select an option ([1] Play [2] Rules [3] Exit): ", 1, 3, true))
		{
			case 1: // Play
				StartGame();
				break;
			case 2: // Rules
				Utils::Console::PrintTitle("Rules", '-');
				Utils::Console::PrintAnimated("Short answer: it's like UNO but without the PVP or the fun cards");
				Utils::SleepForMs(1500);
				Utils::Console::PrintAnimated("The actual answer:");
				Utils::SleepForMs(300);
				Utils::Console::PrintAnimated("Each player starts with 5 cards, and the first player to empty "
								  "their hand wins!");
				Utils::Console::PrintAnimated("Each turn, the player must either place a card down that matches the "
								  "top card, or draw a card until they get a matching one.");
				Utils::Console::PrintAnimated("Eights are wild! They can be placed anytime, and once placed, "
								  "the player can choose the next matching suit.");
				Utils::SleepForS(5);
				std::cout << "\nEnter anything to continue...";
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
}

void Game::StartGame()
{
	Utils::Console::Clear();
	Utils::Console::PrintTitle("SETUP PLAYERS", '=');
	// Start by creating the player's and bot's. Both are added to the players array.
	const int numOfPlayers = Utils::Input::AskUserForInput("Please enter the number of players (1-8): ",
		1, 8);
	CreatePlayers(numOfPlayers);
	// Ask to create any bots. If there is one player, force there to be a min of 1 bots
	const int numOfBots = Utils::Input::AskUserForInput("Please enter the number of bot players (" +
		std::string(numOfPlayers == 1 ? "1" : "0") + "-3): ",numOfPlayers == 1 ? 1 : 0, 3);
	CreateBotPlayers(numOfBots);

	// Game loop
	while (true)
	{
		// Create and start a new round, using the players (and bots) that were created above
		CreateNewRound();
		// Start the round
		round->StartRound();
		// Wait for round to finish (while loop)
		// Once round is finished, it gets deleted and this will continue
		// Print a round over title
		Utils::Console::PrintTitle("ROUND OVER", '=');
		// Print out the scoreboard
		PrintScoreboard();
		// Check if there is a winning player
		Player* highestScoringPlayer = GetPlayerWithHighestScore();
		if (highestScoringPlayer->GetScore() >= 50 * players.size())
		{
			Utils::Console::PrintColoredText(highestScoringPlayer->GetName(), highestScoringPlayer->GetPlayerColor());
			Utils::Console::PrintColorfulAnimated("Wins! Score: " + std::to_string(highestScoringPlayer->GetScore()));
			Utils::SleepForS(3);
			std::cout << "Press any key to go back to the menu...";
			Utils::Input::WaitForUserInput();
			break; // Break out of this while loop, back to the menu
		}
		// There is no winning play, the game must continue
		// Ask user if they want to continue or exit
		std::cout << "The game is not over! No one has reached the winning score of ";
		Utils::Console::PrintColoredText(std::to_string(50 * players.size()), Colors::Green);
		std::cout << "yet!\n";
		const int userGameOption = Utils::Input::AskUserForInput("Would you like to continue? ([1]: Continue, [2]: Exit): ",
			1, 2);
		if (userGameOption == 2) // Exit back to the menu
			break; // Break out of this while loop
		// else if (userGameOption == 1) Continue - since we are in the while loop, it will go back to the top and restart the game, no further action needed
	}
	// Clean up the game. Will loop back to the while runningLoop in Game::Setup()
	ClearPlayers();
}