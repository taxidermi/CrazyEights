#include "Card.h"

#include <map>

#include "../src/Utils/Console.h"
#include "../src/Utils/Math.h"
#include "../src/Utils/Utils.h"

const std::string Card::CardSuits[4] = { "Clubs", "Diamonds", "Hearts", "Spades" };

Card::Card(const int initRank, const std::string& initSuit)
{
	rank = initRank;
	suit = initSuit;
}

int Card::GetRank() const
{
	return rank;
}

std::string Card::GetSuit()
{
	return suit;
}

void Card::SetRank(const int newRank)
{
	rank = newRank;
}

void Card::SetSuit(const std::string& newSuit)
{
	suit = newSuit;
}

std::string Card::ToString()
{
	switch (GetRank())
	{
		case 11:
			return "Jack of " + GetSuit();
		case 12:
			return "Queen of " + GetSuit();
		case 13:
			return "King of " + GetSuit();
		default:
			return std::to_string(rank) + " of " + GetSuit();
	}
}

bool Card::DoesCardMatch(Card* otherCard) const
{
	return otherCard->GetRank() == rank || otherCard->GetSuit() == suit ||
		GetRank() == 8; // The eights are crazy!!! (like a wildcard)
}

int Card::GetCardScore() const
{
	switch (rank)
	{
		case 8: // Eights are crazy!!!
			return 50;
		case 11:
		case 12:
		case 13: // Face cards return 10
			return 10;
		default: // Rest of the cards return their face value
			return rank;
	}
}

Card* Card::CreateRandomCard()
{
	const std::string suit = CardSuits[Utils::Math::RandRange(0, 3)];
	const int rank = Utils::Math::RandRange(1, 13);
	return new Card(rank, suit);
}

std::string Card::GetCardSuitFromOption(const int option)
{
	switch (option)
	{
		case 0:
			return "Clubs";
		case 1:
			return "Diamonds";
		case 2:
			return "Hearts";
		case 3:
			return "Spades";
		default:
			return "";
	}
}

int Card::GetCardSuitIndexFromOption(const std::string& suit)
{
	for (int i = 0; i < CardSuits->length(); i++)
	{
		if (CardSuits[i] == suit)
			return i;
	}
	return -1;
}

void Card::SortCardsBySuit(std::vector<Card*>& cards)
{
	// Create a map of <[suit], [vector of cards]> instead of 4 different vectors for each suit
	std::map<std::string, std::vector<Card*>> sortedCardsMap = {
		{"Clubs", {}}, {"Diamonds", {}}, {"Hearts", {}}, {"Spades", {}}
	};
	// Loop through all cards, adding them to the assigned mapped vector
	for (Card* card : cards)
		sortedCardsMap[card->GetSuit()].push_back(card);
	// Add all the vectors together, looping through each map and inserting them into one
	cards.clear();
	for (const std::string& cardSuit : CardSuits)
		cards.insert(std::end(cards), std::begin(sortedCardsMap[cardSuit]), std::end(sortedCardsMap[cardSuit]));
}

void Card::SortCardsByRank(std::vector<Card*>& cards)
{
	// Sort suit from highest to lowest (bubble sort)
	for (int i = 0; i < cards.size(); i++)
	{
		for (int x = i + 1; x < cards.size(); x++)
		{
			if (cards[i]->GetRank() > cards[x]->GetRank())
			{
				Card* card = cards[i];
				cards[i] = cards[x];
				cards[x] = card;
			}
		}
	}
}

void Card::SortCards(std::vector<Card*>& cards)
{
	// Create a map of <[suit], [vector of cards]> instead of 4 different vectors for each suit
	std::map<std::string, std::vector<Card*>> sortedCardsMap = {
		{"Clubs", {}}, {"Diamonds", {}}, {"Hearts", {}}, {"Spades", {}}
	};
	// Loop through all cards, adding them to the assigned suit mapped vector
	for (Card* card : cards)
		sortedCardsMap[card->GetSuit()].push_back(card);
	// Loop through each suit mapped vector and sort the vector by rank
	for (const std::string& cardSuit : CardSuits)
		SortCardsByRank(sortedCardsMap[cardSuit]);
	// Add all the vectors together, looping through each suit map and inserting them into the cards vector
	cards.clear();
	for (const std::string& cardSuit : CardSuits)
		cards.insert(std::end(cards), std::begin(sortedCardsMap[cardSuit]), std::end(sortedCardsMap[cardSuit]));
}

void Card::PrintCards(const std::vector<Card*>& cards, const bool includeCardIndex, const int cardIndexOffset, Card* cardToMatch,
	const bool animated, const int animatedDelayBetweenCharacters)
{
	for (int i = 0; i < cards.size(); ++i)
	{
		Card* card = cards.at(i);
		if (card == nullptr)
			continue;
		std::string cardOutput = (includeCardIndex ? std::string("[" + std::to_string(i + cardIndexOffset) + "] ") : "")
			+ card->ToString();
		// If there are more cards to output, add a comma and/or a space to the end of this card's output text.
		if (i != cards.size() - 1)
			cardOutput += ", ";
		if (cardToMatch == nullptr) // If there is no card to match, output the card as normal
		{
			if (animated)
				Utils::Console::PrintAnimated(cardOutput, Colors::White, false, animatedDelayBetweenCharacters);
			else
				Utils::Console::PrintColoredText(cardOutput);
		}
		else // If there is a card to match, output the card text red or green, depending on if they match or not
		{
			const Color color = card->DoesCardMatch(cardToMatch) ? Colors::Green : Colors::Red;
			if (animated)
				Utils::Console::PrintAnimated(cardOutput, color, false, animatedDelayBetweenCharacters);
			else
				Utils::Console::PrintColoredText(cardOutput, color);
		}
	}
	std::cout << "\n";
}
