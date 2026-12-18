// Halas Client - меню на Dear ImGui (только интерфейс, без игровой логики).
// Проверено с Dear ImGui 1.90.x. Не зависит от рендер-бэкенда (DX11 / OpenGL / Vulkan...).
#pragma once
#include "imgui.h"
#include <functional>

namespace halas {

struct State {
    // --- общие ---
    int   lang = 0;              // 0 = English, 1 = Русский
    float uiScale = 1.0f;        // 0.6 .. 1.6
    float rounding = 24.f;       // скругление окон
    bool  glow = true;  float glowStrength = 1.f;
    bool  animations = true; float animSpeed = 3.f;
    bool  particles = true;
    bool  dimScreen = false;
    bool  lockMenu = false;
    bool  showWatermark = true, showFps = true, soundEffects = true;
    bool  notifications = false, autoStart = false, haptics = true;
    bool  panicKey = true, streamerMode = false, hideOnStart = false, autoCloseMenu = false, resetOnExit = false;

    // --- Visuals / Main ---
    bool  crosshair = true, radar = true, drawFov = true, hitmarker = false;
    float chSize = 10, chGap = 4;  ImVec4 chColor{1,1,1,1};  bool centerDot = true;
    float fov = 90, zoomFov = 30, aspect = 177;  int zoomKey = 0;
    bool  fullbright = false, noFlash = false, noSmoke = false, thirdPerson = false;

    // --- Visuals / Players (ESP) ---
    bool  esp = true, boxes = true, labels = true, dist = true, health = true, lines = true, skeleton = true, headCircle = false;
    int   boxStyle = 0;           // 0 Corners, 1 Full, 2 3D
    ImVec4 boxColor{0.60f,0.64f,0.71f,1};  float thickness = 2;  bool espGlow = true, followTheme = false;
    ImVec4 nameColor{1,1,1,1};  bool healthByHp = true;  ImVec4 hpColor{0.20f,0.83f,0.60f,1};  ImVec4 lineColor{0.60f,0.64f,0.71f,1};
    bool  chams = false, throughWalls = true, pulse = false, outline = true;  int material = 1;
    ImVec4 chamsVisible{0.66f,0.33f,0.97f,1}, chamsHidden{0.22f,0.74f,0.97f,1}, outlineColor{1,1,1,1};  float chamsOpacity = 80;

    // --- Visuals / World ---
    bool  itemEsp = false, vehicleEsp = false, airdropEsp = true, grenadeWarning = true;
    int   lootFilter = 0;  float itemDist = 150;  ImVec4 itemColor{0.98f,0.75f,0.14f,1};
    bool  noFog = false, noWeather = false, noGrass = false, nightVision = false;  float timeOfDay = 12;  ImVec4 skyColor{0.29f,0.64f,1,1};

    // --- Combat / Aimbot ---
    bool  aimbot = true, aimDrawFov = true, visibleOnly = true, prioritizeHead = true, prediction = false, aimLock = false, triggerbot = false;
    int   aimKey = 1, hitbox = 0;  float aimFov = 90, smoothing = 40;
    bool  ignoreTeam = true, ignoreBots = false, ignoreKnocked = true, noRecoil = false, noSpread = false;  float maxDistance = 200, recoilControl = 60;

    // --- Combat / Silent ---
    bool  silent = true, silentDrawFov = true, visibleCheck = true, headHitbox = true, chestHitbox = false, autoFire = false, silentIgnoreTeam = true;
    float silentFov = 60, hitChance = 80, silentMaxDistance = 150;

    // --- Misc / Configs ---
    bool  autoSave = true, autoLoad = true, cloudSync = false, saveKeybinds = true, confirmOverwrite = true, backupConfigs = false, shareConfigs = false, loadOnStart = true, sortByDate = true;
    int   configIndex = 0;

    // --- Misc / Memory ---
    bool  streamProof = true, safeMode = true, randomDelay = false, clearOnExit = true, autoAttach = true, cacheEntities = true, autoReconnect = true, lowCpu = false, debugLog = false;
    float readInterval = 16, scanRange = 400;
};

extern State g;                  // все настройки меню
extern bool  menuOpen;           // INSERT переключает
extern int   currentPage;        // 0..7

// Вызови один раз после создания контекста ImGui.
void SetupStyle();
// Шрифт с кириллицей (например "C:\\Windows\\Fonts\\segoeui.ttf"). Вызывать до построения атласа.
void LoadFonts(const char* ttfPath, float size = 17.f);
// Вызывать каждый кадр между NewFrame() и Render().
// previewTexture - необязательная картинка для ESP Preview (если 0, рисуется простая заглушка).
void Draw(ImTextureID previewTexture = (ImTextureID)0);

// Хуки: подключи свою логику. Меню только меняет значения в `g` и вызывает эти колбэки.
extern std::function<void(bool)> OnStreamProof;   // переключатель "Stream proof"
extern std::function<void(int)>  OnConfigAction;  // 0 = Save, 1 = Load, 2 = Reset

} // namespace halas
