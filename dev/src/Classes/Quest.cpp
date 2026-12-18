#pragma once
#include <string>
#include "../Utilities/Enums.h"
#include "Item.h"
#include "Objective.h"
#include <vector>
#include "Quest.h"
#include <iostream>

//constructor
Quest::Quest() : questID{}, questName{}, traderName{}, requiredLevel{0}, objectives{}, complete{false} {}

//overloaded constructor
Quest::Quest(std::string questID, std::string questName, std::string traderName,
	int requiredLevel, std::vector<Objective> objectives):
	questID{ questID }, questName{ questName }, traderName{ traderName }, requiredLevel{ requiredLevel }, objectives{ objectives }, complete{ false } {}
//destructors not required for how I wrote the classes

//getters
std::string Quest::GetQuestID() const {
	return questID;
}
std::string Quest::GetQuestName() const {
	return questName;
}
std::string Quest::GetTraderName() const {
	return traderName;
}
int Quest::GetRequiredLevel() const {
	return requiredLevel;
}
std::vector<Objective>& Quest::GetObjectives(){
	return objectives;
}

const std::vector<Objective>& Quest::GetObjectives() const { //ChatGPT helped me troubleshoot this const overload
	//I had no idea what this error meant: error C2088: built-in operator '[' cannot be applied to an operand of type 'std::vector<Objective,std::allocator<Objective>>'
	return objectives;
}
bool Quest::IsComplete() const {
	return complete;
}

void Quest::DisplayQuest() const {
	std::cout << "\tQuest ID: " << questID << std::endl;
	std::cout << "\tQuest Name: " << questName << std::endl;
	std::cout << "\tTrader Name: " << traderName << std::endl;
	std::cout << "\tRequired Level: " << requiredLevel << std::endl;
	std::cout << "\tObjectives: " << objectives.size() << std::endl;
	for (int i = 0; i < objectives.size(); i++) {
		std::cout << "\t\t" << i + 1 << ": " << objectives[i].GetDescription() << "\n\t\t\tComplete: " << (objectives[i].GetComplete() ? "Yes" : "No") << std::endl; //I was referencing the quest completion rather than the objective completion
	}
}

//setters
void Quest::SetQuestID(std::string newQuestID) {
	questID = newQuestID;
}
void Quest::SetQuestName(std::string newQuestName) {
	questName = newQuestName;
}
void Quest::SetTraderName(std::string newTraderName) {
	traderName = newTraderName;
}
void Quest::SetRequiredLevel(int newRequiredLevel) {
	requiredLevel = newRequiredLevel;
}
void Quest::AddObjective(Objective newObjective) {
	objectives.push_back(newObjective);
}
void Quest::SetComplete(bool newComplete) {
	for (auto& singleobjective : objectives) {
		singleobjective.SetComplete(true);
	}
	complete = newComplete;
}