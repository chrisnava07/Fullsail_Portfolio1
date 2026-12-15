#pragma once
#include "../Classes/PMC.h"
#include <string>
#include <vector>

bool SaveProfile(const PMC& profile, const std::string& saveLocation = "dev/src/Utilities/Profiles");

PMC LoadProfile(const std::string& profileName, const std::string& saveLocation = "dev/src/Utilities/Profiles");

std::vector<std::string> GetProfileList(const std::string& saveLocation = "dev/src/Utilities/Profiles");

void DisplayProfileList(const std::string& saveLocation = "dev/src/Utilities/Profiles");


