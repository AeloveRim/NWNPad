#pragma once
struct Config {
    int enabled = 1;
    int newHud = 1;            // replace the game's HUD with the gamepad HUD
    int minimap = 1;           // minimap in the top-right corner of the gamepad HUD
    int questMarker = 1;       // quest marker on the minimap (single player)
    int inventoryGrid = 1;     // hub backpack starts as a grid (0 = list)
    int showFps = 0;           // frame rate counter in the top-left corner
    int newDialog = 1;         // gamepad dialogue window
    int newMenus = 1;          // gamepad hub (inventory, character, journal...)
    float deadzoneL = 0.24f, deadzoneR = 0.20f;
    float walkThreshold = 0.55f;    // stick deflection below this walks
    float camYawSpeed = 1.0f, camPitchSpeed = 0.8f, camZoomSpeed = 0.8f;   // 1.0 = keyboard speed
    int invertCamX = 0, invertCamY = 0;
    float targetRange = 12.0f, interactRange = 5.0f;
    float nearbyRadius = 10.0f;   // the "nearby" list
    int rumble = 1;
    int pickerPlayers = 1;     // other players in the party picker
    int autoPauseCombat = 0;   // pause when a fight starts
    int autoPauseEvery = 0;    // during a fight, pause after this many seconds of play (0 = off)
    bool autoPauseHP[100] = {};  // [n]: pause when hit points drop below n percent
    float uiScale = 0.0f;      // 0 = auto
    float hudScale = 0.0f;     // 0 = auto (follows uiScale when that is set)
    int codepage = 0;          // 0 = auto (from game language)
    int hideCursorWithPad = 1;
};
extern Config g_cfg;
void Config_Load(const char* iniPath);
void Config_Save(const char* section, const char* key, int value);   // writes one setting back to the ini
void Config_SaveHP();   // the list of hit point thresholds
