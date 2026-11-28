#pragma once
#include <string>
#include <vector>
#include "Quest.h"
#include "Item.h"
#include "../Utilities/Enums.h"
#include "RaidPlan.h"

RaidPlan::RaidPlan() {

}
RaidPlan::RaidPlan(std::string mapID, std::string mapName, std::vector<Quest> selectedQuests, std::vector<Item> requiredQuestItems) {

}

RaidPlan::~RaidPlan() {

}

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
	for (const auto& quest : selectedQuests) {
		quest.DisplayQuest();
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