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
#include <hyprland/src/event/EventBus.hpp>
#include <hyprland/src/config/values/types/StringValue.hpp>
#undef private

inline HANDLE PHANDLE = nullptr;
inline SP<Config::Values::CStringValue> SPLASH_FILE_VALUE;

void reloadSplash() {
    if (!SPLASH_FILE_VALUE)
        return;

    const std::string splashFilePath = SPLASH_FILE_VALUE->value();

    if (splashFilePath.empty()) {
        g_pCompositor->setRandomSplash();
        return;
    }

    std::ifstream file(splashFilePath);
    if (!file.good()) {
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
        HyprlandAPI::addNotification(PHANDLE, "[custom-splashes] Splash file is empty: " + splashFilePath,
                                     CHyprColor{1.0, 0.2, 0.2, 1.0}, 5000);
        g_pCompositor->setRandomSplash();
        return;
    }

    std::random_device              dev;
    std::mt19937                    engine(dev());
    std::uniform_int_distribution<> distribution(0, lines.size() - 1);
    
    std::string splash = lines.at(distribution(engine));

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

    SPLASH_FILE_VALUE = SP<Config::Values::CStringValue>(new Config::Values::CStringValue(
        "plugin:custom-splashes:splash_file", "Path to the file containing custom splash texts, one per line", ""));
    if (!HyprlandAPI::addConfigValueV2(PHANDLE, SPLASH_FILE_VALUE)) {
        HyprlandAPI::addNotification(PHANDLE, "[custom-splashes] Failed to register config value.",
                                     CHyprColor{1.0, 0.2, 0.2, 1.0}, 5000);
        throw std::runtime_error("[custom-splashes] Failed to register config value");
    }

    static auto P = Event::bus()->m_events.config.reloaded.listen([&] {
        reloadSplash();
    });

    reloadSplash();

    return {"custom-splashes", "A Hyprland plugin that allows users to load custom splash texts from a specified file.", "BigBrainRobin29", "1.0"};
}

APICALL EXPORT void PLUGIN_EXIT() {
    g_pCompositor->setRandomSplash();
}