#pragma once

#include "menu-defines.h"


namespace SSR
{

namespace MENU
{


void RegisterFUCKMenu();
struct SaveResMenu : FUCK::ITool
{

    const char* PluginName() const override { return "styyx-save-restrictions"; }
    const char* Name() const override { return Defines::GetSingleton().tit.mod_name.c_str(); }
    const char* Group() const override { return "Styyx Mods"; }
    void Draw() override;
    void OnOpen() override;
    void OnClose() override;


  private:
    void DrawSaveSettings();
    void DrawSystem();
    void DrawResetti();
    void ResetSettings();
    void LoadSettings();
    std::vector<std::string> diffi{
        "Everywhere", "Non-Dangerous Areas", "Exteriors", "Cities and Towsn", "Only Cities", "Only Inns and Temples",
    };

    std::vector<std::string> notif{
        "None",
        "Notification",
        "Message Box",
    };
    char _buffer[256]{};
};
inline SaveResMenu g_saverMenu;
} // namespace MENU

} // namespace SSR