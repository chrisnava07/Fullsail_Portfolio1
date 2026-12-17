#include "Display.h"
#include <algorithm>


void ClearScreen();
void DisplayMainMenu();
void DisplayQuests(const PMC&);
void DisplayObjectives(const PMC& activeProfile, const std::string& questID);


void DisplayQuests(const PMC& activeProfile) {
	int counter = 1;
	for (auto& singleQuest : activeProfile.GetAcceptedIncompleteQuests()) {
		std::cout << counter << ". " << singleQuest.GetQuestName() << std::endl;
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
		<< "7. Switch/Load Profile\n"
		<< "8. New Profile [STRETCH GOAL]\n"
		<< "9. Generate Raid Plan\n"
		<< "10. Save Profile\n"
		<< "11. Display Accepted Quests\n"
		<< "0. Quit\n";
}