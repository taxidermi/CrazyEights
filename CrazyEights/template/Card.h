#pragma once
#include <string>
#include <vector>

/**
 * @brief Card class represents a single card when instantiated.
 */
class Card
{
public:
	/** String array of all the possible card suits. */
	static const std::string CardSuits[4]; // Declared/initialized in the source file

private:
	/** Rank of card. Private, so must be accessed through getter and setter functions. */
	int rank;
	/** Suit of card. Private, so must be accessed through getter and setter functions. */
	std::string suit;
public:
	/**
	 * Constructor to create a card. Requires an initial Rank and Suit when created.
	 * @param initRank An initial rank, as an integer (A=1, 2=2,... J=11, Q=12, K=13)
	 * @param initSuit An initial suit, given as a string
	 */
	Card(int initRank, const std::string& initSuit);

	/**
	 * Get the card's rank.
	 * @return The rank of the card as an integer.
	 */
	int GetRank() const;
	/**
	 * Set a new rank for the card.
	 * @param newRank An integer of the new card rank.
	 */
	void SetRank(int newRank);

	/**
	 * Get the card's suit.
	 * @return The suit of the card as a string.
	 */
	std::string GetSuit();
	/**
	 * Set a new suit for the card.
	 * @param newSuit A string of the new card suit.
	 */
	void SetSuit(const std::string& newSuit);

	/**
	 * Get a string representation of the card.
	 * @return String representation of the card in the following format: "[rank] of [suit]".
	 */
	std::string ToString();

	/**
	* Check if another card matches this card (is it the same rank or suit)
	* @return True if the cards match one-another
	*/
	bool DoesCardMatch(Card* otherCard) const;

	/**
	 * @return The score value of this card.
	 */
	int GetCardScore() const;

	/** Create a random card and return it (Workshop session 5) */
	static Card* CreateRandomCard();

	/**
	 * Get the suit from a user input option.
	 * @param option The suit option
	 * @return The suit string
	 */
	static std::string GetCardSuitFromOption(int option);

	/**
	 * Get the index of the given suit.
	 * @param suit The selected suit.
	 * @return The index of the given suit.
	 */
	static int GetCardSuitIndexFromOption(const std::string& suit);

	/**
	 * Sort the given cards by suit.
	 * @param cards Vector reference of the cards to sort.
	 */
	static void SortCardsBySuit(std::vector<Card*>& cards);

	/**
	 * Sort the given cards by rank.
	 * @param cards Vector reference of the cards to sort.
	 */
	static void SortCardsByRank(std::vector<Card*>& cards);

	/**
	 * Sorts the given cards by suit and rank.
	 * @param cards Vector reference of the cards to sort.
	 */
	static void SortCards(std::vector<Card*>& cards);

	/**
	 * Print the given vector of cards in one line and in a clean format.
	 * @param cards The cards to output
	 * @param includeCardIndex Should the index of the card be printed (in [] brackets)
	 * @param cardIndexOffset Offset the card index, for making user input nicer
	 * @param cardToMatch Outputted cards will be green if they can match the passed card, red if not.
	 * @param animated Should the outputted cards be animated.
	 * @param animatedDelayBetweenCharacters The animated delay between each outputted character.
	 */
	static void PrintCards(const std::vector<Card*>& cards, bool includeCardIndex = false, int cardIndexOffset = 0,
		Card* cardToMatch = nullptr, bool animated = false, int animatedDelayBetweenCharacters = 25);
};

