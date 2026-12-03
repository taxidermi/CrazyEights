#include "Bot.h"

#include "Round.h"
#include "../template/Card.h"
#include "../template/Deck.h"
#include "Utils/Console.h"
#include "Utils/Utils.h"
#include "Utils/Math.h"

const std::string Bot::BotNames[30] =
{
    "Jerry", "Fred", "John", "Bob", "Matt", "Tyler", "Joe", "Mark", "Mike", "Jason", "Kyle",
    "Avery", "August", "Frankie", "Cameron", "Kat", "Jack", "Toby", "Oscar", "Ace",
    "Chloe", "Joan", "Gracie", "Carol", "Tracey", "Barbra", "Susan", "Anne", "Abby", "Nicole"
};

PlayerTurnAction Bot::AskPlayerForTurn(Card* topCard)
{
    // If the bot can match the top card, they will place, otherwise they will draw
    const bool canPlayerMatchCard = CanPlayerMatchCard(topCard);
    // Output a "What would you like to do?" message, to fake user input
    Utils::Console::PrintAnimated(GetPlayerAskTurnMessage(canPlayerMatchCard),Colors::White, false, 15);
    Utils::SleepForMs(400);
    Utils::Console::PrintColoredLine(canPlayerMatchCard ? '2' : '1', Colors::White);
    Utils::SleepForMs(150);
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
            Card* drawnCard = round->HandleDrawingCards(this);
            if (drawnCard == nullptr)
                return PlayerTurnResult::PASS;
            // Once bot draws card, get them to place it. Output a fake user input message
            Utils::Console::PrintAnimated("What would you like to do with the drawn card? [1] Keep, [2] Place: ",
                Colors::White, false, 15);
            Utils::SleepForMs(400);
            Utils::Console::PrintColoredLine('2', Colors::White);
            Utils::SleepForMs(150);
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
            {
                cardToPlace = PeekCard(eightCardIndex);
            }
            else // Otherwise, get the matching cards from the bot's hand and pick a random one to place
            {
                // Pick a random matchable card to output
                const std::vector<Card*> matchableCards = GetMatchableCards(round->GetDiscardPile()->PeekTopCard());
                const int cardToPlaceIndex = Utils::Math::RandRange(0, static_cast<int>(matchableCards.size()) - 1);
                cardToPlace = matchableCards[cardToPlaceIndex];
            }
            // Output a "fake" ask user input message to the console
            Utils::Console::PrintAnimated("What card would you like to place? (1-" +
                std::to_string(GetHandSize()) + "): ", Colors::White, false, 15);
            Utils::SleepForMs(400);
            Utils::Console::PrintColoredLine(std::to_string(GetCardIndex(cardToPlace) + 1), Colors::White);
            Utils::SleepForMs(150);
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
        std::string errorMessage = "[ERROR] Failed to discard card";
        if (card != nullptr)
            errorMessage += ": " + card->ToString();
        errorMessage += '!';
        Utils::Console::PrintColoredLine(errorMessage, Colors::Red);
        return PlayerPlaceCardResult::FAILED;
    }
    // Check if bot's hand is empty (they win!)
    if (GetHandSize() == 0)
        return PlayerPlaceCardResult::WON;
    // Check if the card placed was an 8. If so, give the bot the option to pick a suit
    if (card->GetRank() == 8)
        HandlePlacingEight(card);
    return PlayerPlaceCardResult::PLACED;
}

void Bot::HandlePlacingEight(Card* card)
{
    // Output the suits that the player can pick
    Utils::Console::PrintAnimated("An eight was played! Pick the next suit ", Colors::White,
        false, 15);
    for (int i = 0; i < Card::CardSuits->length() - 1; i++)
    {
        const std::string cardSuit = Card::CardSuits[i];
        // Green if the player has a card of this suit in their hand, red if they do not
        const Color suitColor = FindCard(cardSuit) != -1 ? Colors::Green : Colors::Orange; // + 1 as user input starts at 1, not 0
        Utils::Console::PrintAnimated('[' + std::to_string(i + 1) + "] " + cardSuit + ' ', suitColor,
            false, 15);
    }
    // Pick a random card in the bot's hand and use that as the next suit
    const std::string newSuitOption = PeekCard(Utils::Math::RandRange(0, GetHandSize() - 1))->GetSuit();
    Utils::SleepForMs(250);
    card->SetSuit(newSuitOption);
    Utils::Console::PrintAnimated(": " + std::to_string(Card::GetCardSuitIndexFromOption(newSuitOption)));
    Utils::Console::PrintAnimated("Suit picked: " + card->GetSuit(), Colors::White, true, 15);
}
