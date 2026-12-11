#pragma once
#include <string>
#include <vector>
#include "Classes/PMC.h"
#include "Utilities/Input.h"
#include "Utilities/Display.h"
#include "Classes/RaidPlan.h"
#include "API/TarkovDataParser.h"

class App
{
private:

public:

	void UserQuestProgression(PMC& activeProfile, std::vector<Quest> questVec); // this will have the user input which quests they've completed or not
	void CompleteQuest(PMC& activeProfile, const std::string& questID);
	void CompleteObjective();
	void SelectRaidMap();
	void Run();

	//this function will pass only the appropriate information to create a RaidPlan object. This will filter down to the quests on the maps that was selected, gather the required
	//items and their quantities, etc.
	RaidPlan GeneratePlan(const PMC& activeProfile, const TarkovDataParser& parser, const std::string& mapID, const std::string& priorityQuestID = "");

};