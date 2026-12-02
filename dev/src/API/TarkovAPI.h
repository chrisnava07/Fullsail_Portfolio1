#pragma once

#include <string>
#include <nlohmann/json.hpp>

//THIS ENTIRE CLASS WAS GENERATED USING AI (ChatGPT)
//API calls and parsing are, I feel, outside of the scope of this course and I've opted
//to utilize the allowance of API in the first 2 weeks to offload this task to AI

class TarkovAPI {

private:

    std::string baseURL;
    std::string gameMode;

    static size_t WriteCallback(
        char* contents,
        size_t size,
        size_t nmemb,
        void* userData
    );

    std::string SendRequest(
        const std::string& endpoint
    ) const;

    nlohmann::json PullData(
        const std::string& endpoint
    ) const;

public:

    // Constructors
    TarkovAPI();
    TarkovAPI(const std::string& gameMode);

    // Game mode
    void SetGameMode(const std::string& gameMode);
    std::string GetGameMode() const;

    // API data pulls
    nlohmann::json GetItems() const;
    nlohmann::json GetQuests() const;
    nlohmann::json GetMaps() const;
    nlohmann::json GetTraders() const;

    // English translations
    nlohmann::json GetItemTranslations() const;
    nlohmann::json GetQuestTranslations() const;
    nlohmann::json GetMapTranslations() const;
    nlohmann::json GetTraderTranslations() const;

    // Local file management
    static void SaveJSON(
        const nlohmann::json& data,
        const std::string& filename
    );

    static nlohmann::json LoadJSON(
        const std::string& filename
    );

    // Download all required data
    void RefreshData(
        const std::string& directory = "dev/data"
    ) const;
};

