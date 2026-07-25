#include "hooks.h"

#include "RE/B/BookMenu.h"
#include "RE/P/PlayerCharacter.h"
#include "RE/U/UIMessage.h"
#include "REX/REX/Singleton.h"
#include "configs/config.h"
#include "save-handler.h"
#include "st-hooks.h"

namespace SSR
{


void PlayerUpdateHook::Call(RE::PlayerCharacter* a_player, float a_deltaTime)
{
    auto saver = REX::Singleton<SaveHandler>::GetSingleton();

    saver->MapAllowLocToSettingsDiff();
    saver->UpdateSaveState();
    auto state = saver->GetSaveState();

    if (saver->save_allow_timer.IsExpired())
    {
        if (BookMenuHook::_inProg)
            BookMenuHook::SetInProg(false);
    }

    switch (state.get())
    {
        case SSR::SaveHandler::SaveEnableState::kEnabled:
            saver->AllowSaving();
            break;
        case SSR::SaveHandler::SaveEnableState::kDisabled:
            saver->PreventSaving();
            break;
    }

    func(a_player, a_deltaTime);
}

void InstallHooks()
{
    HookUtils::WriteVFunc<RE::PlayerCharacter, 0, 0xad, PlayerUpdateHook>();
    HookUtils::WriteVFunc<RE::BookMenu, 0, 0x4, BookMenuHook>();
    logs::info("Hooks installed.");
}
RE::UI_MESSAGE_RESULTS BookMenuHook::Call(RE::BookMenu* a_menu, RE::UIMessage& a_msg)
{
    auto book = a_menu->GetTargetForm();
    if (a_msg.type.any(RE::UI_MESSAGE_TYPE::kHide))
    {
        if (book && book->HasKeywordString("SavingBook") && !_inProg)
        {
            SetInProg(true);
            auto saver = REX::Singleton<SaveHandler>::GetSingleton();
            saver->SetSaveTimerRunning();
            try
            {
                auto msgTemplate = CONFIG::temporary_save_message.GetValue();
                auto seconds     = CONFIG::temporary_save_time.GetValue();
                if (!msgTemplate.empty())
                {
                    std::string finalMessage = std::vformat(msgTemplate, std::make_format_args(seconds));
                    saver->ShowTempSaveMessage(finalMessage);
                }
                else
                {
                    saver->ShowTempSaveMessage("Temporary saving enabled");
                }
            }
            catch (const std::format_error& e)
            {
                RE::DebugMessageBox("Temporary saving enabled.");
            }
        }
    }

    return func(a_menu, a_msg);
}
} // namespace SSR
