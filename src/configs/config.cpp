
#include "config.h"

#include "REX/REX/Singleton.h"
#include "mod-data.h"

void SSR::CONFIG::UpdateSetting(bool a_save)
{
    const auto toml = REX::Singleton<REX::TOML::SettingStore>::GetSingleton();
    toml->Init(TOML_PATH_DEFAULT, TOML_PATH_CUSTOM);

    if (!a_save)
    {
        toml->Load();
    }
    else
    {
        toml->Save();
    }
    GetNotifyVariant();
}

const char* SSR::CONFIG::ToString(NotificationVariant variant)
{
    switch (variant)
    {
        case NotificationVariant::kNone:
            return "None";
        case NotificationVariant::kNotification:
            return "Notification";
        case NotificationVariant::kMessageBox:
            return "Message Box";
        default:
            return "Unknown";
    }
}
SSR::CONFIG::NotificationVariant SSR::CONFIG::GetNotifyVariant()
{
    return static_cast<NotificationVariant>(save_notify_variant.GetValue());
};