#pragma once
#include <string>
#include <vector>
#include "Quest.h"

//This class will hold data related to the player's quests, items, objectives, level, etc
class PMC
{
private:
	int level;
	std::string name;

	std::vector<Quest> unacceptedQuests;
	std::vector<Quest> acceptedIncompleteQuests;
	std::vector<Quest> completedQuests;
public:
	PMC(int level = 1, 
		std::string name = "PMC", 
		std::vector<Quest> unacceptedQuests = {},
		std::vector<Quest> acceptedIncompleteQuests = {}, 
		std::vector<Quest> completedQuests = {});

	int GetLevel() const;
	const std::string& GetName() const;

	const std::vector<Quest>& GetUnacceptedQuests() const;
	const std::vector<Quest>& GetAcceptedIncompleteQuests()const;
	const std::vector<Quest>& GetCompletedQuests() const;

	void SetLevel(int newLevel);
	void SetName(std::string newName);

	//these 3 will primarily be used to set up an initial PMC profile
	void AddUnacceptedQuest(const Quest& newQuest);
	void AddAcceptedIncompleteQuest(const Quest& newQuest);
	
	// this one is not a const or a reference becasue we will make significant changes and then place a copy in a new vector
	void AddCompleteQuest(Quest completedQuest); 

	//these will primarily be used to update progression on an established profile
	//bool is returned so we know if it's accomplished correctly
	bool AcceptQuest(const std::string& questID);
	bool CompleteQuest(const std::string& questID);
	bool UpdateObjective(const std::string& questID, const std::string& objectiveID,
		bool complete = true);

	//completely reset a profile
	void ResetProgression(const std::vector<Quest> quests);

	//reset progression on a single quest
	//void ResetQuestProgression(const std::string& questID);

};

