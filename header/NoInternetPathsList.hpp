#pragma once

#include <iostream>
#include <vector>
#include <filesystem>
#include <unordered_map>
#include <set>

#include <JSONworker.hpp>

class NoInternetPaths {
public:
    const inline static std::string NO_INTERNET_KEY = "NO_INTERNET";

    const inline static std::string Win[] = {
        "C:\\Windows\\Temp",
        "$WIN_USERS$\\AppData\\Local\\Temp",
        "$WIN_USERS$\\AppData\\Local\\Temp\\Low",

        "$WIN_USERS$\\AppData\\Local\\Google\\Chrome\\User Data\\Default\\Code Cache",
        "$WIN_USERS$\\AppData\\Local\\BraveSoftware\\Brave-Browser\\User Data\\Default\\Cache",
        "$WIN_USERS$\\AppData\\Local\\Yandex\\YandexBrowser\\User Data\\Default\\Cache",


        "$WIN_USERS$\\AppData\\Local\\Adobe\\Acrobat\\DC\\Cache",
        "$WIN_USERS$\\AppData\\Local\\Steam\\appcache",
        "$WIN_USERS$\\AppData\\Local\\Epic Games\\Launcher\\Saved\\webcache",
        "$WIN_USERS$\\AppData\\Local\\Microsoft\\Office\\16.0\\OfficeFileCache",
        "$WIN_DIR$\\..\\$Recycle.Bin"
    };
    const inline static std::string Win_Extern[] = {
        "C:\\Windows",
        "C:\\Windows\\System32",
        "C:\\Windows\\SysWOW64",
        "C:\\Windows\\WinSxS",
        "C:\\Windows\\Boot",
        "C:\\Windows\\inf",
        "C:\\Windows\\Fonts",
        "C:\\Program Files",
        "C:\\Program Files (x86)",
        "C:\\Recovery",
        "C:\\Boot",
        "C:\\EFI"
    };

    const inline static std::string Linux[] = {

        "~/.cache",
        "~/.cache/google-chrome",  

        "/tmp",
        "/var/tmp",
        "/var/cache/apt/archives",

        "~/.steam/steam/appcache",
        "~/.local/share/Steam/appcache",
        "~/.config/TelegramDesktop/tdata/cache"

    };
    const inline static std::string Linux_Extern[] = {
        "/",
        "/bin",
        "/sbin",
        "/usr",
        "/lib",
        "/lib64",
        "/etc",
        "/boot",
        "/dev",
        "/proc",
        "/sys",
        "/var/lib",
        "/var/log",
        "/var/spool",
        "/boot/grub",
        "/boot/efi"
    };
    const inline static std::string MacOS[] = {

        "/tmp",
        "/private/var/tmp",

        "~/Library/Caches",
        "~/Library/Logs",
        "~/.cache",
        "~/Library/Caches/pip",
        "~/Library/Caches/npm",
        "~/Library/Caches/yarn",
        "~/Library/Caches/com.apple.dt.Xcode/Downloads",

        "~/Library/Caches/Google/Chrome",
        "~/Library/Caches/com.google.Chrome",
        "~/Library/Caches/Chromium",
        "~/Library/Caches/ru.yandex.desktop.yandex-browser",

        "~/Library/Application Support/Slack/Cache",
        "~/Library/Application Support/Slack/Service Worker/CacheStorage",
        "~/Library/Application Support/Code/Cache",
        "~/Library/Application Support/Code/CachedData",
        "~/Library/Application Support/Code/GPUCache",
        
        "~/Library/Caches/Homebrew",
        "~/Library/Caches/com.apple.Safari/WebKitCache"

    };
    const inline static std::string MacOS_Extern[] = {
        "/",
        "/System",
        "/System/Library",
        "/System/Volumes/Data/System",
        "/Applications",
        "/Library",
        "/usr",
        "/bin",
        "/sbin",
        "/etc",
        "/var",
        "/private/var/db",
        "/private/var/folders",
        "/dev",
        "/Volumes",
        "/cores",
        "/opt",
        "~/Library/Keychains",
        "~/Library/Accounts",
        "~/Library/Mail",
        "~/Library/Messages",
        "~/Library/Preferences",
        "~/Library/Application Support/MobileSync",
        "~/Library/Application Support/com.apple.TCC"
    };

    static JSONworker::PresetsPathsStruct GetOfflinePaths();
    static std::vector<std::filesystem::path> GetOfflineExternPaths();
};
