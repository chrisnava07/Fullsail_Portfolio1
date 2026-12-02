#include "TarkovAPI.h"

#include <curl/curl.h>
#include <iostream>
#include <fstream>
#include <filesystem>
#include <stdexcept>
#include <memory>

//THIS ENTIRE CLASS WAS GENERATED USING AI (ChatGPT)
//API calls and parsing are, I feel, outside of the scope of this course and I've opted
//to utilize the allowance of API in the first 2 weeks to offload this task to AI

// ==================================================
// CONSTRUCTORS
// ==================================================

TarkovAPI::TarkovAPI()
    : baseURL{ "https://json.tarkov.dev/" },
    gameMode{ "regular" }
{
}

TarkovAPI::TarkovAPI(const std::string& gameMode)
    : baseURL{ "https://json.tarkov.dev/" },
    gameMode{ "regular" }
{
    SetGameMode(gameMode);
}


// ==================================================
// GETTERS AND SETTERS
// ==================================================

void TarkovAPI::SetGameMode(const std::string& newGameMode)
{
    if (newGameMode == "regular" || newGameMode == "pve")
    {
        gameMode = newGameMode;
    }
    else
    {
        throw std::invalid_argument("Invalid Tarkov game mode.");
    }
}

std::string TarkovAPI::GetGameMode() const
{
    return gameMode;
}


// ==================================================
// API COMMUNICATION
// ==================================================

// Receives incoming chunks of data from libcurl
// and appends them to the response string.

size_t TarkovAPI::WriteCallback(
    char* contents,
    size_t size,
    size_t nmemb,
    void* userData)
{
    size_t totalSize = size * nmemb;

    std::string* response =
        static_cast<std::string*>(userData);

    try
    {
        response->append(contents, totalSize);
        return totalSize;
    }
    catch (...)
    {
        return 0;
    }
}


// Sends an HTTP GET request to the Tarkov API
// and returns the response as a string.

std::string TarkovAPI::SendRequest(
    const std::string& endpoint) const
{
    // Create a CURL handle with automatic memory cleanup
    std::unique_ptr<CURL, decltype(&curl_easy_cleanup)>
        curl(curl_easy_init(), &curl_easy_cleanup);

    if (!curl)
    {
        throw std::runtime_error("Failed to initialize CURL.");
    }

    std::string response;

    // Construct the complete API URL
    std::string url = baseURL + gameMode + "/" + endpoint;

    // Set the destination URL
    curl_easy_setopt(
        curl.get(),
        CURLOPT_URL,
        url.c_str()
    );

    // Specify the function that receives incoming data
    curl_easy_setopt(
        curl.get(),
        CURLOPT_WRITEFUNCTION,
        &TarkovAPI::WriteCallback
    );

    // Specify where the incoming data should be stored
    curl_easy_setopt(
        curl.get(),
        CURLOPT_WRITEDATA,
        &response
    );

    // Allow HTTP redirects
    curl_easy_setopt(
        curl.get(),
        CURLOPT_FOLLOWLOCATION,
        1L
    );

    // Maximum time allowed to establish a connection
    curl_easy_setopt(
        curl.get(),
        CURLOPT_CONNECTTIMEOUT,
        15L
    );

    // Maximum time allowed for the entire request
    curl_easy_setopt(
        curl.get(),
        CURLOPT_TIMEOUT,
        120L
    );

    // Identify the application making the request
    curl_easy_setopt(
        curl.get(),
        CURLOPT_USERAGENT,
        "TarkovRaidAssistant/0.1"
    );

    // Enable supported response compression
    curl_easy_setopt(
        curl.get(),
        CURLOPT_ACCEPT_ENCODING,
        ""
    );

    // Execute the HTTP request
    CURLcode result = curl_easy_perform(curl.get());

    // Retrieve the HTTP response code
    long httpCode = 0;

    curl_easy_getinfo(
        curl.get(),
        CURLINFO_RESPONSE_CODE,
        &httpCode
    );

    // Check for networking errors
    if (result != CURLE_OK)
    {
        throw std::runtime_error(
            std::string("API request failed: ") +
            curl_easy_strerror(result)
        );
    }

    // Check for HTTP errors
    if (httpCode != 200)
    {
        throw std::runtime_error(
            "HTTP Error: " + std::to_string(httpCode)
        );
    }

    return response;
}


// Converts the API response string into a JSON object.

nlohmann::json TarkovAPI::PullData(
    const std::string& endpoint) const
{
    std::string response = SendRequest(endpoint);

    nlohmann::json data =
        nlohmann::json::parse(response);

    return data;
}


// ==================================================
// API DATA PULLS
// ==================================================

nlohmann::json TarkovAPI::GetItems() const
{
    return PullData("items");
}

nlohmann::json TarkovAPI::GetQuests() const
{
    return PullData("tasks");
}

nlohmann::json TarkovAPI::GetMaps() const
{
    return PullData("maps");
}

nlohmann::json TarkovAPI::GetTraders() const
{
    return PullData("traders");
}


// ==================================================
// ENGLISH TRANSLATION DATA PULLS
// ==================================================

nlohmann::json TarkovAPI::GetItemTranslations() const
{
    return PullData("items_en");
}

nlohmann::json TarkovAPI::GetQuestTranslations() const
{
    return PullData("tasks_en");
}

nlohmann::json TarkovAPI::GetMapTranslations() const
{
    return PullData("maps_en");
}

nlohmann::json TarkovAPI::GetTraderTranslations() const
{
    return PullData("traders_en");
}


// ==================================================
// LOCAL FILE MANAGEMENT
// ==================================================

// Saves a JSON object to a local file.

void TarkovAPI::SaveJSON(
    const nlohmann::json& data,
    const std::string& filename)
{
    std::ofstream fout(filename);

    if (!fout.is_open())
    {
        throw std::runtime_error(
            "Unable to open file: " + filename
        );
    }

    // Convert JSON into formatted text
    fout << data.dump(4);

    if (!fout)
    {
        throw std::runtime_error(
            "Unable to write file: " + filename
        );
    }

    fout.close();

    if (!fout)
    {
        throw std::runtime_error(
            "Unable to finish writing file: " + filename
        );
    }
}


// Loads a locally stored JSON file.

nlohmann::json TarkovAPI::LoadJSON(
    const std::string& filename)
{
    std::ifstream fin(filename);

    if (!fin.is_open())
    {
        throw std::runtime_error(
            "Unable to open file: " + filename
        );
    }

    nlohmann::json data;

    fin >> data;

    fin.close();

    return data;
}


// ==================================================
// REFRESH ALL API DATA
// ==================================================

// Downloads all required API data and saves it locally.
// PvP and PvE data are stored in separate directories.

void TarkovAPI::RefreshData(
    const std::string& directory) const
{
    std::string path = directory + "/" + gameMode + "/";

    // Create the directories if they do not exist
    std::filesystem::create_directories(path);

    std::cout << "\n=== Tarkov API Data Refresh ===\n";
    std::cout << "Game Mode: " << gameMode << std::endl;
    std::cout << "Directory: " << path << std::endl;
    std::cout << std::endl;

    // Items
    std::cout << "Downloading items...\n";

    SaveJSON(
        GetItems(),
        path + "items.json"
    );

    // Item translations
    std::cout << "Downloading item translations...\n";

    SaveJSON(
        GetItemTranslations(),
        path + "items_en.json"
    );

    // Quests
    std::cout << "Downloading quests...\n";

    SaveJSON(
        GetQuests(),
        path + "quests.json"
    );

    // Quest translations
    std::cout << "Downloading quest translations...\n";

    SaveJSON(
        GetQuestTranslations(),
        path + "quests_en.json"
    );

    // Maps
    std::cout << "Downloading maps...\n";

    SaveJSON(
        GetMaps(),
        path + "maps.json"
    );

    // Map translations
    std::cout << "Downloading map translations...\n";

    SaveJSON(
        GetMapTranslations(),
        path + "maps_en.json"
    );

    // Traders
    std::cout << "Downloading traders...\n";

    SaveJSON(
        GetTraders(),
        path + "traders.json"
    );

    // Trader translations
    std::cout << "Downloading trader translations...\n";

    SaveJSON(
        GetTraderTranslations(),
        path + "traders_en.json"
    );

    std::cout << "\nData refresh complete.\n";

    std::cout << "Files saved to: "
        << std::filesystem::absolute(path).string()
        << std::endl;
}