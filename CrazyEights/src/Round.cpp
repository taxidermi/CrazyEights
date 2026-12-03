#include "Round.h"

#include <utility>
#include <algorithm>
#include <random>

#include "../template/Player.h"
#include "../template/Deck.h"
#include "../template/Card.h"
#include "Utils/Utils.h"
#include "Utils/Console.h"
#include "Utils/Input.h"

Round::Round(std::vector<Player*> plrs)
{
	players = std::move(plrs);
	cardDeck = new Deck(); // Don't fill deck with cards. It gets filled in Round::Run()
	discardPile = new Deck(); // Leave discard deck empty
	UpdateRoundState(RoundState::WAITING);
}

void Round::Cleanup()
{
	// Delete and clear the deck piles
	if (cardDeck != nullptr)
	{
		delete cardDeck;
		cardDeck = nullptr;
	}
	if (discardPile != nullptr)
	{
		delete discardPile;
		discardPile = nullptr;
	}
	// Don't delete the players as they are also stored and reused in the 'Game'
	// class for the next round, just clean up their hands and clear this player's vector
	for (Player* player : players)
	{
		if (player != nullptr)
			player->Cleanup();
	}
	players.clear();
}

Deck* Round::GetCardDeck() const {
	return cardDeck;
}

Deck* Round::GetDiscardPile() const {
	return discardPile;
}

RoundState Round::GetCurrentRoundState() const {
	return currentRoundState;
}

void Round::SetCurrentRoundState(const RoundState newState)
{
	currentRoundState = newState;
}

RoundState Round::GetPreviousRoundState() const {
	return previousRoundState;
}

void Round::SetPreviousRoundState(const RoundState newState)
{
	previousRoundState = newState;
}

void Round::UpdateRoundState(const RoundState newState)
{
	SetPreviousRoundState(currentRoundState);
	SetCurrentRoundState(newState);
}

void Round::Run()
{
	Utils::Console::Clear();
	Utils::SleepForMs(500);
	Utils::Console::PrintTitle("STARTING ROUND", Colors::White, Colors::White, '=');
	UpdateRoundState(RoundState::STARTING);
	Utils::SleepForMs(500);
	// Set up the card decks
	if (!cardDeck->IsEmpty())
		cardDeck->Clear();
	if (!discardPile->IsEmpty())
		discardPile->Clear();
	// Ask how many decks to use. minCardDeckSize is set to 2 if there are more than 6 players so the deck doesn't become
	// empty because the players have all of them.
	const int minCardDeckSize = players.size() > 6 ? 2 : 1;
	const int cardDeckSize = Utils::Input::AskUserForInput("Please enter the number of card decks you want "
		"to play with (" + std::to_string(minCardDeckSize) + "-10): ", minCardDeckSize, 10, true);
	cardDeck->FillDeck(cardDeckSize);
	cardDeck->Shuffle();
	Utils::Console::PrintAnimated("Created card deck with ", Colors::White);
	Utils::Console::PrintAnimated(std::to_string(cardDeck->GetSize()), Colors::Green);
	Utils::Console::PrintAnimated(" cards!", Colors::White, true);
	// Setup players
	// Shuffle players array to randomize the order
	std::random_device rd;
	std::mt19937 g(rd());
	std::ranges::shuffle(players, g);
	// Add 5 cards to each player's hand
	for (Player* player : players)
	{
		for (int i = 0; i < 5; i++)
			player->AddCard(cardDeck->GetTopCard());
	}
	// Take the top card from the deck and place it in the discard pile
	discardPile->AddCard(cardDeck->GetTopCard());
	// Start playing the round
	Utils::SleepForMs(500);
	UpdateRoundState(RoundState::PLAYING);
	Utils::Console::PrintTitle("ROUND START", Colors::White, Colors::White, '=');
	Utils::SleepForMs(500);
	// Loop forever until the round state changes from PLAYING
	while (currentRoundState == RoundState::PLAYING)
	{
		// Loop through all players to let them perform their turn
		for (Player* player : players)
		{
			Utils::Console::Clear();
			// Check if the current round is finished before giving turn
			if (currentRoundState == RoundState::FINISHED)
				break;
			// Sort player's hand (suit then rank) before giving them their turn
			player->SortHand();
			// Output name, top card and the player's hand
			player->OutputPlayerTurnTitle();
			Utils::SleepForMs(500);
			Card* topCard = GetDiscardPile()->PeekTopCard(); // Print the top card so the player knows what card they need to match
			Utils::Console::PrintAnimated("Top card: ", Colors::White);
			Utils::Console::PrintAnimated(topCard->ToString(), Colors::Aqua, true);
			Utils::SleepForMs(400);
			Utils::Console::PrintAnimated("Your hand: ", Colors::White);
			Utils::SleepForMs(250);
			player->OutputHand(true, 1, topCard, true, 15);
			Utils::SleepForMs(250);
			// DEBUG: Check if player's name == dev, then they will automatically win (for debugging purposes)

			if (player->GetName() == "dev")
			{
				Utils::Console::PrintColoredLine("[DEBUG] 'dev' name detected! Auto winning...", Colors::Red);
				player->ClearHand();
				UpdateRoundState(RoundState::FINISHED); // Exit game while loop
				OnRoundFinished(player);
				break;
			}
#ifdef _DEBUG
			// Handle and perform player's turn. Asks the player what they want to do: place or draw.
			// If the player is a bot then it will do its own logic
			if (player->HandlePlayerTurn(this) == PlayerTurnResult::WIN) // This current player won!
			{
				UpdateRoundState(RoundState::FINISHED);
				OnRoundFinished(player); // Handle calculating up the score for the winning player
				break; // Break out of the player loop. RoundState will break out of the while loop.
			}
#endif
			// End of the player's turn
			Utils::SleepForMs(300);
			Utils::Console::PrintAnimated("End of ", Colors::White);
			Utils::Console::PrintAnimated(player->GetName(), player->GetPlayerColor());
			Utils::Console::PrintAnimated("'s turn", Colors::White, true);
			Utils::SleepForMs(500);
		}
	}
	// Round over, call Cleanup() and go back to Game::StartGame() to check if the game is over and/or give the
	// option to continue or go back to the menu
	Utils::Console::Clear();
	Cleanup();
}

void Round::OnRoundFinished(Player* winningPlayer) const {
	Utils::Console::PrintAnimated(winningPlayer->GetName(), winningPlayer->GetPlayerColor());
	Utils::Console::PrintAnimated(" wins the round! ", Colors::White, true);
	// Total up the score for the winning player
	int totalScore = 0;
	for (Player* player : players)
	{
		if (player == winningPlayer)
			continue;
		for (const Card* card : player->GetHand())
			totalScore += card->GetCardScore();
	}
	winningPlayer->SetScore(totalScore);
	Utils::SleepForMs(500);
	// Round (should) end, exiting out of the player and round loop, and then cleanup the round
	Utils::Console::PrintAnimated("Ending round...", Colors::White, true);
	Utils::SleepForMs(1000);
}

bool Round::DiscardCard(Player* player, Card* card) const {
	// Remove card from player's hand (via reference)
	if (card == nullptr || !player->RemoveCard(card))
	{
		std::cout << "[ERROR] Failed to place card!\n";
		return false;
	}
	// Place card on to the top of the discard pile
	discardPile->AddCard(card);
	Utils::Console::PrintAnimated("Placed card: " + card->ToString(), Colors::White, true);
	return true;
}

Card* Round::HandleDrawingCards(Player* player) const
{
	// Draw card(s) until a matching card is drawn
	Card* drawnCard = nullptr;
	Card* topCard = discardPile->PeekTopCard();
	while (drawnCard == nullptr || !drawnCard->DoesCardMatch(topCard))
	{
		// If the draw deck is empty, refill it using the discard pile
		if (cardDeck->IsEmpty())
			RefillDeck();
		if (cardDeck->IsEmpty()) // If the draw deck is still empty (no cards at all), the player cannot draw
		{
			Utils::Console::PrintColoredLine("There are no more cards to draw!", Colors::Red);
			return nullptr;
		}
		// Take a card from the top of the card deck, add it to the player's hand and output it
		drawnCard = cardDeck->GetTopCard();
		if (drawnCard == nullptr)
			continue;
		player->AddCard(drawnCard);
		Utils::Console::PrintAnimated("Drew card: ", Colors::White, false, 15);
		Utils::Console::PrintAnimated(drawnCard->ToString(), drawnCard->DoesCardMatch(topCard) ?
			Colors::Green : Colors::Red, true, 15); // Green if the drawn card matches the top card, red if not
		Utils::SleepForMs(150); // Small delay between each draw to make it look nicer
	}
	return drawnCard;
}

void Round::RefillDeck() const {
	// Store the current top card from the discard pile
	Card* currentTopCard = discardPile->GetTopCard();
	// Loop through the rest of the discard pile
	for (int i = 0; i < discardPile->GetSize(); i++)
	{
		// Get the top card each time and add it to the card deck
		Card* card = discardPile->GetTopCard();
		if (card == nullptr)
			continue;
		cardDeck->AddCard(card);
	}
	discardPile->Clear(); // Should be clear anyway, but just in case
	cardDeck->Shuffle(); // Reshuffle the deck
	Utils::Console::PrintColoredLine("Card deck ran out of cards! Reshuffled the card deck using the discard pile!",
		Colors::Orange);
	// Now that the discard pile is empty, add the current top card back
	discardPile->AddCard(currentTopCard);
}
