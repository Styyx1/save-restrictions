#include "save-handler.h"

#include <configs/config.h>

#include "RE/M/Misc.h"
#include "RE/P/PlayerCharacter.h"
#include "RE/S/SendHUDMessage.h"
#include "magic_enum.hpp"

namespace SSR
{
SaveHandler::GameDiff SSR::SaveHandler::GetDifficultyFromGame() const
{
    auto player = RE::PlayerCharacter::GetSingleton();
    logs::info("difficulty is: {}", player->difficulty);
    return static_cast<GameDifficulty>(player->difficulty);
}
bool SaveHandler::IsInn(RE::BGSLocation* a_loc)
{
    if (!a_loc)
    {
        return false;
    }

    for (const auto& key : inns)
    {
        if (a_loc->HasKeywordString(key))
        {
            return true;
        }
    }
    return false;
}
bool SaveHandler::IsTown(RE::BGSLocation* a_loc)
{
    if (!a_loc)
    {
        return false;
    }

    for (const auto& key : towns)
    {
        if (a_loc->HasKeywordString(key))
        {
            return true;
        }
    }
    return false;
}
bool SaveHandler::IsCity(RE::BGSLocation* a_loc)
{
    if (!a_loc)
    {
        return false;
    }

    for (const auto& key : cities)
    {
        if (a_loc->HasKeywordString(key))
        {
            return true;
        }
    }
    return false;
}
bool SaveHandler::IsNonDangerZone(RE::BGSLocation* a_loc)
{
    if (!a_loc)
    {
        return false;
    }

    for (const auto& key : nonDangerZones)
    {
        if (a_loc->HasKeywordString(key))
        {
            return true;
        }
    }
    return false;
}
bool SaveHandler::IsDangerZone(RE::BGSLocation* a_loc)
{
    if (!a_loc)
    {
        return false;
    }

    for (const auto& key : dangerZones)
    {
        if (a_loc->HasKeywordString(key))
        {
            return true;
        }
    }
    return false;
}
bool SaveHandler::CanSaveInLoc(RE::BGSLocation* a_loc, const SaveAllowLocEnum a_saveLocEnum)
{

    auto player = RE::PlayerCharacter::GetSingleton();
    auto cell   = player->GetParentCell();

    if (cell->GetOwner() == player)
    {
        return true;
    }

    switch (a_saveLocEnum.get())
    {
        case SaveAllowLocation::kOnlyInns:
            return IsInn(a_loc);
        case SaveAllowLocation::kAllExterior:
            return !cell->IsInteriorCell();
        case SaveAllowLocation::kCitiesTowns:
            return IsCity(a_loc) || IsTown(a_loc) || IsInn(a_loc);
        case SaveAllowLocation::kOnlyCities:
            return IsCity(a_loc) || IsInn(a_loc);
        case SaveAllowLocation::kNonDangerZones:
            return IsNonDangerZone(a_loc) || !IsDangerZone(a_loc);
        case SaveAllowLocation::kEverywhere:
            return true;
        default:
            return false;
    }
}
void SaveHandler::UpdateSaveState()
{
    bool isInAllowedLoc = GetIsSaveAllowedHere();
    SetSaveState(isInAllowedLoc ? SaveEnableState::kEnabled : SaveEnableState::kDisabled);
}

void SaveHandler::AllowSaving()
{
    RE::PlayerCharacter::GetSingleton()->byCharGenFlag.reset(RE::PlayerCharacter::ByCharGenFlag::kDisableSaving);
}
void SaveHandler::PreventSaving()
{
    RE::PlayerCharacter::GetSingleton()->byCharGenFlag.set(RE::PlayerCharacter::ByCharGenFlag::kDisableSaving);
}
bool SaveHandler::GetIsSaveAllowedHere()
{

    if (save_allow_timer.IsRunning() && !save_allow_timer.IsExpired())
    {
        return true;
    }
    auto player = RE::PlayerCharacter::GetSingleton();
    if (!player)
        return false;


    if (CONFIG::disable_saves_in_combat.GetValue())
    {
        if (player->IsInCombat())
        {
            return false;
        }
    }

    if (CONFIG::saving_requires_sitting.GetValue())
    {
        if (!player->IsSitting())
        {
            return false;
        }
    }

    if (CONFIG::tie_to_difficulty.GetValue())
    {
        AdjustRestrictionWithDiff(); // Use game difficulty
    }
    else
    {
        MapAllowLocToSettingsDiff(); // Use config setting
    }

    auto playerCell = player->GetParentCell();
    if (!playerCell)
    {
        playerCell = player->GetSaveParentCell();
        if (!playerCell)
        {
            return false;
        }
    }

    if (playerCell->GetOwner() == player)
    {
        return true;
    }


    auto saveres   = GetSaveLocationRestriction().get();
    auto playerLoc = player->GetCurrentLocation();

    bool result = false;
    logs::info("Save Restriction is: {}", magic_enum::enum_name<SaveAllowLocation>(saveres));
    switch (saveres)
    {
        case SaveAllowLocation::kEverywhere:
            result = true;
            break;
        case SaveAllowLocation::kAllExterior:
            result = !playerCell->IsInteriorCell() || IsInn(playerLoc);
            break;
        case SaveAllowLocation::kNonDangerZones:
            result = IsNonDangerZone(playerLoc) || !IsDangerZone(playerLoc) || IsInn(playerLoc);
            break;
        case SaveAllowLocation::kCitiesTowns:
            result = IsCity(playerLoc) || IsTown(playerLoc) || IsInn(playerLoc);
            break;
        case SaveAllowLocation::kOnlyCities:
            result = IsCity(playerLoc) || IsInn(playerLoc);
            break;
        case SaveAllowLocation::kOnlyInns:
            result = IsInn(playerLoc);
            break;
        default:
            break;
    }
    return result;
}
void SaveHandler::SetSaveTimerRunning()
{
    save_allow_timer.StartLimited(CONFIG::temporary_save_time.GetValue());
}
void SaveHandler::OnDataLoaded()
{

    // Inns
    inns = {
        "LocTypeInn",
        "LocTypeTemple",
        "LocTypePlayerHouse",
    };

    // Towns
    towns = {
        "LocTypeTown",
        "LocTypeSettlement",
    };

    // Cities
    cities = {
        "LocTypeCity",
        "LocTypeHoldCapital",
    };

    // Non-danger zones
    nonDangerZones = {"LocTypeFarm",        "LocTypeHabitation",    "LocTypeStore",
                      "LocTypeLumberMill",  "LocTypeTemple",        "LocTypeDwelling",
                      "LocTypeGuild",       "LocTypeOrcStronghold", "LocTypeStewardsDwelling",
                      "LocTypePlayerHouse", "LocTypeHouse",         "LocTypeJail",
                      "LocTypeShip",        "LocTypeHold"};

    // Danger zones
    dangerZones = {"LocTypeAnimalDen",    "LocTypeBanditCamp",   "LocTypeCastle",
                   "LocTypeCemetery",     "LocTypeDragonLair",   "LocTypeDragonPriestLair",
                   "LocTypeDraugrCrypt",  "LocTypeDungeon",      "LocTypeDwarvenAutomatons",
                   "LocTypeFalmerHive",   "LocTypeForswornCamp", "LocTypeGiantCamp",
                   "LocTypeHagravenNest", "LocTypeMine",         "LocTypeSprigganGrove",
                   "LocTypeVampireLair",  "LocTypeWarlockLair",  "LocTypeWerewolfLair"};
}
void SaveHandler::MapAllowLocToSettingsDiff()
{
    auto selected = CONFIG::save_difficulty.GetValue();

    switch (selected)
    {
        case 0:
            SetSaveRestriction(SaveAllowLocation::kEverywhere);
            break;
        case 1:
            SetSaveRestriction(SaveAllowLocation::kNonDangerZones);
            break;
        case 2:
            SetSaveRestriction(SaveAllowLocation::kAllExterior);
            break;
        case 3:
            SetSaveRestriction(SaveAllowLocation::kCitiesTowns);
            break;
        case 4:
            SetSaveRestriction(SaveAllowLocation::kOnlyCities);
            break;
        case 5:
            SetSaveRestriction(SaveAllowLocation::kOnlyInns);
            break;
        default:
            break;
    }
    logs::info("selected save difficulty is: {}",
               magic_enum::enum_name<SaveAllowLocation>(GetSaveLocationRestriction().get()));
}
bool SaveHandler::AdjustRestrictionWithDiff()
{

    if (!CONFIG::tie_to_difficulty.GetValue())
    {
        return false;
    }
    auto player = RE::PlayerCharacter::GetSingleton();
    auto diff   = player->difficulty;

    if (diff == _difficultyLevel)
    {
        return true;
    }

    _difficultyLevel = diff;

    switch (diff)
    {
        case 0:
            SetSaveRestriction(SaveAllowLocation::kEverywhere);
            break;
        case 1:
            SetSaveRestriction(SaveAllowLocation::kNonDangerZones);
            break;
        case 2:
            SetSaveRestriction(SaveAllowLocation::kAllExterior);
            break;
        case 3:
            SetSaveRestriction(SaveAllowLocation::kCitiesTowns);
            break;
        case 4:
            SetSaveRestriction(SaveAllowLocation::kOnlyCities);
            break;
        case 5:
            SetSaveRestriction(SaveAllowLocation::kOnlyInns);
            break;
        default:
            SetSaveRestriction(SaveAllowLocation::kEverywhere);
            break;
    }
    return true;
}
void SaveHandler::ShowTempSaveMessage(std::string_view a_msg)
{

    switch (CONFIG::save_notify_variant.GetValue())
    {
        case 1:
            RE::SendHUDMessage::ShowHUDMessage(a_msg.data());
            break;
        case 2:
            RE::DebugMessageBox(a_msg.data());
            break;
        default:
            break;
    }
}


} // namespace SSR
