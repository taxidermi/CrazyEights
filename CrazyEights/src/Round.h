#pragma once
#include <vector>

// Forward declarations
class Deck;
class Player;
class Card;

/** Enum to represent the possible states of a round. */
enum class RoundState
{
	WAITING,
	STARTING,
	PLAYING,
	FINISHED,
	MAX
};

/**
 * Round class to handle a single round. Manages setting up card decks and player's hands, and looping through each
 * player, giving them a turn until one player wins by emptying their hand.
 */
class Round
{
public:
	/** Round constructor. Requires a vector of players */
	explicit Round(std::vector<Player*> plrs);

	/** Clean up this round object. Destroy's all decks, clears all references and resets the round state to WAITING. */
	void Cleanup();

private:
	/** Vector of player pointers. Private, only used in this class. */
	std::vector<Player*> players = {};
	/**
	 * Card deck, acting as the draw pile. Private, only used in this class.
	 * @see GetCardDeck()
	 */
	Deck* cardDeck = nullptr;
	/**
	 * Discard pile, for when a player places a card. Private, access indirectly through functions.
	 * @see GetDiscardPile()
	 */
	Deck* discardPile = nullptr;
	/**
	 * The current round state. Private, access indirectly through functions.
	 * @see GetCurrentRoundState(), SetCurrentRoundState(RoundState newState)
	 */
	RoundState currentRoundState = RoundState::WAITING;
	/**
	 * The previous round state. Private, access indirectly through functions.
	 * @see GetPreviousRoundState(), SetPreviousRoundState(RoundState newState)
	 */
	RoundState previousRoundState = RoundState::WAITING;

public:
	Deck* GetCardDeck() const;
	Deck* GetDiscardPile() const;

	RoundState GetCurrentRoundState() const;
	/** Set the current round state to a new state. */
	void SetCurrentRoundState(RoundState newState);
	RoundState GetPreviousRoundState() const;
	/** Set the previous round state to a new state. */
	void SetPreviousRoundState(RoundState newState);

	/**
	 * Update the current round state to a new state. Updates both the Current and Previous round state variables.
	 * @param newState The new state to set the current round state to.
	 */
	void UpdateRoundState(RoundState newState);

	/** Start the round. Creates the card and discard deck and gives each player the starting amount of cards before beginning. */
	void Run();

	/**
	 * Remove and places a card onto the discard pile from a player's hand.
	 * @param player The player who is placing the card.
	 * @param card The card that is being placed.
	 * @return True if the card was successfully removed and placed.
	 */
	bool DiscardCard(Player* player, Card* card) const;

	/**
	 * Handle drawing cards for the given player. Handles refilling the draw pile if it runs out with the discard pile.
	 * @param player The player that is drawing cards.
	 * @return The drawn card that matches the current top card.
	 */
	Card* HandleDrawingCards(Player* player) const;

	/**
	 * Handle the round when a player wins.
	 * @param winningPlayer The player that has won the round.
	 */
	void OnRoundFinished(Player* winningPlayer) const;

	/** Refill the card deck with the discard pile. Leaves the current top card alone. */
	void RefillDeck() const;
};