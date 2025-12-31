#include <any>
#include <sstream>
#include <chrono>
#include <string>
#include <vector>
#include <memory>
#include <fstream>
#include <random>
#include <iostream>

#define private public
#include <hyprland/src/plugins/PluginAPI.hpp>
#include <hyprland/src/Compositor.hpp>
#undef private

inline HANDLE PHANDLE = nullptr;

void reloadSplash() {
    static auto* const SPLASH_FILE = (Hyprlang::STRING const*) HyprlandAPI::getConfigValue(PHANDLE, "plugin:custom-splashes:splash_file")->getDataStaticPtr();
    const std::string splashFilePath(*SPLASH_FILE);

    if (splashFilePath.empty()) {
        std::cout << "[custom-splashes] No splash file specified, using random splash." << std::endl;
        g_pCompositor->setRandomSplash();
        return;
    }

    std::ifstream file(splashFilePath);
    if (!file.good()) {
        std::cout << "[custom-splashes] Splash file not found: " << splashFilePath << ", using random splash." << std::endl;
        HyprlandAPI::addNotification(PHANDLE, "[custom-splashes] Splash file not found: " + splashFilePath,
                                     CHyprColor{1.0, 0.2, 0.2, 1.0}, 5000);
        g_pCompositor->setRandomSplash();
        return;
    }

    std::vector<std::string> lines;
    while (file.peek() != std::ifstream::traits_type::eof()) {
        std::string line;
        std::getline(file, line);
        if (!line.empty()) {
            lines.push_back(line);
        }
    }

    if (lines.empty()) {
        std::cout << "[custom-splashes] Splash file is empty: " << splashFilePath << ", using random splash." << std::endl;
        g_pCompositor->setRandomSplash();
        return;
    }

    std::random_device              dev;
    std::mt19937                    engine(dev());
    std::uniform_int_distribution<> distribution(0, lines.size() - 1);
    
    std::string splash = lines.at(distribution(engine));

    std::cout << "[custom-splashes] Loaded splash: " << splash << std::endl;

    g_pCompositor->m_currentSplash = splash;
}

APICALL EXPORT std::string PLUGIN_API_VERSION() {
    return HYPRLAND_API_VERSION;
}

APICALL EXPORT PLUGIN_DESCRIPTION_INFO PLUGIN_INIT(HANDLE handle) {
    PHANDLE = handle;

    const std::string COMPOSITOR_HASH = __hyprland_api_get_hash();
    const std::string CLIENT_HASH = __hyprland_api_get_client_hash();

    if (COMPOSITOR_HASH != CLIENT_HASH) {
        HyprlandAPI::addNotification(PHANDLE, "[custom-splashes] Mismatched headers! Can't proceed.",
                                     CHyprColor{1.0, 0.2, 0.2, 1.0}, 5000);
        throw std::runtime_error("[custom-splashes] Version mismatch");
    }

    HyprlandAPI::addConfigValue(PHANDLE, "plugin:custom-splashes:splash_file", Hyprlang::STRING(""));

    static auto P = HyprlandAPI::registerCallbackDynamic(PHANDLE, "configReloaded", [&](void* self, SCallbackInfo& info, std::any data) {
        reloadSplash();
    });

    reloadSplash();

    std::cout << "[custom-splashes] Plugin initialized." << std::endl;

    HyprlandAPI::addNotification(PHANDLE, "[custom-splashes] Plugin initialized.", CHyprColor{0.2, 1.0, 0.2, 1.0}, 3000);

    return {"custom-splashes", "A Hyprland plugin that allows users to load custom splash texts from a specified file.", "BigBrainRobin29", "1.0"};
}

APICALL EXPORT void PLUGIN_EXIT() {
    g_pCompositor->setRandomSplash();
}