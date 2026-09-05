#pragma once

namespace SSR
{

struct SaveHandler : REX::TSingleton<SaveHandler>
{
    enum struct SaveEnableState : bool
    {
        kDisabled = false,
        kEnabled  = true,
    };

    enum struct SaveAllowLocation : uint32_t
    {
        kEverywhere     = 0,
        kNonDangerZones = 1,
        kAllExterior    = 2,
        kCitiesTowns    = 3,
        kOnlyCities     = 4,
        kOnlyInns       = 5,
    };

    enum struct GameDifficulty : uint8_t
    {
        kNovice     = 0,
        kApprentice = 1,
        kAdept      = 2,
        kExpert     = 3,
        kMaster     = 4,
        kLegendary  = 5,
    };

    using SaveEnableEnum   = REX::TEnum<SaveEnableState, bool>;
    using SaveAllowLocEnum = REX::TEnum<SaveAllowLocation, uint32_t>;
    using GameDiff         = REX::TEnum<GameDifficulty, uint8_t>;

    SaveEnableEnum GetSaveState() const { return _saveState; }
    void SetSaveState(SaveEnableEnum a_state) { _saveState = a_state; }

    SaveAllowLocEnum GetSaveLocationRestriction() const { return _saveRestriction; }
    void SetSaveRestriction(SaveAllowLocEnum a_restriction) { _saveRestriction = a_restriction; }

    GameDiff GetDifficultyFromGame() const;
    void PopulateKeywordSets();
    bool IsInn(RE::BGSLocation* a_loc);
    bool IsTown(RE::BGSLocation* a_loc);
    bool IsCity(RE::BGSLocation* a_loc);
    bool IsNonDangerZone(RE::BGSLocation* a_loc);
    bool IsDangerZone(RE::BGSLocation* a_loc);
    bool CanSaveInLoc(RE::BGSLocation* a_loc, const SaveAllowLocEnum a_saveLocEnum);
    void UpdateSaveState();
    void AllowSaving();
    void PreventSaving();
    bool GetIsSaveAllowedHere();
    void SetSaveTimerRunning();
    TimerUtil save_allow_timer;
    void OnDataLoaded();
    void MapAllowLocToSettingsDiff();
    bool AdjustRestrictionWithDiff();
    void ShowTempSaveMessage(std::string_view a_msg);

  private:
    std::unordered_set<std::string_view> inns{};
    std::unordered_set<std::string_view> towns{};
    std::unordered_set<std::string_view> cities{};
    std::unordered_set<std::string_view> nonDangerZones{};
    std::unordered_set<std::string_view> dangerZones{};
    SaveEnableEnum _saveState{SaveEnableState::kEnabled};
    SaveAllowLocEnum _saveRestriction{SaveAllowLocation::kNonDangerZones};
    int32_t _difficultyLevel{-1};
};

} // namespace SSR