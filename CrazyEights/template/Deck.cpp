#include "Deck.h"

#include <algorithm>
#include <random>
#include <iostream>

#include "Card.h"

Deck::Deck(const bool fillDeck, const int fillDeckTimes)
{
	deckVector = {};
	if (fillDeck)
		FillDeck(fillDeckTimes);
}

Deck::~Deck()
{
	Clear();
}

int Deck::GetSize() const
{
	return static_cast<int>(deckVector.size());
}

bool Deck::IsEmpty() const
{
	return deckVector.empty();
}

void Deck::Shuffle()
{
	std::random_device rd;
	std::mt19937 g(rd());
	std::ranges::shuffle(deckVector, g);
}

void Deck::Clear()
{
	// Delete every pointer first (no dangling pointers or memory leaks), then clear the deck.
	// Reverse for loop instead of a normal one because updating a vector causes it to shift everything up/down, a
	// reverse loop just removes the last element each time, no updates needed to the other elements
	for (int i = static_cast<int>(deckVector.size()) - 1; i > 0; i--)
	{
		delete deckVector[i];
	}
	deckVector.clear();
}

void Deck::FillDeck(const int times)
{
	// Loop x amount of times, creating a deck of cards each time
	for (int x = 0; x < times; x++)
	{
		// For each suit, add the corresponding ranks
		for (const std::string& suit : Card::CardSuits)
		{
			for (int i = 1; i < 14; i++)
				deckVector.push_back(new Card(i, suit));
		}
	}
}

void Deck::AddCard(Card* newCard)
{
	if (newCard == nullptr)
		return;
	deckVector.push_back(newCard);
	// Emit "OnCardAdded" signal
	for (int i = static_cast<int>(OnCardAddedSignals.size()) - 1; i > 0; i--)
	{
		const std::function<void(Card*)>& onCardAddedFunc = OnCardAddedSignals[i];
		if (onCardAddedFunc == nullptr)
		{
			OnCardAddedSignals.erase(OnCardAddedSignals.begin() + i);
			continue;
		}
		onCardAddedFunc(newCard);
	}
}

Card* Deck::PeekCard(const int index) const
{
	if (index < 0 || index > deckVector.size() - 1)
		return nullptr;
	return deckVector[index];
}

Card* Deck::PeekTopCard() const
{
	const int cardIndex = GetSize() - 1;
	return PeekCard(cardIndex);
}

Card* Deck::GetCard(const int index)
{
	if (index < 0 || index > deckVector.size() - 1)
		return nullptr;
	// Temporary variable must be created to return object after deleting card from vector.
	Card* card = deckVector[index];
	RemoveCard(index);
	return card;
}

Card* Deck::GetTopCard()
{
	const int cardIndex = GetSize() - 1;
	return GetCard(cardIndex);
}

void Deck::RemoveCard(const int index)
{
	if (index < 0 || index > deckVector.size() - 1)
		return;
	Card* removedCard = deckVector[index];
	deckVector.erase(deckVector.begin() + index);
	// Emit "OnCardRemoved" signal
	for (int i = static_cast<int>(OnCardRemovedSignals.size()) - 1; i > 0; i--)
	{
		const std::function<void(Card*)>& onCardRemovedFunc = OnCardRemovedSignals[i];
		if (onCardRemovedFunc == nullptr)
		{
			OnCardRemovedSignals.erase(OnCardRemovedSignals.begin() + i);
			continue;
		}
		onCardRemovedFunc(removedCard);
	}
}