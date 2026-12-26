#pragma once
#include <iostream>
#include <filesystem>
#include <vector>
#include <fstream>
#include <iomanip>
#include <nlohmann/json.hpp>
#include <set>

class JSONworker {
private:
    //Стандартный путь до файла с заранее заготовленными путями
    inline static const std::filesystem::path DefaultPreset_Filename = "presets.json";

    //Стандартный путь до файла с путями пользователя
    inline static const std::filesystem::path DefaultUserpaths_Filename = "UserPaths.json";

    //Стандартный путь до файла путями которые категорически нельзя удалять(Extern list)
    inline static const std::filesystem::path DefaultExternList_Filename = "ExternList.json";
public:
    //Получить пути preset файла из контента запроса
    static std::vector<std::pair<std::string, std::filesystem::path>> get_PresetPaths(const std::string MSG_Content);
    //Получить пути preset файла из контента запроса
    static std::vector<std::filesystem::path> get_ExternListPaths(const std::string MSG_Content);

    static std::vector<std::filesystem::path> get_UserPaths();
    static bool set_UserPaths(std::vector<std::filesystem::path> List);

    static std::filesystem::path Get_DefaultPreset_Filename() {
        return DefaultPreset_Filename;
    }
    static std::filesystem::path Get_DefaultUserpaths_Filename() {
        return DefaultUserpaths_Filename;
    }

    struct PresetsPathsStruct {
            std::unordered_map<std::string, std::vector<std::filesystem::path>> all_categories;
            std::set<std::string> categories_keys;
    };

};