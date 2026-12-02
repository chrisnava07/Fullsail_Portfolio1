#pragma once
#include <string>
#include <vector>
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

	//after analyzing the API data, these need to be added, AI has assisted in this analysis:
	std::vector<std::string> mapIDs; //some objectives span maps
	std::vector<std::string> targetItemIDs; //some objectives require multiple items, above i've only accounted for 1
	std::vector<std::string> zoneIDs;

	std::string rawObjectiveType;

	bool optional = false;
	bool foundInRaid = false;


public:
	Objective();
	Objective(std::string ObjectiveID, std::string description, ObjectiveType objectiveType,
		std::string mapID, std::string targetItemID, int requiredCount, bool complete = false, std::string location = "");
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


	//This chunk (ending in +++++) was added by AI after analysis of the actual JSON from API response
	const std::vector<std::string>& GetMapIDs() const;
	const std::vector<std::string>& GetTargetItemIDs() const;
	const std::vector<std::string>& GetZoneIDs() const;
	std::string GetRawObjectiveType() const;
	bool IsOptional() const;
	bool IsFoundInRaidRequired() const;
	void SetMapIDs(const std::vector<std::string>& ids);
	void SetTargetItemIDs(const std::vector<std::string>& ids);
	void SetZoneIDs(const std::vector<std::string>& ids);
	void SetRawObjectiveType(const std::string& type);
	void SetOptional(bool value);
	void SetFoundInRaid(bool value);
};