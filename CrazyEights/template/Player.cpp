#include "Player.h"

#include "../src/Utils/Utils.h"
#include "../src/Round.h"
#include "Deck.h"
#include "Card.h"
#include "../src/Utils/Input.h"
#include "../src/Structs/Color.h"

Player::Player()
{
	this->name = "Unamed Player";
	this->hand = {};
	this->score = 0;
	this->playerColor = Colors::White;
}

Player::Player(const std::string& playerName, const Color color)
{
	this->name = playerName;
	this->hand = {};
	this->score = 0;
	this->playerColor = color;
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
	return this->name;
}

void Player::SetName(const std::string& new_name)
{
	this->name = new_name;
}

int Player::GetHandSize() const
{
	return static_cast<int>(this->hand.size());
}

std::vector<Card*> Player::GetHand()
{
	return this->hand;
}

void Player::ClearHand()
{
	// Reverse loop through the player's hand, as it's faster than using a normal for loop (i think) because removing
	// things from a vector causes it to get updated and move items up or down.
	for (int i = GetHandSize() - 1; i >= 0; --i)
	{
		const Card* card = GetCard(i); // Get the card, which also removes it from the hand vector
		delete card;
	}
	this->hand.clear();
}

bool Player::IsEmpty() const
{
	return this->hand.empty();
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
	return this->hand[index];
}

Card* Player::GetCard(const int index)
{
	//Temporary variable must be created to return object after deleting card from vector.
	Card* card = this->hand[index];
	RemoveCard(index);
	return card;
}

void Player::AddCard(Card* new_card)
{
	this->hand.push_back(new_card);
	for (const std::function<void(Card*)>& onCardAddedFunc : OnCardAddedSignals)
		onCardAddedFunc(new_card);
	OnCardAdded(new_card);
}

void Player::RemoveCard(const int index)
{
	Card* card = this->hand[index];
	this->hand.erase(this->hand.begin() + index);
	for (const std::function<void(Card*)>& onCardRemovedFunc : OnCardRemovedSignals)
		onCardRemovedFunc(card);
}

bool Player::RemoveCard(const Card* cardToRemove)
{
	for (int i = 0; i < this->hand.size(); i++)
	{
		Card* card = this->hand[i];
		if (card == cardToRemove)
		{
			RemoveCard(i);
			return true;
		}
	}
	return false;
}

int Player::FindCard(const int rank) const
{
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

int Player::FindCard(const std::string &suit) const
{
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

int Player::FindCard(const int rank, const std::string &suit) const
{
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
	for (int i = 0; i < GetHandSize(); i++)
	{
		Card* card = PeekCard(i);
		if (card == cardToFind)
			return true;
	}
	return -1;
}

std::vector<Card*> Player::GetMatchableCards(Card* otherCard) const
{
	std::vector<Card*> matchableCards = {};
	for (Card* card : this->hand)
	{
		if (card->DoesCardMatch(otherCard))
			matchableCards.push_back(card);
	}
	return matchableCards;
}

bool Player::CanPlayerMatchCard(Card* otherCard) const
{
	for (const Card* card : this->hand)
	{
		if (card->DoesCardMatch(otherCard))
			return true;
	}
	return false;
}

void Player::ChangeScoreBy(const int toAdd)
{
	this->score += toAdd;
}

void Player::SetScore(const int newScore)
{
	this->score = newScore;
}

int Player::GetScore() const
{
	return this->score;
}

int Player::SumHand() const {
	int total = 0;
	for (const Card* c : this->hand)
		total += c->GetRank();
	return total;
}

PlayerTurn Player::AskPlayerForTurn(Card* topCard)
{
	const bool canPlayerMatchCard = CanPlayerMatchCard(topCard);
	const std::string askMessage = "What would you like to do? Draw [1], Place [" + std::string(canPlayerMatchCard ? "2]" : "No matching cards]") + ": ";
	const int playerTurnInput = Utils::Input::AskUserForInput(askMessage, 1, canPlayerMatchCard ? 2 : 1);
	return static_cast<PlayerTurn>(playerTurnInput - 1); // We - 1 from it because the user input option starts at 1 (better for user)
}

PlayerTurnResult Player::HandlePlayerTurn(Round* round)
{
	PlayerTurnResult turnResult = PlayerTurnResult::PASS;
	// Ask player for their turn
	switch (AskPlayerForTurn(round->GetDiscardPile()->PeekTopCard()))
	{
		case PlayerTurn::DRAW:
		{
			// Draw card(s) until a matching card is drawn
			Card* drawnCard = nullptr;
			Card* topCard = round->GetDiscardPile()->GetTopCard();
			while (drawnCard == nullptr || !drawnCard->DoesCardMatch(topCard))
			{
				// If the draw deck is empty, refill it using the discard pile
				if (round->GetCardDeck()->IsEmpty())
					round->RefillDeck();
				drawnCard = round->GetCardDeck()->GetTopCard();
				if (drawnCard == nullptr)
					continue;
				AddCard(drawnCard);
				std::cout << "Drew card: ";
				Utils::Console::PrintColoredText(drawnCard->ToString(), drawnCard->DoesCardMatch(topCard) ?
					Colors::Green : Colors::Red);
				std::cout << "\n";
				Utils::SleepForMs(300);
			}
			// Give player option to place or keep(?) card
			const int playerOption = Utils::Input::AskUserForInput("What would you like to do with the drawn card? "
									   "([1] Keep, [2] Place): ", 1, 2);
			if (playerOption == 1) // Keep drawn card
				std::cout << "Keeping card, "; // no \n, adds the "ending turn" line to it
			else if (playerOption == 2) // Place drawn card
				// Take and place card onto discard pile. Will check if player wins and handle the type of card
				HandlePlacingCard(round, drawnCard);
			break;
		}
		case PlayerTurn::PLACE:
		{
			while (true)
			{
				const int cardToPlaceIndex = Utils::Input::AskUserForInput("What card would you like to place?: ",
				1,GetHandSize());
				// Get the card index to remove. -1 off the index, as the player's hand output is offset with the same value
				Card* cardToPlace = PeekCard(cardToPlaceIndex - 1);
				// Check if the player can place the card
				if (!cardToPlace->DoesCardMatch(round->GetDiscardPile()->PeekTopCard())) // Card does not match the top card
					std::cout << "You cannot place this card, it does not match the top card!\n";
				else // Card does match the top card, selected card can be placed
				{
					// Take and place card onto discard pile. Will check if player wins and handle the type of card
					PlayerPlaceCardResult placeCardResult = HandlePlacingCard(round, cardToPlace);
					if (placeCardResult == PlayerPlaceCardResult::PLACED)
						turnResult = PlayerTurnResult::PASS;
					else if (placeCardResult == PlayerPlaceCardResult::WON)
						turnResult = PlayerTurnResult::WIN;
					break;
				}
			}
			break;
		}
	default:
		break;
	}

	return turnResult;
}

PlayerPlaceCardResult Player::HandlePlacingCard(Round* round, Card* card)
{
	// Take and place card onto discard pile
	if (!round->DiscardCard(this, card))
	{
		std::cout << "[ERROR] Failed to discard card";
		if (card != nullptr)
			std::cout << ": " << card->ToString();
		std::cout << "!\n";
		return PlayerPlaceCardResult::FAILED;
	}
	// Check if player's hand is empty (they win!)
	if (GetHandSize() == 0)
	{
		round->UpdateRoundState(RoundState::FINISHED); // Exit game while loop
		round->OnRoundFinished(this); // This player won!
		return PlayerPlaceCardResult::WON;
	}
	// Check if the card placed was an 8. If so, give the player the option to pick a suit
	if (card->GetRank() == 8)
	{
		// Offset option/index by 1 so user doesn't have to press 0
		const int newSuitOption = Utils::Input::AskUserForInput("An eight was played! Pick the next suit ([1] Clubs, "
											 "[2] Diamonds, [3] Hearts, [4] Spades): ", 1, 4);
		card->SetSuit(Card::GetCardSuitFromOption(newSuitOption - 1));
		std::cout << "Suit picked: " << card->GetSuit() << "\n";
	}
	return PlayerPlaceCardResult::PLACED;
}

void Player::OutputHand(const bool includeCardIndex, const int cardIndexOffset, Card* cardToMatch) const
{
	//Iterate through each card in hand and output toString for each one
	/*for (Card* c : this->hand)
		std::cout << c->ToString() << std::endl;*/
	Card::PrintCards(this->hand, includeCardIndex, cardIndexOffset, cardToMatch);
}

void Player::OutputPlayerTurnTitle()
{
	//Utils::Console::PrintTitle(player->GetName() + "'s turn", '-');
	Utils::Console::PrintSplitter('-', 80);
	const std::string title = GetName() + "'s turn";
	const int centerSpaces = (80 - static_cast<int>(title.size())) / 2;
	std::cout << std::string(centerSpaces, ' ');
	Utils::Console::PrintColoredText(GetName(), GetPlayerColor(), false);
	std::cout << "'s turn\n";
	Utils::Console::PrintSplitter('-', 80);
}

void Player::OnCardAdded(Card* card)
{

}

void Player::OnCardRemoved(Card* card)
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
	// Flip sorted list of players to sort them from first to last place
	std::reverse(players.begin(), players.end());
	return players;
}