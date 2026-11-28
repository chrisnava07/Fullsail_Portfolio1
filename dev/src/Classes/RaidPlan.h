#pragma once
#include <string>
#include <vector>
#include "Quest.h"
#include "Item.h"
#include "../Utilities/Enums.h"

// the RaidPlan class will store which map, which items, and which quests are selected by the user in order to figure out what can be done and what needs to be
// brought into raid
class RaidPlan {
private:
	std::string mapID;
	std::string mapName;
	std::vector<Quest> selectedQuests;
	std::vector<Item> requiredQuestItems;

public:
	RaidPlan();
	RaidPlan(std::string mapID, std::string mapName, std::vector<Quest> selectedQuests,
		std::vector<Item> requiredQuestItems);
	~RaidPlan();

	//getters
	std::string GetMapID() const;
	std::string GetMapName() const;
	std::vector<Quest> GetSelectedQuests() const;
	std::vector<Item> GetRequiredItems() const;

	void DisplayRaidPlan() const;

	//setters
	void SetMapID(std::string mapID);
	void SetMapName(std::string mapName);
	void AddQuest(Quest quest);
	void AddRequiredItem(Item requiredItem);
};