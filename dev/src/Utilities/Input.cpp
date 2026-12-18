#include "Input.h"
#include <cctype>
#include <stdexcept>
#include <cstddef>

int GetMenuChoice(int minInput, int maxInput) {
	//this method is distinct from the char input both because I'm returning an integer and the valid inputs will be variable based on things like
	//the number of quests they have accepted

	std::string userInput;

	bool invalidUserInput = true;
	int result = 0;

	while (invalidUserInput) {
		try {
			std::getline(std::cin, userInput);
			std::size_t processedCharacters = 0;

			result = std::stoi(userInput, &processedCharacters);

			if (processedCharacters != userInput.length()) {
				throw std::invalid_argument("Invalid input");
			}

			if (result < minInput || result > maxInput) {
				throw std::out_of_range("You've entered an input that is out of the accepted range.");
			}
			invalidUserInput = false;
		}
		catch (...) {
			std::cout << " Enter a number between " << minInput << " and " << maxInput << std::endl;
		}
	}
	return result;

}

char GetCharacterInput(const std::string& validInput) {
	//this will ensure that the user input gathered inside of this function matches one of the characters in the validInput
	//this way I can just pass what SHOULD be input, if it does not, I can throw an exception.

	std::string userCharInput;
	bool invalidUserInput = true;
	char result = '\0';
	while (invalidUserInput) {
		try {
			std::getline(std::cin, userCharInput);
			if (userCharInput.size() != 1) {
				throw std::invalid_argument("Please Enter 1 Character");
			}

			result = std::tolower((unsigned char)userCharInput[0]);
			bool validInputBool = false;

			for (auto& validInputChar : validInput) {
				if (result == (unsigned char)validInputChar) {
					validInputBool = true;
				}
			}

			if (!validInputBool) {
				throw std::invalid_argument("Invalid input.");
			}
			invalidUserInput = false;
		}
		catch (const std::invalid_argument& error) {
			std::cout << error.what() << " Here are your valid options: " << validInput << std::endl;
		}
	}
	return result;

}