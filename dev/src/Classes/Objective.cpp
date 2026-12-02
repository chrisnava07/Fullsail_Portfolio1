#include <string>
#include "../Utilities/Enums.h"
#include "Item.h"
#include "Objective.h"
#include <iostream>

Objective::Objective() //added new items to Objectives so i need to modify the constructors
    : objectiveID{}, description{}, objectiveType{ObjectiveType::Unknown}, targetItemID{}, requiredItemCount{ 0 }, mapID{}, complete{ false }, location{} {}

Objective::Objective(std::string objectiveID, std::string description, ObjectiveType objectiveType,
	std::string mapID, std::string targetItemID, int requiredCount, bool complete, std::string location): 
    objectiveID{ objectiveID }, description{ description }, objectiveType{ objectiveType }, targetItemID{ targetItemID },
    requiredItemCount{ requiredCount }, mapID{ mapID }, complete{ complete }, location{ location } {
    if (!mapID.empty()) {
        mapIDs.push_back(mapID);
    }
    if (!targetItemID.empty()) {
        targetItemIDs.push_back(targetItemID);
    }
}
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
    if (targetItemIDs.empty()) {
        return "";
    }
    return targetItemIDs[0];
}
int Objective::GetRequiredItemCount() const {
	return requiredItemCount;
}
std::string Objective::GetMapID() const { //updatd this to just give the first map from an objective if the mapIDs vector is populated
    if (mapIDs.empty()) {
        return "";
    }
	return mapIDs[0];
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
    case ObjectiveType::Mark:
        type = "Mark";
        break;
    case ObjectiveType::BuildWeapon:
        type = "BuildWeapon";
        break;
    case ObjectiveType::TraderLevel:
        type = "TraderLevel";
        break;
    case ObjectiveType::TraderStanding:
        type = "TraderStanding";
        break;
    case ObjectiveType::TaskStatus:
        type = "TaskStatus";
        break;
    case ObjectiveType::Skill:
        type = "Skill";
        break;
    case ObjectiveType::SellItem:
        type = "SellItem";
        break;
    case ObjectiveType::Experience:
        type = "Experience";
        break;
    case ObjectiveType::GlobalVariable:
        type = "GlobalVariable";
        break;
    case ObjectiveType::Dialogue:
        type = "Dialogue";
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
    targetItemIDs.clear();
    if (!newTargetItemID.empty()) {
        targetItemIDs.push_back(newTargetItemID);
    }
    targetItemID = newTargetItemID;
}
void Objective::SetRequiredItemCount(int newRequiredItemCount) {
	requiredItemCount = newRequiredItemCount;
}
void Objective::SetMapID(std::string newMapID) {
    mapIDs.clear();
    if (!newMapID.empty()) {
        mapIDs.push_back(newMapID);
    }
    mapID = newMapID;
}
void Objective::SetComplete(bool newComplete) {
	complete = newComplete;
}
void Objective::SetLocation(std::string newLocation) {
	location = newLocation;
}

//This chunk (ending in +++++) was added by AI after analysis of the actual JSON from API response
const std::vector<std::string>& Objective::GetMapIDs() const
{
	return mapIDs;
}

const std::vector<std::string>& Objective::GetTargetItemIDs() const
{
	return targetItemIDs;
}

const std::vector<std::string>& Objective::GetZoneIDs() const
{
	return zoneIDs;
}

std::string Objective::GetRawObjectiveType() const
{
	return rawObjectiveType;
}

bool Objective::IsOptional() const
{
	return optional;
}

bool Objective::IsFoundInRaidRequired() const
{
	return foundInRaid;
}

void Objective::SetMapIDs(const std::vector<std::string>& ids)
{
	mapIDs = ids;

	// Maintain compatibility with the original member
	mapID = ids.empty() ? "" : ids.front();
}

void Objective::SetTargetItemIDs(const std::vector<std::string>& ids)
{
	targetItemIDs = ids;

	// Maintain compatibility with the original member
	targetItemID = ids.empty() ? "" : ids.front();
}

void Objective::SetZoneIDs(const std::vector<std::string>& ids)
{
	zoneIDs = ids;
}

void Objective::SetRawObjectiveType(const std::string& type)
{
	rawObjectiveType = type;
}

void Objective::SetOptional(bool value)
{
	optional = value;
}

void Objective::SetFoundInRaid(bool value)
{
	foundInRaid = value;
}