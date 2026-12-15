#pragma once
#include <string>

using namespace std;

class ConfigManager {
private:
    int languageIndex;
    int resolutionIndex;
    bool fullscreen;
    bool vsync;
    float mouseSensitivity;
    float fov;

    ConfigManager();

    string extractTagValue(const string& line, const string& tag);

public:
    static ConfigManager& getInstance();

    bool loadFromFile(const string& filepath);

    void saveToFile(const string& filepath);

    int getLanguageIndex() const;
    void setLanguageIndex(int val);

    int getResolutionIndex() const;
    void setResolutionIndex(int val);

    bool isFullscreen() const;
    void setFullscreen(bool val);

    bool isVsync() const;
    void setVsync(bool val);

    float getMouseSensitivity() const;
    void setMouseSensitivity(float val);

    float getFov() const;
    void setFov(float val);
};