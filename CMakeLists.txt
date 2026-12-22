set(P_NAME "CacheCleaner")
set(P_DESCRIPTION "CacheCleaner - console utility for clean usused trash files.Learn More at: https://github.com/SG123it/CacheCleaner")
set(P_VER 1.5)

file(WRITE "version.txt" "${P_VER}")

cmake_minimum_required(VERSION 3.10...3.30)
project(${P_NAME} VERSION ${P_VER})

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets Network)
qt_standard_project_setup()

set(SRC
    "src/main.cpp"
    "src/JSONworker.cpp"
    "src/Folderworker.cpp"
    "src/Interactive.cpp"
    # src/RequestWorker.cpp не используется Qt UI: загрузка пресетов идёт через Qt Network
)
include_directories(
    "header"
    "include/argparse-master/include"
    "include/json-master/single_include"
)

add_subdirectory(UI)

qt_add_executable(${P_NAME}
    WIN32 MACOSX_BUNDLE
    ${SRC}
)
target_link_libraries(${P_NAME} PUBLIC
    UI
    Qt::Core
    Qt::Widgets
    Qt::Network
)

target_compile_definitions(${P_NAME} PRIVATE VERSION="${P_VER}")
target_compile_definitions(${P_NAME} PRIVATE ProgramName="${P_NAME}")
target_compile_definitions(${P_NAME} PRIVATE ProgramDescription="${P_DESCRIPTION}")

install(TARGETS ${P_NAME}
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET ${P_NAME}
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
