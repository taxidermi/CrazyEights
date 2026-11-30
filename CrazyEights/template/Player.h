#pragma once
#include <functional>
#include <string>
#include <vector>

#include "../src/Structs/Color.h"

// Forward declarations
class Round;
class Card;

/** Enum used for the action of a player's turn. */
enum class PlayerTurnAction
{
	DRAW,
	PLACE,
	MAX
};

/** Enum used for the result of a player's turn. */
enum class PlayerTurnResult
{
	PASS, // Pass to next player
	WIN, // Player won
	MAX
};

/** Enum used for the result of placing a card */
enum class PlayerPlaceCardResult
{
	PLACED, // Player placed the card, nothing extra happened
	WON, // Player placed their last card and won
	FAILED, // Failed to place the card
	MAX
};

/**
 * @brief Player class represents a single player, either human or bot. Player has a name, a hand, and a score.
 * Class does not get input from terminal directly.
 * @see src/Bot.h
 */
class Player
{
	/** Name of the player playing. Private, so must be accessed indirectly through functions. */
	std::string name;
	/** Player's hand. Stored as a vector of Card objects. Private, so must be accessed indirectly through functions. */
	std::vector<Card*> hand;
	/** Player's score. Changes to score must be made using the changeScoreBy, setScore, and getScore functions. */
	int score;
	/** Player's color. Only for visuals, does not affect the game or any gameplay. */
	Color playerColor = Colors::White;

public:
	/** Constructor to create a Player. Set's player name to "Unnamed Player", hand starts empty, and sets score to 0. */
	Player();
	/**
	 * Constructor to create a Player with a name and a color (defaults to white). Hand starts empty, and sets score to 0.
	 * @param playerName What name to give the player
	 * @param color What color to give the player
	 */
	explicit Player(const std::string& playerName, Color color = Colors::White);

	/** Player deconstructor. Calls Cleanup() */
	virtual ~Player();

	/** Clean up the player. Clears their hand.*/
	void Cleanup();

	/**
	 * Get the player's name.
	 * @return The name of the player, as a string.
	 */
	std::string GetName();
	/**
	 * Set the player's name.
	 * @param newName The new name of the player, as a string.
	 */
	void SetName(const std::string& newName);

	/**
	 * Get the number of cards in the player's hand.
	 * @return the size of hand.
	 */
	int GetHandSize() const;
	/**
	 * Get the entire hand of the player.
	 * @return A vector containing the Card objects in the player's hand.
	 */
	std::vector<Card*> GetHand();
	/** Clears the player's hand. Removes all cards from the player's hand permanently (deletes all of them). */
	void ClearHand();
	/**
	 * Returns true/false depending on whether there are any cards in the player's hand.
	 * @return boolean flag of if the player's hand is empty.
	 */
	bool IsEmpty() const;
	/** Sorts the player's hand, sorting the cards by suit then rank. */
	void SortHand();

	/** Get the player's playerColor */
	Color GetPlayerColor() const;
	/**
	 * Set the player's playerColor
	 * @param newColor The new color for the player
	 */
	void SetPlayerColor(Color newColor);

	/**
	 * Returns the card at the given index. Important to note is the card will not be removed from the player's hand.
	 * @param index The index of the desired card.
	 * @return Card object of the card at the given index.
	 */
	Card* PeekCard(int index) const;
	/**
	 * Removes and returns the card at the given index. Important to note is the card will be removed from the player's hand.
	 * @param index The index of the desired card.
	 * @return Card object of the card at the given index.
	 */
	Card* GetCard(int index);
	/**
	 * Adds a new card to the player's hand. Card is placed at the back of the hand vector.
	 * @param newCard New card object to be added to the player's hand.
	 */
	void AddCard(Card* newCard);
	/**
	 * Removes the card at the given index from the player's hand.
	 * @param index The index of the card to be removed.
	 * @return True if the card was removed.
	 * @see RemoveCard(const Card* cardToRemove)
	 */
	bool RemoveCard(int index);
	/**
	 * Removes the card from the player's hand, if found.
	 * @param cardToRemove The card pointer to remove
	 * @return True if the card was removed, false if it was not found/removed.
	 * @see RemoveCard(int index)
	 */
	bool RemoveCard(const Card* cardToRemove);
	/**
	* Search the player's hand for a card with the given rank.
	* @return The index of the first card found, -1 if no card was found.
	* @see FindCard(const std::string& suit), FindCard(int rank, const std::string& suit),
	* GetCardIndex(const Card* cardToFind)
	*/
	int FindCard(int rank) const;
	/**
	* Search the player's hand for a card with the given suit.
	* @return The index of the first card found, -1 if no card was found.
	* @see FindCard(int rank), FindCard(int rank, const std::string& suit),
	* GetCardIndex(const Card* cardToFind)
	*/
	int FindCard(const std::string& suit) const;
	/**
	* Search the player's hand for a card with the given rank and suit.
	* @return The index of the first card found, -1 if no card was found.
	* @see FindCard(int rank), FindCard(const std::string& suit),
	* GetCardIndex(const Card* cardToFind)
	*/
	int FindCard(int rank, const std::string& suit) const;
	/**
	 * Get the given card's index in the player's hand.
	 * @param cardToFind Pointer to the card to search for.
	 * @return The index of the passed card, -1 if it was not found.
	 * @see FindCard(int rank), FindCard(const std::string& suit), FindCard(int rank, const std::string& suit)
	 */
	int GetCardIndex(const Card* cardToFind) const;
	/**
	 * Get all the cards that the player can match with the passed other card.
	 * @param otherCard The other card to get all the cards the player can match with.
	 * @return Vector of cards that can match the other card.
	 */
	std::vector<Card*> GetMatchableCards(Card* otherCard) const;
	/**
	* Check if the player can match the other card.
	* @return True if the player has a card that can match the other card.
	*/
	bool CanPlayerMatchCard(Card* otherCard) const;

	/**
	 * Alter the player's score by the given integer.
	 * @param toAdd Score to add to player's score. Score will be reduced if toAdd is negative.
	 * @see SetScore(int newScore)
	 */
	void ChangeScoreBy(int toAdd);
	/**
	 * Set a new score, overwriting the previous score.
	 * @param newScore New player score, given as an integer.
	 * @see ChangeScoreBy(int toAdd)
	 */
	void SetScore(int newScore);
	/**
	 * Gets the player's score.
	 * @return Player's score, given as an integer.
	 */
	int GetScore() const;
	/**
	 * Calculates and returns the sum of all ranks from cards in the player's hand. Important to note is face cards are
	 * interpreted as 11, 12, and 13.
	 * @return Sum of all cards in player's hand.
	 */
	int SumHand() const;

	/**
	 * Output every card the player has to the console.
	 * @param includeCardIndex Print out the card index in square brackets.
	 * @param cardIndexOffset Offset the outputted index by the value. Example use case would be if you want the player
	 * to input a card to use/place, but you don't want them to have to reach over to 0.
	 * @param cardToMatch The player's cards will be colored in red or green depending on if the player can
	 * match this card.
	 * @param animated Should the outputted message be animated.
     * @param animatedDelayBetweenCharacters The animated delay between each outputted character.
	 */
	void OutputHand(bool includeCardIndex = false, int cardIndexOffset = 0, Card* cardToMatch = nullptr, bool animated = false,
		int animatedDelayBetweenCharacters = 15) const;

	/** Output a turn title message for the player. */
	void OutputPlayerTurnTitle();

	/**
	 * Handle the player's turn. Gives the player their turn options, waits for input and then performs the selected action.
	 * @param round Reference to the current round object.
	 * @return Result of the player's turn, if they win or pass their turn
	 */
	virtual PlayerTurnResult HandlePlayerTurn(Round* round);

protected:
	/**
	* Ask the player what action they want to perform, giving them the list of available options.
	* @param topCard The card that is on top of the discard pile, which the player needs to match.
	*/
	virtual PlayerTurnAction AskPlayerForTurn(Card* topCard);
	/**
	 * @param canPlayerMatchCard Can the player match the current top card.
	 * @return The message to ask the player when asking for their turn.
	 */
	static std::string GetPlayerAskTurnMessage(bool canPlayerMatchCard);

	/**
	 * Handle the player placing a card. Happens during the 'HandlePlayerTurn' function.
	 * @param round Current round reference
	 * @param card Card to place
	 * @return The result of placing the card. Includes "FAILED" and "WON" as results.
	 */
	virtual PlayerPlaceCardResult HandlePlacingCard(Round* round, Card* card);

	/**
	 * Handle the player placing a card of the rank '8'.
	 * @param card The eight card to place. Must be placed in the discard pile beforehand.
	 */
	virtual void HandlePlacingEight(Card* card);

public:
	/** Array of function wrappers for when a card gets added to the hand. Use like signals. */
	std::vector<std::function<void(Card* card)>> OnCardAddedSignals = {};
	/** Array of function wrappers for when a card gets removed to the hand. Use like signals. */
	std::vector<std::function<void(Card* card)>> OnCardRemovedSignals = {};

protected:
	/** Called when a card gets added to the player's hand. Virtual function that can be overridden. */
	virtual void OnCardAdded(Card* addedCard); // Not implemented for Player
	/** Called when a card gets removed from the player's hand. Virtual function that can be overridden. */
	virtual void OnCardRemoved(Card* removedCard); // Not implemented for Player

public:
	/**
	 * Sort the given vector of players in order from the person who has the highest score to the lowest.
	 * @param unsortedPlayers Vector of players to sort through
	 * @return A sorted vector of players, in order from the highest score to the lowest.
	 */
	static std::vector<Player*> SortPlayersByScore(std::vector<Player*> unsortedPlayers);
};

