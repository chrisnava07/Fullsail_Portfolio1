#pragma once
#include <string>
#include <sstream>
#include <vector>
#include <iostream>
#include <algorithm>
#include "../src/Classes/RaidPlan.h"
#include <exception>
#include <curl/curl.h>
#include "../src/API/TarkovAPI.h"
#include <filesystem>
#include "../src/API/TarkovDataParser.h"
#include "../src/Classes/Quest.h"
#include "Classes/PMC.h"

//function declarations in main
void UserQuestProgression(std::vector<Quest> questVec); // this will have the user input which quests they've completed or not
void DisplayMainMenu();
int GetMenuChoice();
void CompleteQuest();
void CompleteObjective();


int main(){

	bool running = true;
	TarkovDataParser parser;
	parser.LoadData();
	std::vector<Quest> questVec = parser.GetQuests();

	std::vector<Quest> tenQuests(questVec.begin(), questVec.begin() + 10);

	PMC testPMC(1, "Test PMC", tenQuests);
	std::cout << "unaccepted quests, accepted quests, completed quests" << std::endl;
	std::cout << "starting: \n" << testPMC.GetUnacceptedQuests().size() << "\t" << testPMC.GetAcceptedIncompleteQuests().size() << "\t" <<
		testPMC.GetCompletedQuests().size() << std::endl;
	
	std::string questAID = tenQuests[0].GetQuestID();
	testPMC.AcceptQuest(questAID);
	std::cout << "accepted 1: \n" << testPMC.GetUnacceptedQuests().size() << "\t" << testPMC.GetAcceptedIncompleteQuests().size() << "\t" <<
		testPMC.GetCompletedQuests().size() << std::endl;
	
	std::string questBID = tenQuests[1].GetQuestID();
	testPMC.AcceptQuest(questBID);
	std::cout << "accepted 2: \n" << testPMC.GetUnacceptedQuests().size() << "\t" << testPMC.GetAcceptedIncompleteQuests().size() << "\t" <<
		testPMC.GetCompletedQuests().size() << std::endl;
	
	std::string completeObjectiveID = testPMC.GetAcceptedIncompleteQuests()[0].GetObjectives()[0].GetObjectiveID();
	testPMC.UpdateObjective(testPMC.GetAcceptedIncompleteQuests()[0].GetQuestID(), completeObjectiveID);
	std::cout << "update objective: \n" << testPMC.GetUnacceptedQuests().size() << "\t" << testPMC.GetAcceptedIncompleteQuests().size() << "\t" <<
		testPMC.GetCompletedQuests().size() << std::endl;
	
	testPMC.CompleteQuest(questAID);
	std::cout << "completed questA: \n" << testPMC.GetUnacceptedQuests().size() << "\t" << testPMC.GetAcceptedIncompleteQuests().size() << "\t" <<
		testPMC.GetCompletedQuests().size() << std::endl;

	testPMC.CompleteQuest(questAID);
	std::cout << "completed questA again: \n" << testPMC.GetUnacceptedQuests().size() << "\t" << testPMC.GetAcceptedIncompleteQuests().size() << "\t" <<
		testPMC.GetCompletedQuests().size() << std::endl;

	testPMC.AcceptQuest(questBID);
	std::cout << "accept questB again: \n" << testPMC.GetUnacceptedQuests().size() << "\t" << testPMC.GetAcceptedIncompleteQuests().size() << "\t" <<
		testPMC.GetCompletedQuests().size() << std::endl;

	testPMC.ResetProgression(tenQuests);

	DisplayMainMenu();
	int userInput = 0;

	while (running) {
		userInput = GetMenuChoice();
		switch (userInput) {
		case 1:
			UserQuestProgression(questVec);
			break;
		case 2:
			CompleteQuest();
			break;
		case 3:
			std::cout << "Complete Objective" << std::endl;
			break;
		case 4:
			std::cout << "Update Player Information" << std::endl;
			break;
		case 5:
			std::cout << "Select Raid Map" << std::endl;
			break;
		case 6:
			std::cout << "Select Quest" << std::endl;
			break;
		case 7:
			std::cout << "Switch Profile [STRETCH GOAL]" << std::endl;
			break;
		case 8:
			std::cout << "New Profile [STRETCH GOAL]" << std::endl;
			break;
		case 9:
			std::cout << "QUITTING" << std::endl;
			running = false;
		default:
			std::cout << "SELECT AGAIN" << std::endl;
			break;
		}
	}
	return 0;
}

void DisplayMainMenu() {
	std::cout << "\tMAIN MENU \n"
		<< "SELECT NUMBER OPTION\n"
		<< "1. Quest Progression Input\n"
		<< "2. Complete Quest\n"
		<< "3. Complete Objective\n"
		<< "4. Update Player Information\n"
		<< "5. Select Raid Map\n"
		<< "6. Select Quest\n"
		<< "7. Switch Profile [STRETCH GOAL]\n"
		<< "8. New Profile [STRETCH GOAL]\n";
}
void UserQuestProgression(std::vector<Quest> questVec) {

	std::cout << "Quest Progression Input" << std::endl;

	std::cout << "QUEST LIST:\n";
	std::vector<Quest> completedQuestVec;
	std::vector<Quest> unacceptedIncompleteQuestVec;
	std::vector<Quest> acceptedIncompleteQuestVec;

	int counter = 0;
	for (auto& singleQuest : questVec) { //removed const because ill need ot modify objective completes throughout
		std::cout << singleQuest.GetQuestName() << " Completed Y/N?" << std::endl;
		char completedQuestChar;
		std::cin >> completedQuestChar;

		if (std::tolower(completedQuestChar) == 'y') {
			completedQuestVec.push_back(singleQuest);
		}
		else {
			std::cout << "Accepted Y/N?" << std::endl;
			char acceptedQuestChar;
			std::cin >> acceptedQuestChar;
			if (std::tolower(acceptedQuestChar) == 'y') {
				for (auto& task : singleQuest.GetObjectives()) { //I think this is returning a copy so i need to change the Quest.h/.cpp to be references
					task.DisplayObjective();
					char objectiveComplete;
					std::cout << " Completed Y/N? ";
					std::cin >> objectiveComplete;
					if (std::tolower(objectiveComplete) == 'y') {
						task.SetComplete(true);
					}
				}
				acceptedIncompleteQuestVec.push_back(singleQuest);
			}
			else {
				unacceptedIncompleteQuestVec.push_back(singleQuest);
			}

		}
		counter++;
		if (counter == 10) { //this is so I can test a small number of quests against the counts below
			break;
		}
	}

	std::cout << "Total Quest count: " << questVec.size() << std::endl;
	std::cout << "Completed Quest count: " << completedQuestVec.size() << std::endl;
	std::cout << "Accepted and Incomplete Quest count: " << acceptedIncompleteQuestVec.size() << std::endl;
	std::cout << "Unaccepted and Incomplete Quest count: " << unacceptedIncompleteQuestVec.size() << std::endl;

	for (const auto& quest : acceptedIncompleteQuestVec) {
		quest.DisplayQuest();
	}

	//add in storing all this information to CSV at later time, potentially integrate with profile management
}

int GetMenuChoice() {
	std::string userInput;
	
	std::cin >> userInput;

	int result = std::stoi(userInput);

	return result;
}

void CompleteQuest() {
	std::cout << "Complete Quest" << std::endl;
	//load  active user's accepted quests
	std::vector<Quest> acceptedQuests;
	std::cout << "Which Quest would you like to complete?" << std::endl;
	int counter = 1;
	//present the quests 
	for (auto& singleQuest : acceptedQuests) { //removed const because ill need ot modify objective completes throughout
		std::cout << counter << ". " << singleQuest.GetQuestName() << std::endl;
		counter++;
	}
	bool invalidChoice = true;
	int userInput = 0; //setting userinput outside the loop so it lives after the loop ends
	while (invalidChoice) {
		userInput = GetMenuChoice();
		int highestChoiceAvailable = acceptedQuests.size();

		if (userInput > 0 && userInput <= highestChoiceAvailable) { //this ensures they input a number that's 1 to however large the accepted quest vector is.
			invalidChoice = false;
		}
	}
	std::cout << "Complete " << acceptedQuests[userInput - 1].GetQuestName() << "? 1 for yes, 2 for no";
	int completionChoice = GetMenuChoice();
	if (completionChoice == 1) {
		acceptedQuests[userInput - 1].SetComplete(true);
	}
	else if (completionChoice == 2) {
		std::cout << "Back to Main Menu" << std::endl;
	}
}