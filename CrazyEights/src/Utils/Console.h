#pragma once
#include <iostream>
#include <string>
#include <vector>

#include "Utils.h"
#include "../Structs/Color.h"

/**
 * Utility functions for the console. Includes clearing the terminal output, outputting cool titles/headers and
 * printing colored and/or animated text/lines.
 */
namespace Utils::Console
{
	/** Clear the console/terminal/screen. Supports multiple platforms (Windows and Linux/Unix terminals)*/
	static void Clear()
	{
#ifdef _WIN32
		system("cls");
#endif
#ifdef __unix__
		system("clear");
#endif
	}

	/**
	 * Print out a colored line to the console.
	 * @param output What to output to the console.
	 * @param color The color to use.
	 * @see PrintColoredLine(const std::string& output), PrintColoredText()
	 */
	static void PrintColoredLine(const char output, const Color color = Colors::White)
	{
		std::cout << color.GetConsoleColorOutput() << output << "\033[0m\t\t\n";
	}

	/**
	 * Print out a colored line to the console.
	 * @param output What to output to the console.
	 * @param color The color to use.
	 * @see PrintColoredLine(const char output), PrintColoredText()
	 */
	static void PrintColoredLine(const std::string& output, const Color color = Colors::White)
	{
		std::cout << color.GetConsoleColorOutput() << output << "\033[0m\t\t\n";
	}

	/**
	 * Print out a single colored character to the console. Will not create a new line.
	 * @param output What character to output to the console.
	 * @param color The color to use.
	 * @param endSpace Should a space be added at the end?
	 * @see PrintColoredText(const std::string& output, const Color color, const bool endSpace), PrintColoredLine()
	 */
	static void PrintColoredText(const char output, const Color color = Colors::White, const bool endSpace = false)
	{
		std::cout << color.GetConsoleColorOutput() << output << "\033[0m";
		if (endSpace)
			std::cout << ' ';
	}

	/**
	 * Print out a colored message to the console. Will not create a new line, but can add a space to the end of the message.
	 * @param output What to output to the console.
	 * @param color The color to use.
	 * @param endSpace Should a space be added at the end?
	 * @see PrintColoredText(const char output, const Color color, const bool endSpace), PrintColoredLine()
	 */
	static void PrintColoredText(const std::string& output, const Color color = Colors::White, const bool endSpace = false)
	{
		std::cout << color.GetConsoleColorOutput() << output << "\033[0m";
		if (endSpace)
			std::cout << ' ';
	}

	/**
	 * Vector of colors to use for any "Colorful" output
	 * @see PrintColorfulLine(), PrintColorfulAnimated(), PrintColorfulTitle()
	 */
	static const std::vector<Color> ColorfulLineColors = {
		Colors::Red, Colors::Orange, Colors::Yellow, Colors::Lime, Colors::Green, Colors::Aqua, Colors::LightBlue,
		Colors::Blue, Colors::DeepBlue, Colors::Purple, Colors::HotPink, Colors::Pink
	};

	/**
	 * Print out a colorful line to the console. Will start a new line once finished.
	 * @param output The text to output.
	 * @param newLine Should a new line be started once the output is finished.
	 * @see PrintColorfulAnimated(), PrintColorfulTitle()
	 */
	static void PrintColorfulText(const std::string& output, const bool newLine = false)
	{
		int currentColorfulIndex = 0;
		// Loop through each character and output each one with a different color
		for (const char character : output)
		{
			if (character == ' ') // Don't output a colored character if it is a space
				std::cout << character;
			else
			{
				PrintColoredText(character, ColorfulLineColors[currentColorfulIndex]);
				if (currentColorfulIndex == ColorfulLineColors.size() - 1) // Reset back to 0 if at the end
					currentColorfulIndex = 0;
				else
					currentColorfulIndex++;
			}
		}
		if (newLine)
			std::cout << "\n";
	}

	/**
	 * Print a message to the console, character by character, by sleeping between each character.
	 * @param output The text to output. Note that any "\n"'s will not work.
	 * @param delayBetweenCharacters The milliseconds between each output.
	 * @param newLine Should a new line be started.
	 * @see PrintAnimated(const std::string& output, const Color color, const bool newLine, const int delayBetweenCharacters)
	 */
	static void PrintAnimated(const std::string& output, const bool newLine = false, const int delayBetweenCharacters = 25)
	{
		for (const char i : output)
		{
			std::cout << i;
			SleepForMs(delayBetweenCharacters);
		}
		if (newLine)
			std::cout << "\n";
	}

	/**
	 * Print a colored message to the console, character by character, by sleeping between each character.
	 * @param output The text to output. Note that any "\n" will not work.
	 * @param color The text color
	 * @param delayBetweenCharacters The milliseconds between each output.
	 * @param newLine Should a new line be started once the output is finished.
	 * @see PrintAnimated(const std::string& output, const bool newLine, const int delayBetweenCharacters)
	 */
	static void PrintAnimated(const std::string& output, const Color
		color, const bool newLine = false,
		const int delayBetweenCharacters = 25)
	{
		for (const char i : output)
		{
			PrintColoredText(i, color);
			SleepForMs(delayBetweenCharacters);
		}
		if (newLine)
			std::cout << "\n";
	}

	/**
	 * Print a colorful message to the console, character by character, by sleeping between each character.
	 * @param output The text to output. Note that any "\n" will not work.
	 * @param delayBetweenCharacters The milliseconds between each output.
	 * @param newLine Should a new line be started once the output is finished.
	 */
	static void PrintColorfulAnimated(const std::string& output, const bool newLine = false, const int delayBetweenCharacters = 25)
	{
		int currentColorfulIndex = 0;
		// Loop through each character of the string
		for (const char character : output)
		{
			if (character == ' ') // Don't output a colored character if it is a space
				std::cout << character;
			else
			{
				PrintColoredText(character, ColorfulLineColors[currentColorfulIndex]);
				if (currentColorfulIndex == ColorfulLineColors.size() - 1) // Reset back to 0 if at the end
					currentColorfulIndex = 0;
				else
					currentColorfulIndex++;
			}
			SleepForMs(delayBetweenCharacters);
		}
		if (newLine)
			std::cout << "\n";
	}

	/**
	 * Print a splitter line using the splitter param and making it as long as the splitterLength param.
	 * @param splitter The splitter character
	 * @param splitterLength How many '-' to print
	 * @see PrintSplitter(const char splitter, const Color color, const int splitterLength)
	 */
	static void PrintSplitter(const char splitter = '=', const int splitterLength = 80)
	{
		std::string splitterOutput;
		for (int i = 0; i < splitterLength; ++i)
			splitterOutput += splitter;
		std::cout << splitterOutput << "\n";
	}

	/**
	 * Print a colored splitter line using the splitter param and making it as long as the splitterLength param.
	 * @param splitter The splitter character
	 * @param color The color of the splitter
	 * @param splitterLength How many '-' to print
	 * @see PrintSplitter(const char splitter, const int splitterLength)
	 */
	static void PrintSplitter(const char splitter = '=', const Color color = Colors::White, const int splitterLength = 80)
	{
		std::string splitterOutput;
		for (int i = 0; i < splitterLength; ++i)
			splitterOutput += splitter;
		PrintColoredLine(splitterOutput, color);
	}

	/**
	 * Print a title line, with a splitter above and below.
	 * @param title The title to print, centered with the splitters
	 * @param splitter The splitter character
	 * @param splitterLength The length of the splitter
	 * @see PrintTitle(const std::string& title, const Color splitterColor, const Color titleColor, const char splitter,
	 * const int splitterLength)
	 */
	static void PrintTitle(const std::string& title, const char splitter = '=', const int splitterLength = 80)
	{
		PrintSplitter(splitter, splitterLength);
		const int centerSpaces = (splitterLength - static_cast<int>(title.size())) / 2;
		std::cout << std::string(centerSpaces, ' ');
		std::cout << title << "\n";
		PrintSplitter(splitter, splitterLength);
	}

	/**
	 * Print a colored title line, with a splitter above and below.
	 * @param title The title to print, centered with the splitters
	 * @param splitterColor The color of the splitter
	 * @param titleColor The color of the title
	 * @param splitter The splitter character
	 * @param splitterLength The length of the splitter
	 * @see PrintTitle(const std::string& title, const char splitter, const int splitterLength)
	 */
	static void PrintTitle(const std::string& title, const Color splitterColor, const Color titleColor,
		const char splitter = '=', const int splitterLength = 80)
	{
		PrintSplitter(splitter, splitterColor, splitterLength);
		const int centerSpaces = (splitterLength - static_cast<int>(title.size())) / 2;
		std::cout << std::string(centerSpaces, ' ');
		PrintColoredLine(title, titleColor);
		PrintSplitter(splitter, splitterColor, splitterLength);
	}

	/**
	 * Print a colorful title line, with a splitter above and below.
	 * @param title The title to print, centered with the splitters
	 * @param splitter The splitter character
	 * @param splitterColor The splitter color
	 * @param splitterLength The length of the splitter
	 * @see PrintTitle()
	 */
	static void PrintColorfulTitle(const std::string& title, const Color splitterColor, const char splitter = '=',
		const int splitterLength = 80)
	{
		PrintSplitter(splitter, splitterColor, splitterLength);
		const int centerSpaces = (splitterLength - static_cast<int>(title.size())) / 2;
		std::cout << std::string(centerSpaces, ' ');
		PrintColorfulText(title, true);
		PrintSplitter(splitter, splitterColor, splitterLength);
	}
}