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
	// Reverse for loop, as a normal for loop causes the entire vector to be
	// updated/shifted down, which is slower and will cause an out of range error.
	for (int i = static_cast<int>(players.size()) - 1; i > 0; i--)
		delete players[i];
	players.clear();
	playerColorsAvailable = Colors::PlayerColors; // Reset available colors
}

Round* Game::GetCurrentRound() const
{
	return currentRound;
}

void Game::CreateNewRound()
{
	if (currentRound != nullptr)
	{
		delete currentRound;
		currentRound = nullptr;
	}
	currentRound = new Round(players);
}

Color Game::GetRandomPlayerColor()
{
	if (playerColorsAvailable.empty()) // No colors available, default to white
		return Colors::White;
	// Get and remove a random color from the available colors
	const int colorIndex = Utils::Math::RandRange(0, static_cast<int>(playerColorsAvailable.size()) - 1);
	const Color color = playerColorsAvailable[colorIndex];
	playerColorsAvailable.erase(playerColorsAvailable.begin() + colorIndex);
	return color;
}

std::string Game::GetRandomBotName()
{
	if (botNamesAvailable.empty()) // No bot names available, default to a random bot name
		return Bot::BotNames[Utils::Math::RandRange(0, static_cast<int>(Bot::BotNames->length()) - 1)];
	// Get and remove a random name from the available bot names
	const int botNameIndex = Utils::Math::RandRange(0, static_cast<int>(botNamesAvailable.size()) - 1);
	const std::string botName = botNamesAvailable[botNameIndex];
	botNamesAvailable.erase(botNamesAvailable.begin() + botNameIndex);
	return botName;
}

void Game::CreatePlayers(const int numOfPlayers)
{
	for (int i = 0; i < numOfPlayers; i++)
	{
		std::string playerName = "Player " + std::to_string(i + 1);
		while (true) // Loop until the player enters a valid name
		{
			playerName = Utils::Input::AskUserForInput<std::string>("Enter Player " +
				std::to_string(i + 1) + "'s name: ", true); // i + 1 because "i" starts at 0
			if (IsPlayerNameTaken(playerName)) // Name is already taken
				Utils::Console::PrintAnimated("'" + playerName + "' already taken!", Colors::Red, true);
			else // Name is valid, exit loop and create the player
				break;
		}
		players.push_back(new Player(playerName, GetRandomPlayerColor()));
	}
	Utils::Console::PrintAnimated("Created ", Colors::White);
	Utils::Console::PrintAnimated(std::to_string(numOfPlayers), Colors::Green);
	Utils::Console::PrintAnimated(' ' + std::string(numOfPlayers > 1 || numOfPlayers == 0 ? "players!\n" : "player!\n"),
		Colors::White);
}

void Game::CreateBotPlayers(const int numOfBots)
{
	// Update the available bot names
	botNamesAvailable.clear();
	botNamesAvailable.insert(botNamesAvailable.begin(), std::begin(Bot::BotNames), std::end(Bot::BotNames));
	for (int i = 0; i < numOfBots; i++)
		players.push_back(new Bot("Bot " + GetRandomBotName(), GetRandomPlayerColor()));
	Utils::Console::PrintAnimated("Created ", Colors::White);
	Utils::Console::PrintAnimated(std::to_string(numOfBots), Colors::Aqua);
	Utils::Console::PrintAnimated(' ' + std::string(numOfBots > 1 || numOfBots == 0 ? "bots!\n" : "bot!\n"),
		Colors::White);
	botNamesAvailable.clear(); // Clear to save memory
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
	Utils::Console::PrintSplitter('=', Colors::White, MenuSplitterLength); // Top splitter
	const std::string title = "Welcome to Crazy Eights!";
	const int gameNameCenterSpaces = (MenuSplitterLength - static_cast<int>(title.size())) / 2;
	std::cout << std::string(gameNameCenterSpaces, ' '); // Center the title/middle text
	Utils::Console::PrintColoredText("Welcome to", Colors::White, true);
	Utils::Console::PrintColorfulText("Crazy Eights!", true);
	const std::string devNameLine = "Created by Kyle Turner - Games Development YR.1, Unit 1A";
	const int devNameCenterSpaces = (MenuSplitterLength - static_cast<int>(devNameLine.size())) / 2;
	std::cout << std::string(devNameCenterSpaces, ' '); // Center the title/middle text
	Utils::Console::PrintColoredText("Created by", Colors::White, true);
	Utils::Console::PrintColoredText("Kyle Turner", Colors::Green);
	Utils::Console::PrintColoredLine(" - Games Development YR.1, Unit 1A", Colors::White);
	Utils::Console::PrintSplitter('=', Colors::White, MenuSplitterLength); // Bottom splitter
}

void Game::PrintScoreboard() const
{
	Utils::Console::PrintTitle("SCOREBOARD", Colors::White, Colors::White, '+');
	// Sort players by highest score
	const std::vector<Player*> sortedPlayers = Player::SortPlayersByScore(players);
	for (int i = 0; i < sortedPlayers.size(); i++)
	{
		Player* player = sortedPlayers[i];
		// Output the ranking of the player first, in brackets. "i + 1" to show where each player ranks.
		Utils::Console::PrintAnimated("[" + std::to_string(i + 1) + "] ", Colors::White, false,
			15);
		// Output the player's name with their color, then their score
		Utils::Console::PrintAnimated(player->GetName(), player->GetPlayerColor(), false, 15);
		Utils::Console::PrintAnimated(", Score: " + std::to_string(player->GetScore()), Colors::White,
			true, 15);
	}
}

void Game::PrintRules() const
{
	Utils::Console::PrintTitle("Rules", Colors::White, Colors::White, '-');
	Utils::Console::PrintAnimated("The short answer is: ", Colors::White);
	Utils::SleepForMs(500);
	Utils::Console::PrintAnimated("it's like UNO but without the PVP or the 'fun' cards", Colors::White,
		true);
	Utils::SleepForMs(1500);
	Utils::Console::PrintAnimated("The actual answer is:", Colors::White, true);
	Utils::SleepForMs(500);
	// Print out each line of the rules
	for (int i = 0; i < GameRulesLines.size() - 1; i++)
	{
		Utils::Console::PrintAnimated(GameRulesLines[i], Colors::White, true);
		// Sleep between each line. Skip the sleep for the final rule line.
		if (i != GameRulesLines.size() - 1)
			Utils::SleepForS(2);
	}
	// Give the user time to read, then wait for any key to be pressed to go back to the menu
	Utils::SleepForS(5);
	Utils::Console::PrintColoredText("\nPress any key to continue...", Colors::White);
	Utils::Input::WaitForUserInput();
}

void Game::Run()
{
	// Start the running loop
	bool runningLoop = true;
	while (runningLoop)
	{
		Utils::Console::Clear();
		Utils::SleepForMs(750);
		PrintWelcomeMessage();
		//Utils::SleepForMs(1250);
		// Center the menu options to the middle.
		const std::string menuOptionsMessage = "[1] Play, [2] Rules, [3] Exit: ";
		Utils::Console::PrintAnimated(std::string((MenuSplitterLength -
					static_cast<int>(menuOptionsMessage.size() + 1)) / 2, ' ')); // + 1 to the size, as user input takes up a space after
		Utils::Console::PrintAnimated(menuOptionsMessage, Colors::White);
		// Wait for user input. Empty ask message, outputted above.
		const int menuUserInput = Utils::Input::AskUserForInput("",1, 3, true);
		Utils::SleepForMs(300);
		switch (menuUserInput)
		{
		case 1: // Play
				StartGame();
				break;
			case 2: // Rules
				PrintRules();
				break;
			case 3: // Exit
			{
				Utils::Console::PrintSplitter('-', Colors::White);
				// Center the exit to the middle.
				const std::string exitMessage = "Thank you for playing! Exiting game...";
				Utils::Console::PrintAnimated(std::string((MenuSplitterLength -
					static_cast<int>(exitMessage.size())) / 2, ' '));
				Utils::Console::PrintAnimated(exitMessage, Colors::White);
				runningLoop = false;
				Utils::SleepForS(1);
				break;
			}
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
	{
		delete currentRound;
		currentRound = nullptr;
	}
}

void Game::StartGame()
{
	Reset(); // Clear any leftover players and the previous round, if it still exists
	Utils::Console::Clear();
	// Start by creating the players and bots (8 maximum). Both are added to the same players array.
	Utils::Console::PrintTitle("SETUP PLAYERS/BOTS", Colors::White, Colors::White, '=');
	Utils::SleepForMs(750);
	const int numOfPlayers = Utils::Input::AskUserForInput("Please enter the number of players (0-8): ",
		0, 8, true);
	CreatePlayers(numOfPlayers);
	// Ask to create any bots. If there is one or fewer players, force there to be a minimum number of 1
	const int minNumOfBots = numOfPlayers == 0 ? 2 : numOfPlayers == 1 ? 1 : 0;
	const int maxNumOfBots = 8 - numOfPlayers;
	int numOfBots = 0;
	if (maxNumOfBots != 0) // If any bots can be created, ask the user for the number that they want to create
		numOfBots = Utils::Input::AskUserForInput("Please enter the number of bot players (" +
			std::to_string(minNumOfBots) + '-' + std::to_string(maxNumOfBots) + "): ", minNumOfBots, maxNumOfBots, true);
	CreateBotPlayers(numOfBots);
	// Print out the total number of players, alongside the initial scoring
	Utils::Console::PrintAnimated("Total number of players: ", Colors::White);
	Utils::Console::PrintAnimated(std::to_string(static_cast<int>(players.size())), Colors::Blue, true);
	Utils::SleepForMs(750);
	PrintScoreboard();
	std::cout << "\n";
	Utils::SleepForS(2);
	Utils::Console::PrintAnimated("Starting game...", Colors::White, true);
	Utils::SleepForS(1);
	// The main gameplay loop (not the "game running" loop). Manages creating and running a game round, checking what
	// should be done afterward and if anyone has won
	while (true)
	{
		// Create and start a new round, using the players (and bots) that were created above
		CreateNewRound();
		currentRound->Run();
		// Wait for round to finish (while loop). Once round is finished, it gets cleaned up (not deleted) and this will continue
		// Print a round over title and the current scoreboard
		Utils::Console::PrintTitle("ROUND OVER", Colors::White, Colors::White, '=');
		PrintScoreboard();
		// Check if there is a winning player
		Player* highestScoringPlayer = GetPlayerWithHighestScore();
		if (highestScoringPlayer->GetScore() >= 50 * players.size())
		{
			// Print out a colorful win text, wait for user input and then exit the while loop to go back to the menu
			Utils::Console::PrintAnimated(highestScoringPlayer->GetName(), highestScoringPlayer->GetPlayerColor());
			Utils::Console::PrintAnimated(" Wins! Score: " + std::to_string(highestScoringPlayer->GetScore()),
				Colors::Yellow, true);
			Utils::SleepForS(3);
			Utils::Console::PrintAnimated("Press enter to go back to the menu...", Colors::White);
			Utils::Input::WaitForUserInput();
			break; // Break out of this while loop, back to the menu
		}
		// There is no winning player, the game can continue
		// Ask user if they want to continue or exit
		Utils::Console::PrintAnimated("The game is not over! No one has reached the winning score of ",
			Colors::White);
		Utils::Console::PrintAnimated(std::to_string(50 * players.size()), Colors::Green);
		Utils::Console::PrintAnimated(" yet!", Colors::White, true);
		const int userGameOption = Utils::Input::AskUserForInput("Would you like to continue? [1] Continue, [2] Exit: ",
			1, 2, true);
		if (userGameOption == 2) // Exit back to the menu
			break; // Break out of this while loop
		// else if (userGameOption == 1)
		// Continue - since we are in the while loop, it will go back to the top and restart the game, no further action needed
	}
	// Clean up the game. Will loop back to the runningLoop in Game::Run()
	Reset();
}
