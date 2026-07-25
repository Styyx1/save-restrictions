# Save Restrictions

## Overview
This is a SKSE plugin for Skyrim that restricts where players can save their game based on location, difficulty level, and other configurable settings. The plugin prevents saving in dangerous areas or locations that are not appropriate for saving, helping to maintain game balance and prevent exploits.

## Core Functionality
- **Location-based saving restrictions**: Controls where players can save based on their current location (inns, towns, cities, exterior areas, etc.)
- **Difficulty-based adjustments**: Ties save restrictions to the player's difficulty level if set in the config
- **Combat and sitting requirements**: Can require players to be sitting or not in combat to save
- **Temporary saving periods**: Allows temporary saving windows with configurable time limits

## Configuration Options
The plugin can be configured through `saveRestrictions.toml` file:

### Toggles
- `bDisableSavesInCombat`: Prevents saving while in combat (default: true)
- `bScaleSaveDifficulty`: Ties save restrictions to player difficulty level (default: false)
- `bOnlyWhileSitting`: Allows saving as long as you sit, no matter the other restrictions (default: true)

### Settings
- `iSaveDifficulty`: Sets the overall save restriction level (1-6, default: 2)
  - 0: Everything goes (can save anywhere)
  - 1: Non-dangerous exteriors only 
  - 2: All exterior areas only
  - 3: Cities and towns only
  - 4: Cities only
  - 5: Inns only
- `iSaveNotificationVariant`: How to notify the player about save restrictions (0: None, 1: Notification, 2: Message Box)
- `fTemporarySaveTime`: Duration of temporary saving window in seconds (default: 120.0)

### Text
- `sTemporarySaveMessage`: Customizable message for temporary saving windows

## Save Location Restrictions
The plugin categorizes locations into several types:
- **Inns**: Locations like inns, temples, and player houses
- **Towns**: Settlement locations
- **Cities**: City and hold capital locations  
- **Non-danger zones**: Farm, habitation, store, lumber mill, temple, dwelling, guild, orc stronghold, stewards dwelling, house, jail, ship, and hold locations
- **Danger zones**: Animal den, bandit camp, castle, cemetery, dragon lair, dragon priest lair, draugr crypt, dungeon, dwarven automatons, falmer hive, forsworn camp, giant camp, hagraven nest, mine, spriggan grove, vampire lair, warlock lair, and werewolf lair locations

## How It Works
1. The plugin hooks into the player update loop to monitor save conditions
2. It checks the player's current location against configured restrictions
3. Based on settings and difficulty level, it either allows or prevents saving
4. If a save is prevented, the player receives an appropriate notification
5. Temporary saving can be enabled via reading books with specific added keywords with configurable durations

## Installation
1. Install with your mod manager
2. Configure `saveRestrictions.toml` to customize behavior
3. Launch Skyrim with SKSE64

## Requirements
- Skyrim Special Edition (1.5.97 or higher)
- Address Library
- SKSE64

# Build instructions:

clone recursively and run `xmake`