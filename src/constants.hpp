#pragma once
#include <string>

/**
 * @brief Provides plugin-wide constants such as version, author, and UI labels.
 */
namespace Constants {
    // Version information
    inline const std::string VERSION = PLUGIN_VERSION_LABEL; // from buildspec.json via CMake
    inline const std::string AUTHOR = "Davi Be";
    inline const std::string VERSION_STRING = "Version " + VERSION + " by " + AUTHOR;

    // Social links
    inline const std::string GITHUB_URL = "https://github.com/DaviBe92/Autostarter";

    // Window properties
    inline const int DEFAULT_WINDOW_WIDTH = 760;
    inline const int DEFAULT_WINDOW_HEIGHT = 560;

    // UI text
    inline const std::string WINDOW_TITLE = "Autostarter Settings";
}
