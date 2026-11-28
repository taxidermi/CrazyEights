#pragma once
#include <vector>
#include "Structs/Color.h"

// Forward declarations
class Player;
class Round;

/**
 * Game class to handle and manage creating and running the game and players.
 */
class Game
{
public:
	/** Game constructor, unused. */
	Game() = default;

private:
	/**
	 * Vector array of player pointers. Private, use "GetPlayers()" to access.
	 * @see GetPlayers()
	 */
	std::vector<Player*> players = {};

	/** Current round object. Private, use "GetCurrentRound()" to access. */
	Round* currentRound = nullptr;

	/**
	 * Vector of available player colors, initialized on creation and used/modified when creating a player
	 * through "CreatePlayers() or CreateBotPlayers()"
	 */
	std::vector<Color> playerColorsAvailable = Colors::PlayerColors;

	/** Create a new round object. Delete's the previous round object if it exists. */
	void CreateNewRound();

	/**
	 * Creates a set number of players. Asks for the player's name when creating.
	 * @param numOfPlayers The number of players to create.
	 * @see template/Player.h
	 */
	void CreatePlayers(int numOfPlayers);
	/**
	 * Creates a set number of Bot players. Their names are set to "Bot 1/2/3...".
	 * @see src/Bot.h, src/template/Player.h
	 * @param numOfBots
	 */
	void CreateBotPlayers(int numOfBots);

	/**
	 * Check to see if a given name is already in use by a player.
	 * @param name The name to search for
	 * @param checkCase Should the name be case-sensitive?
	 * @return True if the name is already taken.
	 */
	bool IsPlayerNameTaken(const std::string& name, bool checkCase = true) const;

	/**
	 * Start the game. Creates the players and sets up a round. Once the round is set up, the game will loop until
	 * the round is over and someone has won. Asks for user input afterward to see if they want to continue or quit.
	 */
	void StartGame();

public:
	/**
	 * @return The vector of players from this game class, as pointers.
	 */
	std::vector<Player*> GetPlayers();
	/**
	 * @return The player with the highest score out of the players in the game.
	 */
	Player* GetPlayerWithHighestScore() const;
	/** Delete all players from the game and clear the players vector. */
	void ClearPlayers();
	/**
	 * Retrieve a random color from the "playerColorsAvailable" list. The random color gets removed before returning.
	 * @return A random color to use for a player's color.
	 */
	Color GetRandomPlayerColor();

	/** Get the current round object. */
	Round* GetCurrentRound() const;

	/** Sets up the game, starting the running loop and displaying the main menu. */
	void Run();
	/** Resets the game. Deletes any players, cleans up the previous round and resets other values. */
	void Reset();

	/** Print a welcome message to the terminal, displaying the game's name and logo. */
	static void PrintWelcomeMessage();
	/** Print a scoreboard, which shows each player's score and ranking, from highest to lowest. */
	void PrintScoreboard() const;
};