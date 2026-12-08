#pragma once
#include <string>
#include <sstream>
#include <vector>
#include <map>
#include <iostream>
#include <algorithm>
#include "../src/Classes/RaidPlan.h"
#include <exception>
#include <curl/curl.h>
#include "../src/API/TarkovAPI.h"
#include <filesystem>
#include "../src/API/TarkovDataParser.h"
#include "../src/Classes/Quest.h"
#include "Classes/PMC.h"

//function declarations in main
void ClearScreen();
void UserQuestProgression(PMC& activeProfile, std::vector<Quest> questVec); // this will have the user input which quests they've completed or not
void DisplayMainMenu();
int GetMenuChoice(int minInput, int maxInput);
char GetCharacterInput(const std::string& validInput);
void CompleteQuest(PMC& activeProfile, const std::string& questID);
void CompleteObjective();
void DisplayQuests(const PMC&);
void DisplayObjectives(const PMC& activeProfile, const std::string& questID);
void SelectRaidMap();


int main(){

	bool running = true;
	TarkovDataParser parser;
	parser.LoadData();
	std::vector<Quest> questVec = parser.GetQuests();
	std::map<std::string, std::string> maps = parser.GetMaps();
	std::vector<std::string> mapKeys;
	
	
	PMC activeProfile(1,"PMC",questVec);

	int userInput = 0;
	int userQuestSelect;
	int userObjectiveSelect;
	int userMapSelect;
	int counter;
	std::string selectedMapID = "";
	std::vector<Quest> selectedRaidQuests;
	Quest selectedQuest;


	while (running) {
		ClearScreen();
		DisplayMainMenu();
		userInput = GetMenuChoice(1,9);
		switch (userInput) {
		case 1:
			ClearScreen();
			UserQuestProgression(activeProfile, questVec);
			break;
		case 2:
			ClearScreen();
			std::cout << "Complete Quest" << std::endl;
			//load  active user's accepted quests
			std::cout << "Which Quest would you like to complete? 0 to cancel" << std::endl;
			//present the quests 
			DisplayQuests(activeProfile);

			userQuestSelect = GetMenuChoice(0, activeProfile.GetAcceptedIncompleteQuests().size()) - 1;

			if (userQuestSelect < 0 || userQuestSelect >= activeProfile.GetAcceptedIncompleteQuests().size()) {
				break;
			}
			selectedQuest = activeProfile.GetAcceptedIncompleteQuests()[userQuestSelect];

			CompleteQuest(activeProfile, selectedQuest.GetQuestID());
			break;
		case 3:
			ClearScreen();
			std::cout << "Complete Objective" << std::endl;
			std::cout << "Which accepted Quest would you like to complete an objective on? 0 to cancel\n";

			DisplayQuests(activeProfile);
			userQuestSelect = GetMenuChoice(0, activeProfile.GetAcceptedIncompleteQuests().size()) - 1;

			if (userQuestSelect < 0 || userQuestSelect >= activeProfile.GetAcceptedIncompleteQuests().size()) {
				break;
			}
			selectedQuest = activeProfile.GetAcceptedIncompleteQuests()[userQuestSelect];
			
			std::cout << "Which Objective would you like to complete? 0 to cancel\n";
			DisplayObjectives(activeProfile, selectedQuest.GetQuestID());
			userObjectiveSelect = GetMenuChoice(0, selectedQuest.GetObjectives().size()) - 1;
			if (userObjectiveSelect < 0 || userObjectiveSelect >= selectedQuest.GetObjectives().size()) {
				break;
			}

			activeProfile.UpdateObjective(selectedQuest.GetQuestID(), selectedQuest.GetObjectives()[userObjectiveSelect].GetObjectiveID());
			break;
		case 4:
			ClearScreen();
			std::cout << "Update Player Information" << std::endl;
			std::cout << "Which profile information do you want to update? 0 to cancel" << std::endl;
			std::cout << "1. Level \n2. Name" << std::endl;
			userInput = GetMenuChoice(0,2);
			
			if (userInput <= 0 || userInput > 2) {
				break;
			}
			else if (userInput == 1) {
				std::cout << "Input new level:" << std::endl;
				int newLevel;
				std::cin >> newLevel;
				activeProfile.SetLevel(newLevel);
			}
			else if (userInput == 2) {
				std::cout << "Input new name:" << std::endl;
				std::string newName;
				std::cin >> newName;
				activeProfile.SetName(newName);
			}

			break;
		case 5:
			ClearScreen();
			std::cout << "Select Raid Map" << std::endl;
			std::cout << "Which specific map do you want to run? 0 to cancel" << std::endl;
			counter = 1;
			mapKeys.clear(); // clearing in case you select a map more than 1 time
			for (const auto& [mapID, mapName] : maps) {
				std::cout << counter << ". " << mapName << std::endl;
				//storing keys in a vector as I go seems like the easiest way to access
				mapKeys.push_back(mapID);
				counter++;
			}
			userMapSelect = GetMenuChoice(0,mapKeys.size()) - 1;
			if (userMapSelect < 0 || userMapSelect >= mapKeys.size()) {
				break;
			}
			selectedMapID = mapKeys[userMapSelect];

			std::cout << "SELECTED " << maps[selectedMapID] << std::endl;

			break;
		case 6:
			ClearScreen();
			std::cout << "Select Quest" << std::endl;

			if (activeProfile.GetAcceptedIncompleteQuests().empty()) {
				std::cout << "You have no accepted quests.\n";
				break;
			}
			std::cout << "Which accepted Quest would you like to select?\n";
			
			DisplayQuests(activeProfile);
			userQuestSelect = GetMenuChoice(0, activeProfile.GetAcceptedIncompleteQuests().size()) - 1;

			if (userQuestSelect < 0 || userQuestSelect >= activeProfile.GetAcceptedIncompleteQuests().size()) {
				break;
			}
			selectedQuest = activeProfile.GetAcceptedIncompleteQuests()[userQuestSelect];
			selectedRaidQuests.push_back(selectedQuest);
			break;
		case 7:
			ClearScreen();
			std::cout << "Switch Profile [STRETCH GOAL]" << std::endl;
			break;
		case 8:
			ClearScreen();
			std::cout << "New Profile [STRETCH GOAL]" << std::endl;
			break;
		case 9:
			ClearScreen();
			std::cout << "QUITTING" << std::endl;
			running = false;
			break;
		default:
			ClearScreen();
			std::cout << "SELECT AGAIN" << std::endl;
			break;
		}
	}
	return 0;
}
void ClearScreen()
{
	std::cout << "\033[2J\033[H" << std::flush;
}

void DisplayMainMenu() {
	std::cout << "\tMAIN MENU \n"
		<< "SELECT NUMBER OPTION\n"
		<< "1. Quest Progression Input\n"
		<< "2. Complete Quest\n"
		<< "3. Complete Objective\n"
		<< "4. Update Player Information\n"
		<< "5. Select Raid Map\n"
		<< "6. Select Quest\n"
		<< "7. Switch Profile [STRETCH GOAL]\n"
		<< "8. New Profile [STRETCH GOAL]\n"
		<< "9. Quit\n";
}
void UserQuestProgression(PMC& activeProfile, std::vector<Quest> questVec) {

	std::cout << "Quest Progression Input" << std::endl;

	std::cout << "QUEST LIST:\n";
	if (activeProfile.GetUnacceptedQuests().empty() &&
		activeProfile.GetAcceptedIncompleteQuests().empty() && activeProfile.GetCompletedQuests().empty()) {
		for (auto& singleQuest : questVec) {
			activeProfile.AddUnacceptedQuest(singleQuest); //if all quest vectors are empty, fully populate the unaccepted quests to interate through
		}
	}

	int counter = 0;
	//ran into some issues running this if you attempt to accept a quest twice. the vibes say that I need to iterate over a copy of the quests vs the one in the PMC object
	std::vector<Quest> incompleteQuests = activeProfile.GetUnacceptedQuests();
	for (auto& singleQuest : incompleteQuests) { //removed const because ill need ot modify objective completes throughout
		std::cout << "Quest " << counter+1 << "/" << incompleteQuests.size() << ": " << singleQuest.GetQuestName() << " Completed Y / N ? or A if you've accepted that quest" << std::endl;
		char completedQuestChar = GetCharacterInput("yna");
		

		std::string questID = singleQuest.GetQuestID();
		if (std::tolower(completedQuestChar) == 'y') {
			auto it = std::find_if(incompleteQuests.begin(), incompleteQuests.end(), [questID](const Quest& singleQuest) {
				return singleQuest.GetQuestID() == questID;
				});
			if (it != incompleteQuests.end()) {
				activeProfile.AcceptQuest(questID);
				activeProfile.CompleteQuest(questID);
			}
		
		}
		else if (std::tolower(completedQuestChar) == 'a') {

			if (activeProfile.AcceptQuest(questID)) {

				auto it = std::find_if(
					activeProfile.GetAcceptedIncompleteQuests().begin(),
					activeProfile.GetAcceptedIncompleteQuests().end(),
					[questID](const Quest& singleQuest) {
						return singleQuest.GetQuestID() == questID;
					});

				if (it != activeProfile.GetAcceptedIncompleteQuests().end()) {

					std::cout << "Have you completed any part of "
						<< it->GetQuestName() << "? Y/N" << std::endl;

					char completeAnyObjectivesChar = GetCharacterInput("yn");
					//std::cin >> completeAnyObjectivesChar;

					if (std::tolower(completeAnyObjectivesChar) == 'y') {

						for (auto& singleObjective : it->GetObjectives()) {

							std::cout << "Completed objective "
								<< singleObjective.GetDescription()
								<< "? Y/N\n";

							char completeSingleObjectivesChar = GetCharacterInput("yn");
							//std::cin >> completeSingleObjectivesChar;

							if (std::tolower(completeSingleObjectivesChar) == 'y') {

								activeProfile.UpdateObjective(
									questID,
									singleObjective.GetObjectiveID()
								);
							}
						}
					}
				}
			}
		}
		counter++;
		if (counter == 10) { //this is so I can test a small number of quests against the counts below
			break;
		}
	}

	std::cout << "Total Quest count: " << questVec.size() << std::endl;
	std::cout << "Completed Quest count: " << activeProfile.GetCompletedQuests().size() << std::endl;
	std::cout << "Accepted and Incomplete Quest count: " << activeProfile.GetAcceptedIncompleteQuests().size() << std::endl;
	std::cout << "Unaccepted and Incomplete Quest count: " << activeProfile.GetUnacceptedQuests().size() << std::endl;

	//add in storing all this information to CSV at later time, potentially integrate with profile management
}

int GetMenuChoice(int minInput, int maxInput) {
	//this method is distinct from the char input both because I'm returning an integer and the valid inputs will be variable based on things like
	//the number of quests they have accepted

	std::string userInput;
	
	bool invalidUserInput = true;
	int result = 0;

	while (invalidUserInput) {
		try {
			std::cin >> userInput;

			bool validInputBool = false;
			std::vector<std::string> validInput;
			int counter = minInput;
			for (counter; counter <= maxInput; counter++) {
				validInput.push_back(std::to_string(counter));
			}
			
			for (auto& validInputChar : validInput) {
				if (userInput == validInputChar) {
					validInputBool = true;
					result = std::stoi(userInput);
				}
			}

			if (!validInputBool) {
				throw std::invalid_argument("Invalid input.");
			}
			invalidUserInput = false;
		}
		catch (const std::invalid_argument& error) {
			std::cout << error.what() << " Enter a number between " << minInput << " and " << maxInput << std::endl;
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
			std::cin >> userCharInput;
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

void CompleteQuest(PMC& activeProfile, const std::string& questID) {
	auto it = std::find_if(activeProfile.GetAcceptedIncompleteQuests().begin(), activeProfile.GetAcceptedIncompleteQuests().end(), [questID](const Quest& singleQuest) {
		return singleQuest.GetQuestID() == questID;
		});

	if (it != activeProfile.GetAcceptedIncompleteQuests().end()) {
		activeProfile.CompleteQuest(questID);
		}
}

void DisplayQuests(const PMC& activeProfile) {
	int counter = 1;
	for (auto& singleQuest : activeProfile.GetAcceptedIncompleteQuests()) {
		std::cout << counter << ". " << singleQuest.GetQuestName();
		counter++;
	}
}
void DisplayObjectives(const PMC& activeProfile, const std::string& questID) {
	auto it = std::find_if(activeProfile.GetAcceptedIncompleteQuests().begin(), activeProfile.GetAcceptedIncompleteQuests().end(), [questID](const Quest& singleQuest) {
		return singleQuest.GetQuestID() == questID;
		});

	if (it != activeProfile.GetAcceptedIncompleteQuests().end()) {
		std::string objectiveID;
		int counter = 1;
		for (const Objective& singleObjective : it->GetObjectives()) {
			std::cout << counter << ". " << singleObjective.GetDescription() << std::endl;
			counter++;
		}
		}
}