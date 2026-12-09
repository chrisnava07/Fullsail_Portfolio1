#pragma once
#include "../Classes/PMC.h"
#include <iostream>



void ClearScreen();
void DisplayMainMenu();
void DisplayQuests(const PMC&);
void DisplayObjectives(const PMC& activeProfile, const std::string& questID);