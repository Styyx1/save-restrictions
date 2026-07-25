#pragma once
#include <configs/config.h>
#include <cstdint>
#include <st-fui.h>

namespace SSR
{

struct TITLE
{
    std::string mod_name;
    std::string settings_name;
    std::string system_name;
    std::string reset_name;
};

struct LAB
{

    std::string disable_saves_in_combat;
    std::string tie_to_difficulty;
    std::string saving_requires_sitting;
    std::string save_difficulty;
    std::string save_notify_variant;
    std::string temporary_save_time;
    std::string temporary_save_message;
};
struct HELP
{
    std::string disable_saves_in_combat;
    std::string tie_to_difficulty;
    std::string saving_requires_sitting;
    std::string save_difficulty;
    std::string save_notify_variant;
    std::string temporary_save_time;
    std::string temporary_save_message;
};
struct VAR
{
    bool disable_saves_in_combat;
    bool tie_to_difficulty;
    bool saving_requires_sitting;
    uint32_t save_difficulty;
    uint32_t save_notify_variant;
    float temporary_save_time;
    std::string temporary_save_message;
};

struct Defines
{
    static Defines& GetSingleton()
    {
        static Defines instance;
        return instance;
    }
    ~Defines() = default;
    // members
    LAB label;
    HELP tool;
    VAR var;
    TITLE tit;


  private:
    Defines(const Defines&)            = delete;
    Defines& operator=(const Defines&) = delete;
    Defines(Defines&&)                 = delete;
    Defines& operator=(Defines&&)      = delete;
    Defines()
    {
        tit.mod_name      = "$SSR_MODNAME"_T;
        tit.settings_name = "$SSR_SETTINGS"_T;
        tit.system_name   = "$SSR_SYSTEM"_T;
        tit.reset_name    = "$SSR_RESET"_T;

        label.disable_saves_in_combat = "$SSR_DISABLEINCOMBAT"_T;
        label.save_difficulty         = "$SSR_SAVEDIFFICULTY"_T;
        label.save_notify_variant     = "$SSR_NOTIFYVARIANT"_T;
        label.temporary_save_message  = "$SSR_TEMPSAVEMSG"_T;
        label.saving_requires_sitting = "$SSR_REQUIRESITTING"_T;
        label.temporary_save_time     = "$SSR_TEMPSAVETIME"_T;
        label.tie_to_difficulty       = "$SSR_TIEDIFFICULTY"_T;

        tool.disable_saves_in_combat = "$SSR_HELP_DISABLEINCOMBAT"_T;
        tool.save_difficulty         = "$SSR_HELP_SAVEDIFFICULTY"_T;
        tool.save_notify_variant     = "$SSR_HELP_NOTIFYVARIANT"_T;
        tool.temporary_save_message  = "$SSR_HELP_TEMPSAVEMSG"_T;
        tool.saving_requires_sitting = "$SSR_HELP_REQUIRESITTING"_T;
        tool.temporary_save_time     = "$SSR_HELP_TEMPSAVETIME"_T;
        tool.tie_to_difficulty       = "$SSR_HELP_TIEDIFFICULTY"_T;

        var.disable_saves_in_combat = CONFIG::disable_saves_in_combat.GetValue();
        var.tie_to_difficulty       = CONFIG::tie_to_difficulty.GetValue();
        var.saving_requires_sitting = CONFIG::saving_requires_sitting.GetValue();
        var.save_difficulty         = CONFIG::save_difficulty.GetValue();
        var.save_notify_variant     = CONFIG::save_notify_variant.GetValue();
        var.temporary_save_time     = CONFIG::temporary_save_time.GetValue();
        var.temporary_save_message  = CONFIG::temporary_save_message.GetValue();
    }
};

} // namespace SSR