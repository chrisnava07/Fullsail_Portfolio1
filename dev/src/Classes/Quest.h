#pragma once
#include <string>
#include "../Utilities/Enums.h"
#include "Item.h"
#include "Objective.h"
#include <vector>


// This class will house all the information required for a single quest, and display the objectives required to complete the quest
class Quest {
private:
	std::string questID; //quest IDs are strings int he tarkov API
	std::string questName;
	std::string traderName;
	int requiredLevel;
	//std::vector<int> prerequisiteIDs; //This feels like a later feature. keeping it simple for now to just have the user tell us which quests they have active
	std::vector<Objective> objectives;
	bool complete;

public:
	Quest();
	Quest(std::string questID, std::string questName, std::string traderName,
		int requiredLevel, std::vector<Objective> objectives = {});
	//destructors not required for how I wrote the classes

	//getters
	std::string GetQuestID() const;
	std::string GetQuestName() const;
	std::string GetTraderName() const;
	int GetRequiredLevel() const;
	std::vector<Objective>& GetObjectives(); //removing const so I can modify objectives on initial pull
	const std::vector<Objective>& GetObjectives() const; //ChatGPT helped me troubleshoot this const overload
	bool IsComplete() const;

	void DisplayQuest() const;

	//setters
	void SetQuestID(std::string questID);
	void SetQuestName(std::string questName);
	void SetTraderName(std::string traderName);
	void SetRequiredLevel(int requiredLevel);
	void AddObjective(Objective objective);
	void SetComplete(bool complete);
};