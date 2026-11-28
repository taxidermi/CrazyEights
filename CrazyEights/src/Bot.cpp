#include "Bot.h"

#include <iostream>

#include "Round.h"
#include "../template/Card.h"
#include "../template/Deck.h"
#include "Utils/Utils.h"
#include "Utils/Console.h"
#include "Utils/Math.h"

PlayerTurnAction Bot::AskPlayerForTurn(Card* topCard)
{
    // If the bot can match the top card, they will place, otherwise they will draw
    const bool canPlayerMatchCard = CanPlayerMatchCard(topCard);
    // Output a "What would you like to do?" message, to fake user input
    std::cout << "What would you like to do? Draw [1], Place [" << (canPlayerMatchCard ? "2]" : "No matching cards]")
        << ": " << (canPlayerMatchCard ? '2' : '1') << "\n";
    if (canPlayerMatchCard)
        return PlayerTurnAction::PLACE;
    return PlayerTurnAction::DRAW;
}

PlayerTurnResult Bot::HandlePlayerTurn(Round* round)
{
    // Figure out what turn the bot should perform
    switch (AskPlayerForTurn(round->GetDiscardPile()->PeekTopCard()))
    {
        case PlayerTurnAction::DRAW:
        {
            // Draw card(s) until a matching card is drawn
			Card* drawnCard = nullptr;
			Card* topCard = round->GetDiscardPile()->GetTopCard();
			while (drawnCard == nullptr || !drawnCard->DoesCardMatch(topCard))
			{
				// If the draw deck is empty, refill it using the discard pile
				if (round->GetCardDeck()->IsEmpty())
					round->RefillDeck();
				// Take a card from the top of the card deck, add it to the player's hand and output it
				drawnCard = round->GetCardDeck()->GetTopCard();
				if (drawnCard == nullptr)
					continue;
				AddCard(drawnCard);
				std::cout << "Drew card: ";
				Utils::Console::PrintColoredText(drawnCard->ToString(), drawnCard->DoesCardMatch(topCard) ?
					Colors::Green : Colors::Red); // Green if the drawn card matches the top card, red if not
				std::cout << "\n";
				Utils::SleepForMs(300); // Small delay between each draw to make it look nicer
			}
            // Once bot draws card, get them to place it. Output a fake user input message
            std::cout << "What would you like to do with the drawn card? [1] Keep, [2] Place: 2\n";
            // Take and place card onto discard pile. Will check if bot wins and handle the type of card
            if (HandlePlacingCard(round, drawnCard) == PlayerPlaceCardResult::WON)
                return PlayerTurnResult::WIN;
            return PlayerTurnResult::PASS;
        }
        case PlayerTurnAction::PLACE:
        {
            Card* cardToPlace = nullptr;
            // See if the bot has an 8 to place
            const int eightCardIndex = FindCard(8);
            if (eightCardIndex != -1)
                cardToPlace = PeekCard(eightCardIndex);
            else // Otherwise, get the matching cards and pick a random one to place
            {
                // Pick a random matchable card to output
                const std::vector<Card*> matchableCards = GetMatchableCards(round->GetDiscardPile()->PeekTopCard());
                const int cardToPlaceIndex = Utils::Math::RandRange(0, static_cast<int>(matchableCards.size()) - 1);
                cardToPlace = matchableCards[cardToPlaceIndex];
                // Output a "fake" ask user input message to the console
                std::cout << "What card would you like to place?: " << GetCardIndex(cardToPlace) + 1 << "\n";
            }
            // Take and place card onto discard pile. Will check if the bot wins and handle the type of card
            if (HandlePlacingCard(round, cardToPlace) == PlayerPlaceCardResult::WON)
                return PlayerTurnResult::WIN;
            return PlayerTurnResult::PASS; // PASS if they placed a card
        }
        default:
            return PlayerTurnResult::PASS;
    }
}

PlayerPlaceCardResult Bot::HandlePlacingCard(Round* round, Card* card)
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
    // Check if bot's hand is empty (they win!)
    if (GetHandSize() == 0)
        return PlayerPlaceCardResult::WON;
    // Check if the card placed was an 8. If so, give the bot the option to pick a suit
    if (card->GetRank() == 8)
    {
        const int newSuitOption = Utils::Math::RandRange(0, 3);
        std::cout << "An eight was played! Pick the next suit ([1] Clubs, [2] Diamonds, [3] Hearts, [4] Spades): ";
        Utils::SleepForMs(250);
        std::cout << newSuitOption << "\n";
        card->SetSuit(Card::GetCardSuitFromOption(newSuitOption));
        std::cout << "Suit picked: " << card->GetSuit() << "\n";
    }
    return PlayerPlaceCardResult::PLACED;
}
