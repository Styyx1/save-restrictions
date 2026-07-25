
#pragma once

#include "REX/REX/TOML.h"


namespace SSR::CONFIG
{

enum class SaveDifficulty : uint32_t
{
    kEverythingGoes  = 0,
    kNonDangerousExt = 1,
    kExteriors       = 2,
    kCitiesAndTowns  = 3,
    kCitiesOnly      = 4,
    kInnsOnly        = 5,
};

enum class NotificationVariant : uint32_t
{

    kNone         = 0,
    kNotification = 1,
    kMessageBox   = 2,
};

const char* ToString(NotificationVariant variant);

inline const std::pair<NotificationVariant, const char*> variantNames[] = {
    {NotificationVariant::kNone, "None"},
    {NotificationVariant::kNotification, "Notification"},
    {NotificationVariant::kMessageBox, "Message Box"}};

NotificationVariant GetNotifyVariant();

inline REX::TOML::Bool disable_saves_in_combat{"Saving.Toggles", "bDisableSavesInCombat", true};
inline REX::TOML::Bool tie_to_difficulty{"Saving.Toggles", "bScaleSaveDifficulty", false};
inline REX::TOML::Bool saving_requires_sitting{"Saving.Toggles", "bOnlyWhileSitting", true};

inline REX::TOML::I32 save_difficulty{"Saving.Settings", "iSaveDifficulty", 1};
inline REX::TOML::I32 save_notify_variant{"Saving.Settings", "iSaveNotificationVariant", 2};
inline REX::TOML::F32 temporary_save_time{"Saving.Settings", "fTemporarySaveTime", 120.0};

inline REX::TOML::Str temporary_save_message{"Saving.Text", "sTemporarySaveMessage",
                                             std::string("You can now save for {} seconds")};


void UpdateSetting(bool a_save = false);
} // namespace SSR::CONFIG
