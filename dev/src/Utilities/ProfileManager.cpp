#include "ProfileManager.h"
#include "../Classes/Quest.h"
#include <nlohmann/json.hpp>
#include <filesystem>
#include <iostream>
#include <fstream>

bool SaveProfile(const PMC& profile, const std::string& saveLocation) {

	// we can assume that all non-completed quests/objectives are incomplete so we can just save completed stuff
	std::string name = profile.GetName();
	int level = profile.GetLevel();
	std::vector<Quest> completedQuests = profile.GetCompletedQuests();
	std::vector<Quest> acceptedQuests = profile.GetAcceptedIncompleteQuests();

	std::cout << "Working directory: "
		<< std::filesystem::current_path() << std::endl;

	std::cout << "Save location: "
		<< saveLocation << std::endl;

	std::cout << "Full file path: "
		<< std::filesystem::absolute(saveLocation + "/" + name + ".json")
		<< std::endl;

	std::cout << "Directory exists: "
		<< std::filesystem::is_directory(saveLocation)
		<< std::endl;

	std::vector<Quest> combined = completedQuests;
	combined.insert(combined.end(), acceptedQuests.begin(), acceptedQuests.end());
	//psuedocode for json object store
	//-Create an object called playerData.
	//	- Store name and level.
	//	- Create an array called questsData.
	//	- Iterate through all accepted and completed quests.
	//		- Create an object called singleQuestData inside the loop.
	//		- Store the quest ID and completion boolean.
	//		- Create an array called objectivesData.
	//		- Iterate through all objectives for the current quest.
	//			- Create an object called singleObjectiveData.
	//			- Store objective ID and completion boolean.
	//			- objectivesData.push_back(singleObjectiveData)
	//		- singleQuestData["objectives"] = objectivesData
	//		- questsData.push_back(singleQuestData)
	//	- playerData["quests"] = questsData


	nlohmann::json profileData = nlohmann::json::object(); //Json version of a map is called an object
	profileData["name"] = name;
	profileData["level"] = level;
	nlohmann::json questsData = nlohmann::json::array(); //json version of vector is an array
	for (const auto& singleQuest : combined) {
		nlohmann::json singleQuestData = nlohmann::json::object();
		singleQuestData["questID"] = singleQuest.GetQuestID();
		singleQuestData["complete"] = singleQuest.IsComplete();
		nlohmann::json objectivesData = nlohmann::json::array();

		for (const auto& singleObjective : singleQuest.GetObjectives()) {
			nlohmann::json singleObjectiveData = nlohmann::json::object();
			singleObjectiveData["objectiveID"] = singleObjective.GetObjectiveID();
			singleObjectiveData["complete"] = singleObjective.GetComplete();
			objectivesData.push_back(singleObjectiveData);
		}
		singleQuestData["objectives"] = objectivesData;
		questsData.push_back(singleQuestData);
	}
	profileData["quests"] = questsData;

	std::ofstream saveFile(saveLocation + "/" + name + ".json");
	if (!saveFile.is_open()) {
		std::cout << "File failed to open" << std::endl;
		return false;
	}
	saveFile << profileData.dump(4) << '\n'; // the 4 is specifying a 4 space indentation
	saveFile.close();

	for (const auto& singleFile : GetProfileList()) {
		if (name + ".json" == singleFile) {
			return true; //this validates the file exists
		}
	}
}


PMC LoadProfile(const std::string& profileName, const std::string& saveLocation) {
	PMC activePMC;

	return activePMC;

}

std::vector<std::string> GetProfileList(const std::string& saveLocation) {
	// validate that the location is a folder before iterating through files that are in there
	// only pulling names because all the files should be same extension, these are the only files in this folder
	// store names in vector to return
	
	std::vector<std::string> profileVec;

	if (std::filesystem::is_directory(saveLocation)) {
		for (const auto& file : std::filesystem::directory_iterator(saveLocation)) {
			profileVec.push_back(file.path().filename().string()); //I think filename will include extension, i dont want that
		}
	}
	return profileVec;
}

void DisplayProfileList(const std::string& saveLocation) {
	std::vector<std::string> profileVec = GetProfileList(saveLocation);

	int counter = 1;
	std::cout << "Profiles available:" << std::endl;
	for (const auto& profileName : profileVec) {
		std::cout << counter <<  ". " << profileName << std::endl;
		counter++;
	}

}
