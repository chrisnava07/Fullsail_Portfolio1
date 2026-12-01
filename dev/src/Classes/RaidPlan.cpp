#pragma once
#include <string>
#include <vector>
#include "Quest.h"
#include "Item.h"
#include "../Utilities/Enums.h"
#include "RaidPlan.h"
#include <iostream>

//default
RaidPlan::RaidPlan() : mapID{}, mapName{}, selectedQuests{}, requiredQuestItems{} {}

//overloaded
RaidPlan::RaidPlan(std::string mapID, std::string mapName, std::vector<Quest> selectedQuests, std::vector<Item> requiredQuestItems) : 
	mapID{ mapID }, mapName{ mapName }, selectedQuests{ selectedQuests }, requiredQuestItems{ requiredQuestItems } {}

//destructors not required for how I wrote the classes

//getters
std::string RaidPlan::GetMapID() const {
	return mapID;
}
std::string RaidPlan::GetMapName() const {
	return mapName;
}
std::vector<Quest> RaidPlan::GetSelectedQuests() const {
	return selectedQuests;
}
std::vector<Item> RaidPlan::GetRequiredItems() const {
	return requiredQuestItems;
}

void RaidPlan::DisplayRaidPlan() const {
	std::cout << "RAID PLAN FOR " << mapName << ":" << std::endl;
	
	for (const auto& quest : selectedQuests) {
		quest.DisplayQuest();
	}
	
	std::cout << "REQUIRED ITEMS:" << std::endl;
	for (const auto& item : requiredQuestItems) {
		item.DisplayItem();
		std::cout << std::endl;
	}

}

//setters
void RaidPlan::SetMapID(std::string newMapID) {
	mapID = newMapID;
}
void RaidPlan::SetMapName(std::string newMapName) {
	mapName = newMapName;
}
void RaidPlan::AddQuest(Quest newQuest) {
	selectedQuests.push_back(newQuest);
}
void RaidPlan::AddRequiredItem(Item newRequiredItem) {
	requiredQuestItems.push_back(newRequiredItem);
}