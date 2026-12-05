#include <iostream>
#include <argparse/argparse.hpp>
#include <JSONworker.hpp>
#include <Folderworker.hpp>
#include <Interactive.hpp>
#include <RequestWorker.hpp>
#include <NoInternetPathsList.hpp>

//Константные значения для программы
const std::string repository_releases_url = "https://github.com/SG123it/CacheCleaner/releases";
const std::string PresetFileUrlStandart = "https://raw.githubusercontent.com/SG123it/CacheCleaner/refs/heads/main/dependencies/presets.json";
const std::string ExternListUrlStandart = "https://raw.githubusercontent.com/SG123it/CacheCleaner/refs/heads/main/dependencies/ExternList.json";
const std::string VersionFileUrlStandart = "https://raw.githubusercontent.com/SG123it/CacheCleaner/refs/heads/main/version.txt";
//Макросы определены в CMAKELISTS
const std::string PROGRAM_NAME = ProgramName;
const std::string PROGRAM_DESCRIPTION = ProgramDescription;
const std::string PROGRAM_VERSION = VERSION;
// Это главная функция, здесь происходит парсинг аргументов и последующий запуск программы
int main(int argc, char* argv[]) {

    //Unordered map для хранения путей ; [категория, вектор путей<fs::path>]
    std::unordered_map<std::string, std::vector<std::filesystem::path>> all_categories;

    //Сохранение всех ключей в отдельный вектор для получения доступа к unordered_map выше
    std::set<std::string> categories_keys;

    //Вектор для хранения путей которые нельзя чистить
    std::vector<std::filesystem::path> ExternList;

    //Работа с аргументами
    //---------------------  
    argparse::ArgumentParser program(PROGRAM_NAME,PROGRAM_VERSION);
    program.add_description(PROGRAM_DESCRIPTION);
    program.add_argument("--fast", "-f")
    .help("quickly clean files without user paths")
    .flag();

    program.add_argument("--verbose_result", "-vr")
    .help("Outputs the result in an expanded form.")
    .flag();

    program.add_argument("--DryRunOnly", "-dro")
    .help("Scan folders without subsequent cleanup.")
    .flag();

    program.add_argument("--disable_Scan", "-ds")
    .help("Disable category scanning.")
    .flag();

    program.parse_args(argc, argv);
    bool FAST_FLAG = program["--fast"] == true;
    bool VERBOSE_RESULT_FLAG = program["--verbose_result"] == true;
    bool DRY_RUN_ONLY_FLAG = program["--DryRunOnly"] == true;
    bool DISABLE_SCAN_FLAG = program["--disable_Scan"] == true;
    //---------------------
    //Вывод информации и скачка недостающих файлов

    std::cout << PROGRAM_DESCRIPTION << std::endl;
    std::cout << "VERSION: " << PROGRAM_VERSION << "\n\n";

    if (!FAST_FLAG && !DRY_RUN_ONLY_FLAG) {
        std::cout << "Checking for updates...\n";
        //Если доступна новая версия
        if (RequestWorker::CheckProgramUpdates(VersionFileUrlStandart, std::stof(PROGRAM_VERSION))) {
            std::cout << "\nHey! New version available! Learn more at: " << repository_releases_url << std::endl;
        }
        else {
            std::cout << "Latest version!\n\n";
        }
    }

    
    //Хранит контент(текст) preset файла
    //Формат: состояние запроса и контент
    std::pair<bool, std::string> PresetFile_Content;

    std::cout << "Downloading preset file content from repository...\n";
    { // Отдельная группа для последующей очистки данных
        std::pair<bool, std::string> temp = RequestWorker::DownloadContent(PresetFileUrlStandart);
        PresetFile_Content.first = temp.first;
        PresetFile_Content.second = ( temp.first ? temp.second : std::string());

        if (!PresetFile_Content.first) { //Условие если не удалось получить контент с preset файла
            const std::string NO_INTERNET_KEY = "NO_INTERNET";
            #if defined(_WIN32)
                categories_keys.insert(NO_INTERNET_KEY);
                for (auto el : NoInternetPaths::Win) {
                    all_categories[NO_INTERNET_KEY].push_back(std::filesystem::path(el));
                }
            #endif
            #if defined(__linux__)
                categories_keys.insert(NO_INTERNET_KEY);
                for (auto el : NoInternetPaths::Linux) {
                    all_categories[NO_INTERNET_KEY].push_back(std::filesystem::path(el));
                }
            #endif

        }

    }


    //Хранит контент(текст) Extern листа
    //Формат: состояние запроса и контент
    std::pair<bool, std::string> ExternList_Content;

    if (!FAST_FLAG && !DRY_RUN_ONLY_FLAG) {
        std::cout << "Downloading Extern list content from repository...\n";
        std::pair<bool, std::string> temp = RequestWorker::DownloadContent(ExternListUrlStandart);
        ExternList_Content.first = temp.first;
        ExternList_Content.second = ( temp.first ? temp.second : std::string());
    
    if (!ExternList_Content.first && (!FAST_FLAG && !DRY_RUN_ONLY_FLAG)) { //Условие если не удалось получить контент с extern листа
        #if defined(_WIN32)
            for (auto el : NoInternetPaths::Win_Extern) ExternList.push_back(el);
        #endif
        #if defined(__linux__)
            for (auto el : NoInternetPaths::Linux_Extern) ExternList.push_back(el);
        #endif
    }
    else if (!FAST_FLAG && !DRY_RUN_ONLY_FLAG && ExternList_Content.first) {
        ExternList = JSONworker::get_ExternListPaths(ExternList_Content.second);
    }
    
    }

    if (!FAST_FLAG && !DRY_RUN_ONLY_FLAG) {

        char action = interactiveLogic::input<char>("Do you want to change paths?\nY - yes | N - no\n\n> ");

        if (action == 'Y' || action == 'y') {
            //Шаг [1/4] предварительное редактирование preset файла и получение путей из него
            //------------------------------------
            if (PresetFile_Content.first) {
                PresetFile_Content.second = interactiveLogic::DANGER_EditPresetContentAsk(PresetFile_Content.second);
            }

            //Шаг [2/4] Уточнение пользовательских путей и сохранение 
            //------------------------------------
            
            //Вектор с пользовательскими путями. Если включён флаг FAST интерактивная часть просто пропускается а вектор остаётся пустым
            std::vector<std::filesystem::path> UserPaths = interactiveLogic::UserPathsAsk();
            if (!JSONworker::set_UserPaths(UserPaths)) std::cout << "\nUnable to save user paths!";

            //Добавление пользовательских категорий в общий вектор all_categories
            categories_keys.insert("UserPaths");
            for (auto el : UserPaths) all_categories["UserPaths"].push_back(el);
        }    
    }

    if (!DISABLE_SCAN_FLAG) {
        //Шаг [3/4] Сканирование
        //------------------------------------

        for (auto el : JSONworker::get_PresetPaths(PresetFile_Content.second)) {
            categories_keys.insert(el.first);
            all_categories[el.first].push_back(el.second);
        }

        std::cout << "Preview of total size: \n\n";
        int total_size = 0;
        for (auto catetogy : categories_keys) {
            int size = 0; //МБ
            for (auto path : all_categories[catetogy]) {
                size += Folderworker::GetFolderSize(path);
            }
            std::cout << "Category " << catetogy << " - " << size << "MB" << std::endl;
            total_size += size;
        }
        std::cout << "\nTotal size: " << total_size << "MB" <<  std::endl;

        if (DRY_RUN_ONLY_FLAG) {
            std::cout << "\n\nPress any key to exit...";
            std::cin.get();

            return 0;
        }
    }
    //Шаг [4/4] Запуск очистки
    //------------------------------------
    if(!FAST_FLAG) { //Отключение подтверждение с флагом FAST
        std::cout << "\nPress any key to start cleaning...\n";
        std::cin.get();
    }

    //Вектор пар для хранения выполнения всех результатов
    std::vector<std::pair<bool, std::filesystem::path>> all_results;

    //Вес всех удалённых файлов в мб
    int total_removed_mb = 0;

    //Прохождение по всем ключам к категориям
    for (auto catetogy : categories_keys) {
        //Вес удалённых файлов в категории в мб
        unsigned long long int deleted_mb = 0;

        //Прохождение по всем путям из вектора с категориями
        for (auto path : all_categories[catetogy]) {
            unsigned long long int before_size = 0;
            unsigned long long int after_size = 0;

            try {
                //Вектор пар для временного хранения результатов. В дальнейшем всё копируется в all_results
                std::vector<std::pair<bool, std::filesystem::path>> temp_result;

                before_size = Folderworker::GetFolderSize(path);

                temp_result = Folderworker::RecursiveFolderDelete(path, ExternList);
                
                after_size = Folderworker::GetFolderSize(path);

                deleted_mb += (before_size - after_size);
                total_removed_mb += (before_size - after_size);

                all_results.insert(all_results.end(), temp_result.begin(), temp_result.end());
            }
            catch(...) {
                continue;
            }
        }

        std::cout << std::endl << catetogy << " : " << "Deleted: " << deleted_mb << "mb" << "\n";
    }

    std::cout << "\n---------------\n";
    std::cout << "The cleaning has been successfully completed.\n";
    std::cout << "Total cleaned: " << total_removed_mb << " MB\n";

    unsigned int count = all_results.size();
    if (VERBOSE_RESULT_FLAG) {
        std::cout << "\n\nVERBOSE RESULT: " << "Total elements - " << count << std::endl;
        for (int i = 0; i < count; i++) {
            std::cout << i + 1 << " " << (all_results[i].first ? "OK" : "BAD") << " : " << all_results[i].second.string() << std::endl;
        }
    }
    else {
        unsigned int OK_count = 0;
        unsigned int BAD_count = 0;
        
        for (int i = 0; i < count; i++) {
            if (all_results[i].first) OK_count++;
            else BAD_count++;
        }

        std::cout << "\n----------------\n";
        std::cout << "| OK = " << OK_count << " | BAD = " << BAD_count;
        std::cout << "\n----------------\n";
        std::cout << "If you want to see VERBOSE result please rerun program with \"--VR\" argument\n";
    }
    
    if (!FAST_FLAG) { //Отключение нажатие на кнопку после завершения с флагом FAST
        std::cout << "\n\nPress any key to exit...";
        std::cin.get();
    }
    return 0;
}