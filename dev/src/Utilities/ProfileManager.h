#pragma once
#include "../Classes/PMC.h"
#include "../API/TarkovDataParser.h"
#include <string>
#include <vector>

bool SaveProfile(const PMC& profile, const std::string& saveLocation = "dev/src/Utilities/Profiles");

PMC LoadProfile(const TarkovDataParser& parser, const std::string& saveLocation = "dev/src/Utilities/Profiles"); //const std::string& profileName,

std::vector<std::string> GetProfileList(const std::string& saveLocation = "dev/src/Utilities/Profiles");

void DisplayProfileList(const std::string& saveLocation = "dev/src/Utilities/Profiles");


