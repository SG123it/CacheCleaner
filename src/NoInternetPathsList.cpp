#include "NoInternetPathsList.hpp"

JSONworker::PresetsPathsStruct NoInternetPaths::GetOfflinePaths()
{
    JSONworker::PresetsPathsStruct Return_data;
    Return_data.categories_keys.insert(NO_INTERNET_KEY);
    #if defined(_WIN32)
        for (const auto &el : NoInternetPaths::Win)
            Return_data.all_categories[NoInternetPaths::NO_INTERNET_KEY].push_back(std::filesystem::path(el));
    #elif defined(__linux__)
        for (const auto &el : NoInternetPaths::Linux)
            Return_data.all_categories[NoInternetPaths::NO_INTERNET_KEY].push_back(std::filesystem::path(el));
    #elif defined(__APPLE__)
        for (const auto &el : NoInternetPaths::MacOS)
            Return_data.all_categories[NoInternetPaths::NO_INTERNET_KEY].push_back(std::filesystem::path(el));
    #endif

    return Return_data;
}

std::vector<std::filesystem::path> NoInternetPaths::GetOfflineExternPaths()
{
    std::vector<std::filesystem::path> Return_data;
    #if defined(_WIN32)
        for (const auto &el : NoInternetPaths::Win_Extern)
            Return_data.push_back(std::filesystem::path(el));
        #elif defined(__linux__)
            for (const auto &el : NoInternetPaths::Linux_Extern)
                Return_data.push_back(std::filesystem::path(el));
        #elif defined(__APPLE__)
            for (const auto &el : NoInternetPaths::MacOS_Extern)
                Return_data.push_back(std::filesystem::path(el));
        #endif

    return Return_data;
}
