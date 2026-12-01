#pragma once
#include <string>
#include "../Utilities/Enums.h"
#include "Item.h"
#include "Objective.h"
#include <iostream>

Objective::Objective() 
    : objectiveID{}, description{}, objectiveType{ObjectiveType::Unknown}, mapID{}, targetItemID{}, requiredItemCount{ 0 }, complete{ false }, location{} {}

Objective::Objective(std::string objectiveID, std::string description, ObjectiveType objectiveType,
	std::string mapID, std::string targetItemID, int requiredCount, bool complete, std::string location): 
    objectiveID{ objectiveID }, description{ description }, objectiveType{ objectiveType }, 
    mapID{ mapID }, targetItemID{ targetItemID }, requiredItemCount{ requiredCount }, complete{ complete }, location{ location } {} 
//destructors not required for how I wrote the classes

//getters
std::string Objective::GetObjectiveID() const {
	return objectiveID;
}
std::string Objective::GetDescription() const {
	return description;
}
ObjectiveType Objective::GetObjectiveType() const {
	return objectiveType;
}
std::string Objective::GetTargetItemID() const {
	return targetItemID;
}
int Objective::GetRequiredItemCount() const {
	return requiredItemCount;
}
std::string Objective::GetMapID() const {
	return mapID;
}
bool Objective::GetComplete() const {
	return complete;
}
std::string Objective::GetLocation() const {
	return location;
}

void Objective::DisplayObjective() const {
    std::string type;
    //enum class ObjectiveType { Eliminate, FindItem, HandOver, Visit, Plant, Survive, UseItem, Unknown };
    switch (objectiveType) { //this should be converted to a function later
    case ObjectiveType::Eliminate:
        type = "Eliminate";
        break;
    case ObjectiveType::FindItem:
        type = "FindItem";
        break;
    case ObjectiveType::HandOver:
        type = "HandOver";
        break;
    case ObjectiveType::Visit:
        type = "Visit";
        break;
    case ObjectiveType::Plant:
        type = "Plant";
        break;
    case ObjectiveType::Survive:
        type = "Survive";
        break;
    case ObjectiveType::UseItem:
        type = "UseItem";
        break;
    case ObjectiveType::Unknown:
    default:
        type = "Unknown";
        break;
    }

	std::cout << "Objective ID: " << objectiveID << std::endl;
	std::cout << "Description: " << description << std::endl;
	std::cout << "Objective Type: " << type << std::endl;
	std::cout << "Target Item ID: " << targetItemID << std::endl;
	std::cout << "Required Item Count: " << requiredItemCount << std::endl;
	std::cout << "Map ID: " << mapID << std::endl;
	std::cout << "Complete: " << complete << std::endl;
	std::cout << "Location: " << location << std::endl;
}

//setters
void Objective::SetObjectiveID(std::string newObjectiveID) {
	objectiveID = newObjectiveID;
}
void Objective::SetDescription(std::string newDescription) {
	description = newDescription;
}
void Objective::SetObjectiveType(ObjectiveType newObjectiveType) {
	objectiveType = newObjectiveType;
}
void Objective::SettargetItemID(std::string newTargetItemID) {
	targetItemID = newTargetItemID;
}
void Objective::SetRequiredItemCount(int newRequiredItemCount) {
	requiredItemCount = newRequiredItemCount;
}
void Objective::SetMapID(std::string newMapID) {
	mapID = newMapID;
}
void Objective::SetComplete(bool newComplete) {
	complete = newComplete;
}
void Objective::SetLocation(std::string newLocation) {
	location = newLocation;
}