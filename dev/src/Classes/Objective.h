#pragma once
#include <string>
#include "../Utilities/Enums.h"
#include "Item.h"

//individual objectives make up a quest
class Objective {
private:
	std::string objectiveID;
	std::string description;
	ObjectiveType objectiveType;
	std::string targetItemID; //ItemIDs appear to be strings in the tarkov API rather than int
	int requiredItemCount;
	std::string mapID; //map ID appears to be a string in the tarkov API rather than an int
	bool complete;
	std::string location;


public:
	Objective();
	Objective(std::string ObjectiveID, std::string description, ObjectiveType objectiveType,
		std::string mapID, std::string targetItemID, int requiredCount, bool complete, std::string location);
	//destructors not required for how I wrote the classes

	//getters
	std::string GetObjectiveID() const;
	std::string GetDescription() const;
	ObjectiveType GetObjectiveType() const;
	std::string GetTargetItemID() const;
	int GetRequiredItemCount() const;
	std::string GetMapID() const;
	bool GetComplete() const;
	std::string GetLocation() const;

	void DisplayObjective() const;

	//setters
	void SetObjectiveID(std::string objectiveID);
	void SetDescription(std::string description);
	void SetObjectiveType(ObjectiveType objectiveType);
	void SettargetItemID(std::string targetItemID);
	void SetRequiredItemCount(int requiredItemCount);
	void SetMapID(std::string mapID);
	void SetComplete(bool complete);
	void SetLocation(std::string location);
};