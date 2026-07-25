#include "REX/REX/Singleton.h"
#include "SKSE/API.h"
#include "SKSE/Interfaces.h"
#include "configs/config.h"
#include "hooks/hooks.h"
#include "menu/fmenu.h"
#include "save-handler.h"

void Listener(SKSE::MessagingInterface::Message* a_msg)
{

    switch (a_msg->type)
    {
        case SKSE::MessagingInterface::kDataLoaded:
            REX::Singleton<SSR::SaveHandler>::GetSingleton()->OnDataLoaded();
            SSR::MENU::RegisterFUCKMenu();
    }
}

SKSEPluginLoad(const SKSE::LoadInterface* skse)
{
    Init(skse);

    SSR::CONFIG::UpdateSetting();

    SSR::InstallHooks();
    if (!SKSE::GetMessagingInterface()->RegisterListener(Listener))
    {
        return false;
    }
    return true;
}