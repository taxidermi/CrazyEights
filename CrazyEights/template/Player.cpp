#include "Player.h"

#include "Deck.h"
#include "Card.h"
#include "../src/Utils/Utils.h"
#include "../src/Round.h"
#include "../src/Utils/Input.h"
#include "../src/Structs/Color.h"

Player::Player()
{
	name = "Unnamed Player";
	hand = {};
	score = 0;
	playerColor = Colors::White;
}

Player::Player(const std::string& playerName, const Color color)
{
	name = playerName;
	hand = {};
	score = 0;
	playerColor = color;
}

Player::~Player()
{
	Cleanup();
}

void Player::Cleanup()
{
	ClearHand();
}

std::string Player::GetName()
{
	return name;
}

void Player::SetName(const std::string& newName)
{
	name = newName;
}

int Player::GetHandSize() const
{
	return static_cast<int>(hand.size());
}

std::vector<Card*> Player::GetHand()
{
	return hand;
}

void Player::ClearHand()
{
	// Reverse loop through the player's hand, as it's faster than using a normal for loop starting at the beginning,
	// because adding or removing things from a vector causes it to get updated and shift items up or down.
	for (int i = GetHandSize() - 1; i >= 0; --i)
		delete hand[i];
	hand.clear();
}

bool Player::IsEmpty() const
{
	return hand.empty();
}

void Player::SortHand()
{
	hand = Card::SortCards(hand);
}

Color Player::GetPlayerColor() const
{
	return playerColor;
}

void Player::SetPlayerColor(const Color newColor)
{
	playerColor = newColor;
}

Card* Player::PeekCard(const int index) const
{
	return hand[index];
}

Card* Player::GetCard(const int index)
{
	// Temporary variable must be created to return object after deleting card from vector.
	Card* card = hand[index];
	RemoveCard(index);
	return card;
}

void Player::AddCard(Card* newCard)
{
	hand.push_back(newCard);
	OnCardAdded(newCard);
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

bool Player::RemoveCard(const int index)
{
	if (index < 0 || index > GetHandSize() - 1)
		return false;
	Card* removedCard = hand[index]; // Store the card temporarily to then use it after erasing it
	hand.erase(hand.begin() + index);
	OnCardRemoved(removedCard);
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
	return true;
}

bool Player::RemoveCard(const Card* cardToRemove)
{
	// Loop through the player's hand to find the cardToRemove
	for (int i = 0; i < GetHandSize(); i++)
	{
		if (hand[i] == cardToRemove)
		{
			RemoveCard(i);
			return true;
		}
	}
	return false;
}

int Player::FindCard(const int rank) const
{
	// Loop through the player's hand and return the first card matching the given rank
	for (int i = 0; i < GetHandSize(); i++)
	{
		const Card* card = PeekCard(i);
		if (card == nullptr)
			continue;
		if (card->GetRank() == rank)
			return i;
	}
	return -1;
}

int Player::FindCard(const std::string& suit) const
{
	// Loop through the player's hand and return the first card matching the given suit
	for (int i = 0; i < GetHandSize(); i++)
	{
		Card* card = PeekCard(i);
		if (card == nullptr)
			continue;
		if (card->GetSuit() == suit)
			return i;
	}
	return -1;
}

int Player::FindCard(const int rank, const std::string& suit) const
{
	// Loop through the player's hand and return the first card matching the given rank and suit
	for (int i = 0; i < GetHandSize(); i++)
	{
		Card* card = PeekCard(i);
		if (card == nullptr)
			continue;
		if (card->GetRank() == rank && card->GetSuit() == suit)
			return i;
	}
	return -1;
}

int Player::GetCardIndex(const Card* cardToFind) const
{
	// Loop through the player's hand and return the index of cardToFind
	for (int i = 0; i < GetHandSize(); i++)
	{
		if (PeekCard(i) == cardToFind)
			return i;
	}
	return -1;
}

std::vector<Card*> Player::GetMatchableCards(Card* otherCard) const
{
	std::vector<Card*> matchableCards = {};
	// Loop through the player's hand and add all the matching cards to the vector
	for (Card* card : hand)
	{
		if (card->DoesCardMatch(otherCard))
			matchableCards.push_back(card);
	}
	return matchableCards;
}

bool Player::CanPlayerMatchCard(Card* otherCard) const
{
	// Loop through the player's hand to see if they have a card that can match the otherCard
	for (const Card* card : hand)
	{
		if (card->DoesCardMatch(otherCard))
			return true;
	}
	return false;
}

void Player::ChangeScoreBy(const int toAdd)
{
	score += toAdd;
}

void Player::SetScore(const int newScore)
{
	score = newScore;
}

int Player::GetScore() const
{
	return score;
}

int Player::SumHand() const {
	int total = 0;
	for (const Card* card : hand)
		total += card->GetRank();
	return total;
}

PlayerTurnAction Player::AskPlayerForTurn(Card* topCard)
{
	// Give the player their turn options and ask for input, checking if the player can place any cards
	const bool canPlayerMatchCard = CanPlayerMatchCard(topCard);
	const int playerTurnInput = Utils::Input::AskUserForInput(GetPlayerAskTurnMessage(canPlayerMatchCard),
		1, canPlayerMatchCard ? 2 : 1, true);
	return static_cast<PlayerTurnAction>(playerTurnInput - 1); // - 1, as the user input begins at 1
}

std::string Player::GetPlayerAskTurnMessage(const bool canPlayerMatchCard)
{
	return "What would you like to do? Draw [1], Place [" +
		std::string(canPlayerMatchCard ? "2]" : "No matching cards!]") + ": ";
}

PlayerTurnResult Player::HandlePlayerTurn(Round* round)
{
	// Ask player what they would like to do for their turn
	switch (AskPlayerForTurn(round->GetDiscardPile()->PeekTopCard()))
	{
		case PlayerTurnAction::DRAW:
		{
			// Draw card(s) until a matching card is drawn
			Card* drawnCard = round->HandleDrawingCards(this);
			if (drawnCard == nullptr)
				return PlayerTurnResult::PASS;
			// Give player option to place or keep (if they want to, not sure why you would) the drawn card
			const int playerOption = Utils::Input::AskUserForInput("What would you like to do with the drawn card? "
									   "[1] Keep, [2] Place: ", 1, 2, true);
			if (playerOption == 1) // Keep drawn card
				Utils::Console::PrintAnimated("Keeping card, ", Colors::White); // no \n, adds the "ending turn" line to it
			else if (playerOption == 2) // Place drawn card
			{
				// Take and place card onto discard pile. Will check if player wins and handle the type of card
				if (HandlePlacingCard(round, drawnCard) == PlayerPlaceCardResult::WON)
					return PlayerTurnResult::WIN;
			}
			return PlayerTurnResult::PASS; // PASS if the player kept or placed a card
		}
		case PlayerTurnAction::PLACE:
		{
			Card* cardToPlace = nullptr;
			while (true)
			{
				const int cardToPlaceIndex = Utils::Input::AskUserForInput("What card would you like to place? "
					"(1-" + std::to_string(GetHandSize()) + "): ",1,GetHandSize(), true);
				// Get the card index to remove. -1 off the index, as the user input begins at 1 and ends using the hand's size
				cardToPlace = PeekCard(cardToPlaceIndex - 1);
				// Check if the player can place the card (matches with the top card)
				if (!cardToPlace->DoesCardMatch(round->GetDiscardPile()->PeekTopCard()))
					Utils::Console::PrintAnimated("You cannot place this card, it does not match the top card!",
						Colors::LightRed, false, 15);
				else // Card does match the top card, selected card can be placed
					break;
			}
			// Take and place card onto discard pile. Will check if player wins and handle the type of card
			if (HandlePlacingCard(round, cardToPlace) == PlayerPlaceCardResult::WON)
				return PlayerTurnResult::WIN;
			return PlayerTurnResult::PASS; // PASS if they placed a card
		}
	default:
		return PlayerTurnResult::PASS;
	}
}

PlayerPlaceCardResult Player::HandlePlacingCard(Round* round, Card* card)
{
	// Take and place card onto discard pile
	if (!round->DiscardCard(this, card))
	{
		std::string errorMessage = "[ERROR] Failed to discard card";
		if (card != nullptr)
			errorMessage += ": " + card->ToString();
		errorMessage += '!';
		Utils::Console::PrintColoredLine(errorMessage, Colors::Red);
		return PlayerPlaceCardResult::FAILED;
	}
	// Check if player's hand is empty (they win!)
	if (GetHandSize() == 0)
		return PlayerPlaceCardResult::WON;
	// Check if the card placed was an 8. If so, give the player the option to pick a suit
	if (card->GetRank() == 8)
		HandlePlacingEight(card);
	return PlayerPlaceCardResult::PLACED;
}

void Player::HandlePlacingEight(Card* card)
{
	// Output the suits that the player can pick
	Utils::Console::PrintAnimated("An eight was played! Pick the next suit ", Colors::White);
	for (int i = 0; i < Card::CardSuits->length() - 1; i++)
	{
		const std::string cardSuit = Card::CardSuits[i];
		// Green if the player has a card of this suit in their hand, red if they do not
		const Color suitColor = FindCard(cardSuit) != -1 ? Colors::Green : Colors::Red; // + 1 as user input starts at 1, not 0
		Utils::Console::PrintAnimated('[' + std::to_string(i + 1) + "] " + cardSuit + ' ', suitColor);
	}
	const int newSuitOption = Utils::Input::AskUserForInput("", 1, 4);
	card->SetSuit(Card::GetCardSuitFromOption(newSuitOption - 1)); // - 1 as user input starts at 1, not 0
	Utils::Console::PrintAnimated("Suit picked: " + card->GetSuit(), Colors::White, true);
}

void Player::OutputHand(const bool includeCardIndex, const int cardIndexOffset, Card* cardToMatch, const bool animated,
                        const int animatedDelayBetweenCharacters) const
{
	// Iterate through each card in hand and output toString for each one
	/*for (Card* card : hand)
		std::cout << card->ToString() << std::endl;*/
	// Print the player's card in a clean format, also printing them in different colors
	// depending on if they match the cardToMatch
	Card::PrintCards(hand, includeCardIndex, cardIndexOffset, cardToMatch, animated, animatedDelayBetweenCharacters);
}

void Player::OutputPlayerTurnTitle()
{
	//Utils::Console::PrintTitle(player->GetName() + "'s turn", '-');
	Utils::Console::PrintSplitter('-', Colors::White, 80); // Top splitter
	const std::string title = GetName() + "'s turn";
	const int centerSpaces = (80 - static_cast<int>(title.size())) / 2;
	std::cout << std::string(centerSpaces, ' '); // Center middle text
	Utils::Console::PrintColoredText(GetName(), GetPlayerColor());
	Utils::Console::PrintColoredText("'s turn\n", Colors::White);
	Utils::Console::PrintSplitter('-', Colors::White, 80); // Bottom splitter
}

void Player::OnCardAdded(Card* addedCard)
{
}

void Player::OnCardRemoved(Card* removedCard)
{
}

std::vector<Player*> Player::SortPlayersByScore(std::vector<Player*> players)
{
	// Sort players from lowest to highest (bubble sort)
	for (int i = 0; i < players.size(); i++)
	{
		for (int j = i + 1; j < players.size(); j++)
		{
			if (players[i]->GetScore() > players[j]->GetScore())
			{
				Player* player = players[i];
				players[i] = players[j];
				players[j] = player;
			}
		}
	}
	// Flip sorted list of players to sort them from first place to last (highest score to lowest)
	std::reverse(players.begin(), players.end());
	return players;
}
