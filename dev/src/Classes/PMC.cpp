#include "PMC.h"
#include <vector>
#include <algorithm>
#include "../API/TarkovDataParser.h"

PMC::PMC(int level, std::string name, std::vector<Quest> unacceptedQuests, std::vector<Quest> acceptedIncompleteQuests,
	std::vector<Quest> completedQuests) :
	level{ level }, name{ name }, unacceptedQuests{ unacceptedQuests }, 
	acceptedIncompleteQuests{ acceptedIncompleteQuests }, completedQuests{ completedQuests } {
}

int PMC::GetLevel() const {
	return level;
}
const std::string& PMC::GetName() const {
	return name;
}
const std::vector<Quest>& PMC::GetUnacceptedQuests() const {
	return unacceptedQuests;
}
const std::vector<Quest>& PMC::GetAcceptedIncompleteQuests() const {
	return acceptedIncompleteQuests;
}
const std::vector<Quest>& PMC::GetCompletedQuests() const {
	return completedQuests;
}

void PMC::SetLevel(int newLevel) {
	level = newLevel;
}
void PMC::SetName(std::string newName) {
	name = newName;
}

void PMC::AddUnacceptedQuest(const Quest& newQuest) {
	unacceptedQuests.push_back(newQuest);
}
void PMC::AddAcceptedIncompleteQuest(const Quest& newQuest) {
	acceptedIncompleteQuests.push_back(newQuest);
}
void PMC::AddCompleteQuest(Quest completedQuest) {
	completedQuest.SetComplete(true);
	for (auto& singleObjective : completedQuest.GetObjectives()) {
		if (!singleObjective.IsOptional()) {
			singleObjective.SetComplete(true);
		}
	}
	completedQuests.push_back(completedQuest); // add it to the completed list
}

bool PMC::UpdateObjective(const std::string& questID, const std::string& objectiveID,
	bool complete) {
	bool result = false;

	// findif on acceptedIncompleteQuests where questID and objectiveID
	// if found, return true. if not found, return false
	auto it = std::find_if(acceptedIncompleteQuests.begin(), acceptedIncompleteQuests.end(), [questID](const Quest& singleQuest) {
		return singleQuest.GetQuestID() == questID;
		});

	if (it != acceptedIncompleteQuests.end()) {
		auto objIt = std::find_if(it->GetObjectives().begin(), it->GetObjectives().end(), [objectiveID](const Objective& singleObjective) {
			return singleObjective.GetObjectiveID() == objectiveID;
			});
		if (objIt != it->GetObjectives().end()) {
			objIt->SetComplete(complete);
			result = true;
		}
		}
	return result; //if the quest or objective couldnt be found, this will be false
}

bool PMC::AcceptQuest(const std::string& questID) {
	bool result = false;
	auto it = std::find_if(unacceptedQuests.begin(), unacceptedQuests.end(), [questID](const Quest& singleQuest) {
		return singleQuest.GetQuestID() == questID;
		});

	if (it != unacceptedQuests.end()) {
		acceptedIncompleteQuests.push_back(*it);
		unacceptedQuests.erase(it);
		result = true;
	}
	return result;
}

bool PMC::CompleteQuest(const std::string& questID) {
	bool result = false;
	auto it = std::find_if(acceptedIncompleteQuests.begin(), acceptedIncompleteQuests.end(), [questID](const Quest& singleQuest) {
		return singleQuest.GetQuestID() == questID;
		});

	if (it != acceptedIncompleteQuests.end()) {
		it->SetComplete(true);
		for (auto& singleObjective : it->GetObjectives()) {
			if (!singleObjective.IsOptional()) {
				singleObjective.SetComplete(true);
			}
		}
		completedQuests.push_back(*it); // add it to the completed list

		acceptedIncompleteQuests.erase(it);
		result = true;
	}
	return result; //this will be false if the quest isnt found in the accepted quest list
}

void PMC::ResetProgression(const std::vector<Quest> quests) { //set level to 1, delete all quest progression, refresh unaccepted quests to the API download
	SetLevel(1);
	completedQuests.clear();
	acceptedIncompleteQuests.clear();
	unacceptedQuests.clear();
	unacceptedQuests = quests;

}

//void PMC::ResetQuestProgression(const std::string& questID) {
	//unsure if this is really necessary, hold of developing for now
	//I would need to figure out where the quest is, iterate to find it,
	//put it back in the unaccepted quests, delete from wherever it came from
//}