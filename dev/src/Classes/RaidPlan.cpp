#pragma once
#include <string>
#include <vector>
#include <map>
#include "Quest.h"
#include "Item.h"
#include "../Utilities/Enums.h"
#include "RaidPlan.h"
#include <iostream>

//default
RaidPlan::RaidPlan() : mapID{}, mapName{}, selectedQuests{}, requiredQuestItems{}, priorityQuestID{} {}

//overloaded
RaidPlan::RaidPlan(std::string mapID, std::string mapName, std::vector<Quest> selectedQuests, std::vector<Item> requiredQuestItems, std::string priorityQuestID) : 
	mapID{ mapID }, mapName{ mapName }, selectedQuests{ selectedQuests }, requiredQuestItems{ requiredQuestItems }, priorityQuestID{ priorityQuestID } {
}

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
std::string RaidPlan::GetPriorityQuestID() const {
	return priorityQuestID;
}

void RaidPlan::DisplayRaidPlan() const {
	std::cout << "PRE-RAID PLAN\n" 
		      << "MAP: " << mapName << std::endl;
	          
	int questCounter = 1;
	for (const auto& quest : selectedQuests) {
		std::string priorityQuestFlag = "";
		if (quest.GetQuestID() == priorityQuestID) {
			priorityQuestFlag = "PRIORITY QUEST ";
		}

		std::cout << questCounter << ". " << priorityQuestFlag << quest.GetQuestName() << ": \n";
		int objCounter = 1;
		for (const auto& objective : quest.GetObjectives()) {
			if (!objective.GetComplete()) {
				for (const auto& objMapID : objective.GetMapIDs()) {
					if (objMapID == mapID) {
						std::cout << "\t" << objCounter << ". " << objective.GetDescription() << std::endl;
						objCounter++;
						break;
					}
				}
			}
		}
		if (objCounter == 1) {
			std::cout << "No Objectives from this quest available to complete on " << mapName << std::endl;
		}
		questCounter++;
	}
	
	std::cout << "REQUIRED ITEMS:" << std::endl;
	std::map<std::string, int> itemCounts;
	for (const auto& singleItem : requiredQuestItems) {
		itemCounts[singleItem.GetItemName()]++;
	}
	int itemCounter = 1;
	for (const auto& [k,v] : itemCounts) {
		std::cout << "\t" << itemCounter << ". " << k << ": " << v << std::endl;
		itemCounter++;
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
void RaidPlan::SetPriorityQuestID(std::string questID) {
	priorityQuestID = questID;
}