#pragma once

#include "RE/B/BookMenu.h"
#include "RE/I/IMenu.h"
#include "REL/Relocation.h"
namespace SSR
{
void InstallHooks();

struct PlayerUpdateHook
{
    static void Call(RE::PlayerCharacter* a_player, float a_deltaTime);
    static inline REL::Relocation<decltype(Call)> func;
};

struct BookMenuHook
{
    static RE::UI_MESSAGE_RESULTS Call(RE::BookMenu* a_menu, RE::UIMessage& a_msg);
    static inline REL::Relocation<decltype(Call)> func;
    static inline void SetInProg(bool a_set) { _inProg = a_set; }
    static inline bool _inProg{false};
};

} // namespace SSR
