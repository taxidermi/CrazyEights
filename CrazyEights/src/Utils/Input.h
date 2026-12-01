#pragma once
#include <iostream>
#include <string>

#include "Console.h"

/**
 * Utility functions for handling user input through the terminal.
 */
namespace Utils::Input
{
    /** Wait for the user to enter any kind of input. */
    static void WaitForUserInput()
    {
        std::cin.ignore();
        std::cin.clear();
        std::cin.get();
    }

    /**
     * Ask the user for input. Outputs a message before receiving input.
     * @tparam T The type of value to return.
     * @param askMessage What message to output before receiving input.
     * @param animated Should the outputted message be animated.
     * @param animatedDelayBetweenCharacters The animated delay between each outputted character.
     * @return The value that the user inputted, of type "T".
     * @see AskUserForInput(const std::string &askMessage, const int min, const int max, const bool animated,
        const int animatedDelayBetweenCharacters)
     */
    template <typename T>
    static T AskUserForInput(const std::string& askMessage, const bool animated = false,
        const int animatedDelayBetweenCharacters = 25)
    {
        T userInput{};
        if (animated)
            Console::PrintAnimated(askMessage, Colors::White, false, animatedDelayBetweenCharacters);
        else
            Console::PrintColoredText(askMessage, Colors::White);
        std::cin.clear();
        while (!(std::cin >> userInput)) {
            std::cin.clear(); // Clear error flags
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n'); // Ignore bad input
            Console::PrintColoredText("Invalid input! " + askMessage, Colors::White);
        }
        return userInput;
    }

    /**
     * Ask the user to input a number. Outputs a message before receiving input. Only allows numbers between the
     * min and max parameter.
     * @param askMessage What message to output before receiving input.
     * @param min The minimum number allowed to enter.
     * @param max The maximum number allowed to enter.
     * @param animated Should the outputted message be animated.
     * @param animatedDelayBetweenCharacters The animated delay between each outputted character.
     * @return The number that the user inputted.
     */
    static int AskUserForInput(const std::string& askMessage, const int min, const int max, const bool animated = false,
        const int animatedDelayBetweenCharacters = 25)
    {
        int userInput;
        if (animated)
            Console::PrintAnimated(askMessage, Colors::White, false, animatedDelayBetweenCharacters);
        else
            Console::PrintColoredText(askMessage, Colors::White);
        std::cin.clear();
        while (!(std::cin >> userInput) || userInput < min || userInput > max) {
            std::cin.clear(); // Clear error flags
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Ignore bad input
            Console::PrintColoredText("Invalid input! " + askMessage, Colors::White);
        }

        return userInput;
    }
}