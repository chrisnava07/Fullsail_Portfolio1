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


int main(){


	//THIS CHUNK OF COMMENTED CODE (ENDS AT +++++++++++++++++++++) IS THE INITIAL BATCH OF TESTS
	////Quest(std::string questID, std::string questName, std::string traderName, int requiredLevel, std::vector<Objective> objectives = {}); //objectives are optional
	//Quest testQuest("quest1", "Test Quest 1", "Prapor", 1);
	//testQuest.DisplayQuest(); // tested good to this point

	//std::cout << "\n\n";

	////Item(std::string itemID, std::string itemName, ItemType itemType, bool stackable);
	//Item markerTest("testItem1", "1x1", "Marker1", ItemType::Equipment, false);
	//markerTest.DisplayItem(); //tested good to this point

	//std::cout << "\n\n";


	////Objective(std::string ObjectiveID, std::string description, ObjectiveType objectiveType, std::string mapID, std::string targetItemID, int requiredCount, bool complete, std::string location);
	//Objective testObjective("testObj1", "Mark the truck", ObjectiveType::Plant, "factory", markerTest.GetItemID(), 3, false, "basement"); //testing with a plant because that requires an item, make item first, test objective after
	//testObjective.DisplayObjective(); //tested good to this point

	//std::cout << "\n\n";

	//testQuest.AddObjective(testObjective);
	//testQuest.DisplayQuest(); //tested good to this point

	//std::cout << "\n\n";

	////RaidPlan(std::string mapID, std::string mapName, std::vector<Quest> selectedQuests = {}, std::vector<Item> requiredQuestItems = {});
	//RaidPlan raidPlanTest("factoryID", "Factory");
	//raidPlanTest.DisplayRaidPlan(); //tested good to this point

	//std::cout << "\n\n";

	//raidPlanTest.AddQuest(testQuest);
	//raidPlanTest.DisplayRaidPlan();

	//std::cout << "\n\n";

	////creating a second quest to add to a raid plan
	//Quest testQuest2("quest2", "Test Quest 2", "Skier", 1);
	//Objective testObjective2("testObj1", "Mark the truck 2 ", ObjectiveType::Plant, "factory 2", markerTest.GetItemID(), 3, false, "basement 2");
	//testQuest2.AddObjective(testObjective2);

	//raidPlanTest.AddQuest(testQuest2);
	//raidPlanTest.DisplayRaidPlan();
	// +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++


	//THIS CHUNK OF CODE (ENDING WITH ++++++++) WAS AI GENERATED (ChatGPT) TO TEST THE API PORTION THAT AI ALSO WROTE
	//Initialize the CURL library
	//if (curl_global_init(CURL_GLOBAL_DEFAULT) != CURLE_OK)
	//{
	//	std::cerr << "CURL initialization failed.\n";
	//	return 1;
	//}

	//int result = 0;

	//try
	//{
	//	// Create the API object
	//	TarkovAPI api;

	//	// Download and save all API data
	//	api.RefreshData("dev/data");
	//}
	//catch (const std::exception& error)
	//{
	//	std::cerr << "Error: "
	//		<< error.what()
	//		<< std::endl;

	//	result = 1;
	//}

	//// Release resources used by the CURL library
	//curl_global_cleanup();

	//return result;
	//++++++++++++++++++++++++++++++++
	

	TarkovDataParser parser;
	parser.LoadData();
	std::vector<Quest> questVec = parser.GetQuests();

	std::cout << "QUEST LIST:\n";
	std::vector<Quest> completedQuestVec;
	std::vector<Quest> unacceptedIncompleteQuestVec;
	std::vector<Quest> acceptedIncompleteQuestVec;

	int counter = 0;
	for (auto& singleQuest : questVec) { //removed const because ill need ot modify objective completes throughout
		std::cout << singleQuest.GetQuestName() << " Completed Y/N?" << std::endl;
		char completedQuestChar;
		std::cin >> completedQuestChar;

		if(std::tolower(completedQuestChar) == 'y') {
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

	return 0;
}