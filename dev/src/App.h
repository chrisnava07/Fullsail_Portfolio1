#pragma once
#include <string>
#include <vector>
#include "Classes/PMC.h"
#include "Utilities/Input.h"
#include "Utilities/Display.h"

class App
{
private:

public:

	void UserQuestProgression(PMC& activeProfile, std::vector<Quest> questVec); // this will have the user input which quests they've completed or not
	void CompleteQuest(PMC& activeProfile, const std::string& questID);
	void CompleteObjective();
	void SelectRaidMap();
	void Run();

};

