#include "config.h"
#include "log.h"
#include <windows.h>
#include <cstdio>
#include <cstdlib>
#include <string>
Config g_cfg;
static char g_iniPath[MAX_PATH];
void Config_Save(const char* s, const char* k, int v) {
    char buf[16]; snprintf(buf, sizeof buf, "%d", v);
    if (!g_iniPath[0] || !WritePrivateProfileStringA(s, k, buf, g_iniPath)) Log("config: could not save %s.%s", s, k);
}
static float getf(const char* s, const char* k, float def, const char* ini) {
    char buf[64]; char d[64]; snprintf(d, sizeof d, "%g", def);
    GetPrivateProfileStringA(s, k, d, buf, sizeof buf, ini);
    return (float)atof(buf);
}
static int geti(const char* s, const char* k, int def, const char* ini) { return GetPrivateProfileIntA(s, k, def, ini); }
void Config_SaveHP() {
    std::string s;
    for (int n = 99; n > 0; n--) if (g_cfg.autoPauseHP[n]) s += (s.empty() ? "" : ",") + std::to_string(n);
    if (!g_iniPath[0] || !WritePrivateProfileStringA("AutoPause", "HP", s.empty() ? "0" : s.c_str(), g_iniPath)) Log("config: could not save AutoPause.HP");
}
void Config_Load(const char* ini) {
    Config& c = g_cfg;
    snprintf(g_iniPath, sizeof g_iniPath, "%s", ini);
    c.autoPauseCombat = geti("AutoPause", "Combat", 0, ini);
    c.pickerPlayers = geti("Controls", "PickerPlayers", 1, ini);
    c.autoPauseEvery = geti("AutoPause", "Every", 0, ini);
    {   // one or several percentages: "50" or "50,25"
        char v[128] = {};
        GetPrivateProfileStringA("AutoPause", "HP", "0", v, sizeof v, ini);
        for (const char* p = v; *p;) {
            if (*p < '0' || *p > '9') { p++; continue; }
            char* end; long n = strtol(p, &end, 10); p = end;
            if (n > 0 && n < 100) c.autoPauseHP[n] = true;
        }
    }
    c.enabled = geti("General", "Enabled", 1, ini);
    c.newHud = geti("Interface", "GamepadHUD", 1, ini);
    c.minimap = geti("Interface", "Minimap", 1, ini);
    c.questMarker = geti("Interface", "QuestMarker", 1, ini);
    c.showFps = geti("Interface", "ShowFPS", 0, ini);
    { char v[16] = {}; GetPrivateProfileStringA("Interface", "InventoryView", "grid", v, sizeof v, ini); c.inventoryGrid = _stricmp(v, "list") != 0; }
    c.newDialog = geti("Interface", "GamepadDialogue", 1, ini);
    c.newMenus = geti("Interface", "GamepadMenus", 1, ini);
    c.uiScale = getf("Interface", "Scale", 0.0f, ini);
    c.hudScale = getf("Interface", "HudScale", 0.0f, ini);
    c.codepage = geti("Interface", "CodePage", 0, ini);
    c.hideCursorWithPad = geti("Interface", "HideMouseCursor", 1, ini);
    c.deadzoneL = getf("Controls", "DeadzoneLeft", 0.24f, ini);
    c.deadzoneR = getf("Controls", "DeadzoneRight", 0.20f, ini);
    c.walkThreshold = getf("Controls", "WalkThreshold", 0.55f, ini);
    c.camYawSpeed = getf("Camera", "TurnSpeed", 1.0f, ini);
    c.camPitchSpeed = getf("Camera", "TiltSpeed", 0.8f, ini);
    c.camZoomSpeed = getf("Camera", "ZoomSpeed", 0.8f, ini);
    c.invertCamX = geti("Camera", "InvertX", 0, ini);
    c.invertCamY = geti("Camera", "InvertY", 0, ini);
    c.targetRange = getf("Targeting", "Range", 12.0f, ini);
    c.interactRange = getf("Targeting", "InteractRange", 5.0f, ini);
    c.nearbyRadius = getf("Targeting", "NearbyRadius", 10.0f, ini);
    c.rumble = geti("Controls", "Rumble", 1, ini);
    Log("config: enabled=%d hud=%d dialog=%d menus=%d", c.enabled, c.newHud, c.newDialog, c.newMenus);
}
