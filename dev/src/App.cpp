#include "App.h"
#include "API/TarkovDataParser.h"
#include "Classes/Quest.h"
#include "Utilities/Input.h"
#include "Utilities/Display.h"
#include <iostream>
#include <cctype>
#include <stdexcept>
#include <vector>
#include <map>
#include <algorithm>




void App::UserQuestProgression(PMC& activeProfile, std::vector<Quest> questVec) {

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
		std::cout << "Quest " << counter + 1 << "/" << incompleteQuests.size() << ": " << singleQuest.GetQuestName() << " Completed Y / N ? or A if you've accepted that quest" << std::endl;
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



void App::CompleteQuest(PMC& activeProfile, const std::string& questID) {
	auto it = std::find_if(activeProfile.GetAcceptedIncompleteQuests().begin(), activeProfile.GetAcceptedIncompleteQuests().end(), [questID](const Quest& singleQuest) {
		return singleQuest.GetQuestID() == questID;
		});

	if (it != activeProfile.GetAcceptedIncompleteQuests().end()) {
		activeProfile.CompleteQuest(questID);
	}
}



void App::Run() {
	bool running = true;
	TarkovDataParser parser;
	parser.LoadData();
	std::vector<Quest> questVec = parser.GetQuests();
	std::map<std::string, std::string> maps = parser.GetMaps();
	std::vector<std::string> mapKeys;


	PMC activeProfile(1, "PMC", questVec);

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
		userInput = GetMenuChoice(1, 9);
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
			userInput = GetMenuChoice(0, 2);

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
			userMapSelect = GetMenuChoice(0, mapKeys.size()) - 1;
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
}