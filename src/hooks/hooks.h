#pragma once

#include "RE/B/BookMenu.h"
#include "RE/I/IMenu.h"
#include "RE/P/PlayerCharacter.h"
#include "REL/Relocation.h"
#include "REL/THook.h"
namespace SSR
{
void InstallHooks();

struct PlayerUpdateHook
{
    static void Call(RE::PlayerCharacter* a_player, float a_deltaTime);
    static inline REL::THookVFT func{RE::PlayerCharacter::VTABLE[0], 0xad, Call};
};

struct BookMenuHook
{
    static RE::UI_MESSAGE_RESULTS Call(RE::BookMenu* a_menu, RE::UIMessage& a_msg);
    static inline REL::THookVFT func{RE::BookMenu::VTABLE[0], 0x4, Call};
    static inline void SetInProg(bool a_set) { _inProg = a_set; }
    static inline bool _inProg{false};
};

} // namespace SSR
