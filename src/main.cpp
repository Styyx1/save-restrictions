
#include "configs/config.h"
#include "menu/fmenu.h"
#include "save-handler.h"

void Listener(SKSE::MessagingInterface::Message* a_msg)
{

    switch (a_msg->type)
    {
        case SKSE::MessagingInterface::kDataLoaded:
            REX::TSingleton<SSR::SaveHandler>::GetSingleton()->OnDataLoaded();
            SSR::MENU::RegisterFUCKMenu();
    }
}

SKSE_PLUGIN_LOAD(const SKSE::LoadInterface* skse)
{
    Init(skse);

    SSR::CONFIG::UpdateSetting();
    if (!SKSE::GetMessagingInterface()->RegisterListener(Listener))
    {
        return false;
    }
    return true;
}