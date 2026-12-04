#pragma once
#include <string>
#include <vector>
#include <iostream>
#include "Quest.h"
#include "Objective.h"
#include "Item.h"

//This class will hold data related to the player's quests, items, objectives, level, etc
class PMC
{
private:
	int level;
	std::string name;
	std::vector<Quest> unacceptedQuests;
	std::vector<Quest> acceptedIncompleteQuests;
	std::vector<Quest> completedQuests;
public:
	PMC();
	PMC(int level = 1, std::string name, std::vector<Quest> unacceptedQuests = {},
		std::vector<Quest> acceptedIncompleteQuests = {}, std::vector<Quest> completedQuests = {});

	int GetLevel();
	std::vector<Quest> GetUnacceptedQuests();
	std::vector<Quest> GetAcceptedIncompleteQuests();
	std::vector<Quest> GetCompletedQuests();

	void AddUnacceptedQuest(Quest newQuest);
	void AddAcceptedIncompleteQuest(Quest newQuest);
	void CompleteQuest(Quest completedQuest);

};

