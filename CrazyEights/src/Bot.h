#pragma once
#include "../template/Player.h"

/**
 * Bot class that is a child class of Player. Handles the player's turn by automatically picking
 * options/actions at random.
 * @see Player
 */
class Bot : public Player
{
public:
	Bot(const std::string& botName, const Color color) : Player(botName, color) {}

	/**
	 * Handle the bot's turn. The bot will automatically choose the appropriate turn action, and then perform the selected action.
	 * @param round Reference to the current round object.
	 * @return Result of the bot's turn, if they win or pass their turn.
	 */
	PlayerTurnResult HandlePlayerTurn(Round* round) override;

protected:
	/**
	* Ask the bot what action they want to perform. Automatically picks the PLACE option if they have any matchable cards.
	* @param topCard The card that is on top of the discard pile, which the bot needs to match.
	*/
	PlayerTurnAction AskPlayerForTurn(Card* topCard) override;
	/**
	 * Handle the bot placing a card. Happens during the 'HandlePlayerTurn' function.
	 * @param round Current round reference
	 * @param card Card to place
	 * @return The result of placing the card. Includes "FAILED" and "WON" as results.
	 */
	PlayerPlaceCardResult HandlePlacingCard(Round* round, Card* card) override;

	/**
	 * Handle the bot placing a card of the rank '8'.
	 * @param card The eight card to place. Must be placed in the discard pile beforehand.
	 */
	void HandlePlacingEight(Card* card) override;

public:
	/** Vector of possible names for bots. */
	static const std::string BotNames[30]; // Declared in source file
};

