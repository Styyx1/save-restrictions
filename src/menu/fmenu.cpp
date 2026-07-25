#include "fmenu.h"

#include "API/FUCK_API.h"
#include "configs/config.h"
#include "imgui.h"
#include "menu/menu-defines.h"

namespace SSR
{


void MENU::SaveResMenu::Draw()
{
    auto& def = Defines::GetSingleton();

    if (FUCK::CollapsingHeader(def.tit.settings_name.c_str(), ImGuiTreeNodeFlags_DefaultOpen))
    {
        DrawSaveSettings();
    }
    if (FUCK::CollapsingHeader(def.tit.system_name.c_str(), ImGuiTreeNodeFlags_DefaultOpen))
    {
        DrawSystem();
    }
}
void MENU::SaveResMenu::OnOpen()
{
    LoadSettings();
}
void MENU::SaveResMenu::OnClose()
{
    auto& defines = Defines::GetSingleton();
    CONFIG::temporary_save_message.SetValue(defines.var.temporary_save_message);
    CONFIG::UpdateSetting(true);
}


void MENU::SaveResMenu::DrawSaveSettings()
{

    auto& defines = Defines::GetSingleton();

    // Menu title
    FUCKUtil::GreenTitleText(defines.tit.settings_name);

    // bools
    FUCKUtil::Checkbox(defines.label.disable_saves_in_combat.c_str(), defines.var.disable_saves_in_combat,
                       CONFIG::disable_saves_in_combat, defines.tool.disable_saves_in_combat.c_str());

    FUCKUtil::Checkbox(defines.label.tie_to_difficulty.c_str(), defines.var.tie_to_difficulty,
                       CONFIG::tie_to_difficulty, defines.tool.tie_to_difficulty.c_str());

    FUCKUtil::Checkbox(defines.label.saving_requires_sitting.c_str(), defines.var.saving_requires_sitting,
                       CONFIG::saving_requires_sitting, defines.tool.saving_requires_sitting.c_str());


    FUCKUtil::FEnumStepper(defines.label.save_difficulty.c_str(), &defines.var.save_difficulty, diffi,
                           CONFIG::save_difficulty, defines.tool.save_difficulty.c_str(), 0, false);

    FUCKUtil::FEnumStepper(defines.label.save_notify_variant.c_str(), &defines.var.save_notify_variant, notif,
                           CONFIG::save_notify_variant, defines.tool.save_notify_variant.c_str(), 0, false);

    FUCKUtil::SliderFloat(defines.label.temporary_save_time.c_str(), defines.var.temporary_save_time,
                          CONFIG::temporary_save_time, 5.0, 300.0, defines.tool.temporary_save_time.c_str());

    FUCK::InputText(defines.label.temporary_save_message.c_str(), &defines.var.temporary_save_message);


    // floats
    // text
}
void MENU::SaveResMenu::DrawSystem()
{

    DrawResetti();
}
void MENU::SaveResMenu::DrawResetti()
{

    auto& def = Defines::GetSingleton();
    if (FUCK::Button(def.tit.reset_name.c_str()))
    {
        ResetSettings();
    }
}
void MENU::SaveResMenu::ResetSettings()
{

    auto& def                       = Defines::GetSingleton();
    def.var.disable_saves_in_combat = true;
    def.var.save_difficulty         = 0;
    def.var.save_notify_variant     = 1;
    def.var.tie_to_difficulty       = true;
    def.var.saving_requires_sitting = false;
    def.var.temporary_save_time     = 120.0;
    def.var.temporary_save_message  = "You can now save for {} seconds";

    CONFIG::temporary_save_message.SetValue(def.var.temporary_save_message);
    CONFIG::temporary_save_time.SetValue(def.var.temporary_save_time);
    CONFIG::disable_saves_in_combat.SetValue(def.var.disable_saves_in_combat);
    CONFIG::save_notify_variant.SetValue(def.var.save_notify_variant);
    CONFIG::save_difficulty.SetValue(def.var.save_difficulty);
    CONFIG::tie_to_difficulty.SetValue(def.var.tie_to_difficulty);
    CONFIG::saving_requires_sitting.SetValue(def.var.saving_requires_sitting);

    CONFIG::UpdateSetting(true);
}
void MENU::SaveResMenu::LoadSettings()
{

    auto& def                       = Defines::GetSingleton();
    def.var.disable_saves_in_combat = CONFIG::disable_saves_in_combat.GetValue();
    def.var.save_difficulty         = CONFIG::save_difficulty.GetValue();
    def.var.temporary_save_time     = CONFIG::temporary_save_time.GetValue();
    def.var.temporary_save_message  = CONFIG::temporary_save_message.GetValue();
    def.var.save_notify_variant     = CONFIG::save_notify_variant.GetValue();
    def.var.tie_to_difficulty       = CONFIG::tie_to_difficulty.GetValue();
    def.var.saving_requires_sitting = CONFIG::saving_requires_sitting.GetValue();
}


void MENU::RegisterFUCKMenu()
{

    if (FUCK::Connect("styyx-save-restrictions"))
    {
        FUCK::RegisterTool(&g_saverMenu);
    }
}
} // namespace SSR