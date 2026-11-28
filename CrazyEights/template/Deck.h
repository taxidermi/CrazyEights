#pragma once
#include <vector>
#include <functional>

class Card;

/**
 * @brief Deck class represents a collection of cards in a vector format.
 * Intended to represent a deck, however can be used for stockpiles, discard piles, and other uses.
 */
class Deck
{
	/** Vector of Card objects. Private, so must be accessed through indirectly through functions. */
	std::vector<Card*> deckVector = {};

public:
	/**
	 * Constructor to make a new deck. Can pre-fill the deck with ordered cards, does not by default.
	 * Also sets the seed for random number generation (required for shuffling the deck, see shuffle() function).
	 * Current time is used for seed (see https://en.cppreference.com/w/cpp/chrono/c/time)
	 * @param fillDeck Should this deck be filled with cards.
	 * @param fillDeckTimes How many times will the deck be filled (like a multiple, 52 * fillDeckTimes)
	 */
	explicit Deck(bool fillDeck = false, int fillDeckTimes = 1);

	/** Deck destructor */
	~Deck();

	/**
	 * Gets the size of the deck.
	 * @return The number of cards in the deck.
	 */
	int GetSize() const;
	/**
	 * Returns true/false depending on whether there are any cards in the deck.
	 * @return boolean flag of if the deck is empty.
	 */
	bool IsEmpty() const;

	/**
	 * Shuffles the deck into a pseudo-random order. Uses the current time to set the seed for shuffle algorithm.
	 * See constructor documentation for more information on this.
	 */
	void Shuffle();

	/** Removes all cards from the deck. */
	void Clear();

	/**
	 * Fills the deck with all 52 cards. Does not shuffle the deck.
	 * @param times How many times will the deck get filled (like a multiple).
	 */
	void FillDeck(int times = 1);

	/**
	 * Adds a new card to the deck. Card is placed at the back of the deck vector.
	 * @param newCard New card object to be added to the deck.
	 */
	void AddCard(Card* newCard);

	/**
	 * Returns the card at the top of deck. Will return the last card in the vector.
	 * Important to note is the card will not be removed from the deck.
	 * @return Card object of the top card in the deck.
	 */
	Card* PeekTopCard() const;
	/**
	 * Returns the card at the given index. Important to note is the card will not be removed from the deck.
	 * @param index The index of the desired card.
	 * @return Card object of the card at the given index.
	 */
	Card* PeekCard(int index) const;
	/**
	 * Removes and returns the card at the top of the deck. Will return the last card in the vector.
	 * Important to note is the card will be removed from the deck.
	 * @return Card object of the top card in the deck.
	 */
	Card* GetTopCard();
	/**
	 * Removes and returns the card at the given index. Important to note is the card will be removed from the deck.
	 * @param index The index of the desired card.
	 * @return Card object of the card at the given index.
	 */
	Card* GetCard(int index);
	/**
	 * Removes the card at the given index from the deck. Does not return the removed card.
	 * @param index The index of the desired card to remove.
	 */
	void RemoveCard(int index);

	/** Array of function wrappers for when a card gets added to this deck. Used like signals found in game engines. */
	std::vector<std::function<void(Card* card)>> OnCardAddedSignals = {};
	/** Array of function wrappers for when a card gets removed from this deck. Used like signals found in game engines. */
	std::vector<std::function<void(Card* card)>> OnCardRemovedSignals = {};
};

