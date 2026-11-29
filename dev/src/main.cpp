#pragma once
#include <string>
#include <iostream>
#include "../src/Classes/RaidPlan.h"


int main(){

	//Quest(std::string questID, std::string questName, std::string traderName, int requiredLevel, std::vector<Objective> objectives = {}); //objectives are optional
	Quest testQuest("quest1", "Test Quest 1", "Propor", 1);
	testQuest.DisplayQuest(); // tested good to this point

	//Item(std::string itemID, std::string itemName, ItemType itemType, bool stackable);
	Item markerTest("testItem1", "1x1", "Marker1", ItemType::Equipment, false);
	markerTest.DisplayItem();


	//Objective(std::string ObjectiveID, std::string description, ObjectiveType objectiveType, std::string mapID, std::string targetItemID, int requiredCount, bool complete, std::string location);
	//Objective testObjective("testObj1", "Mark the truck", ObjectiveType::Plant, "factory", marker.getItemID(), 3, false, "basement") //testing with a plant because that requires an item, make item first, test objective after

	//testQuest.AddObjective()

	return 0;
}