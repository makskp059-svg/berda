// Halas Client - меню на Dear ImGui. Только интерфейс.
// Исходник в UTF-8 (для MSVC добавь флаг /utf-8).
#include "halas_menu.h"
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <string>
#include <vector>
#include <unordered_map>

namespace halas {

State g;
bool  menuOpen    = true;
int   currentPage = 1;
std::function<void(bool)> OnStreamProof;
std::function<void(int)>  OnConfigAction;

// ------------------------------------------------------------------ helpers
static ImVec2 P(float x, float y) { return ImVec2(x, y); }
static ImVec2 Add(ImVec2 a, ImVec2 b) { return ImVec2(a.x + b.x, a.y + b.y); }
static float  Clamp(float v, float a, float b) { return v < a ? a : (v > b ? b : v); }
static float  Lerp(float a, float b, float t) { return a + (b - a) * t; }
static float  sc(float v) { return v * g.uiScale; }
static float  rnd(float v) { return v * (g.rounding / 24.f) * g.uiScale; }
static ImU32  C(float r, float gg, float b, float a = 1.f) { return ImGui::ColorConvertFloat4ToU32(ImVec4(r, gg, b, a)); }
static ImU32  Col(const ImVec4& c, float aMul = 1.f) { return ImGui::ColorConvertFloat4ToU32(ImVec4(c.x, c.y, c.z, c.w * aMul)); }
static ImU32  Hex(unsigned h, float a = 1.f) { return C(((h >> 16) & 255) / 255.f, ((h >> 8) & 255) / 255.f, (h & 255) / 255.f, a); }
static ImU32  Mul(ImU32 c, float a) { ImVec4 v = ImGui::ColorConvertU32ToFloat4(c); v.w *= a; return ImGui::ColorConvertFloat4ToU32(v); }

static const ImVec4 kAccent = ImVec4(0.145f, 0.388f, 0.922f, 1.f);      // #2563eb
static ImU32 cAccent()  { return Col(kAccent); }
static ImU32 cText()    { return Hex(0x1e293b); }
static ImU32 cMuted()   { return Hex(0x516074); }
static ImU32 cLine()    { return C(0.12f, 0.16f, 0.23f, 0.09f); }
static ImU32 cCard()    { return C(1.f, 1.f, 1.f, 0.78f); }
static ImU32 cBorder()  { return C(0.12f, 0.16f, 0.23f, 0.10f); }

static float Anim(float cur, float target, float speed = 14.f) {
    if (!g.animations) return target;
    float k = 1.f - expf(-ImGui::GetIO().DeltaTime * speed * (g.animSpeed / 3.f));
    return cur + (target - cur) * k;
}

// ------------------------------------------------------------------ localisation
static const std::unordered_map<std::string, const char*>& RU() {
    static const std::unordered_map<std::string, const char*> m = {
    {"Visuals","Визуал"},{"Combat","Бой"},{"Miscellaneous","Разное"},
    {"Main","Главная"},{"Players","Игроки"},{"World","Мир"},{"Aimbot","Аимбот"},{"Silent","Силент"},{"Configs","Конфиги"},{"Memory","Память"},{"Interface","Интерфейс"},
    {"General","Общие"},{"Camera","Камера"},{"Chams","Чамсы"},{"Items","Предметы"},{"Environment","Окружение"},{"Filters","Фильтры"},{"Silent aim","Силент аим"},{"Account","Аккаунт"},{"Quick actions","Быстрые действия"},
    {"Display","Отображение"},{"Crosshair","Прицел"},{"View","Вид"},{"Style","Стиль"},{"Colors","Цвета"},{"Loot","Лут"},{"Other","Прочее"},{"Effects","Эффекты"},{"Target","Цель"},{"Recoil","Отдача"},{"Hitbox","Хитбокс"},{"Manage","Управление"},{"Protection","Защита"},{"Performance","Производительность"},{"Appearance","Внешний вид"},{"Behavior","Поведение"},{"Notifications","Уведомления"},{"Panic","Паника"},{"Menu","Меню"},
    {"Radar","Радар"},{"Draw FOV","Показать FOV"},{"Hitmarker","Хитмаркер"},{"Crosshair size","Размер прицела"},{"Crosshair color","Цвет прицела"},{"Center dot","Центральная точка"},{"Crosshair gap","Зазор прицела"},{"FOV changer","Изменение FOV"},{"Zoom key","Кнопка зума"},{"Zoom FOV","FOV зума"},{"Fullbright","Полная яркость"},{"No flash","Без вспышки"},{"No smoke","Без дыма"},{"Third person","Третье лицо"},{"Aspect ratio","Соотношение сторон"},
    {"Enable","Включить"},{"Boxes","Боксы"},{"Box Style","Стиль бокса"},{"Enemy Labels","Метки врагов"},{"Distance","Дистанция"},{"Health","Здоровье"},{"Lines","Линии"},{"Skeleton","Скелет"},{"Head Circle","Круг головы"},{"Box Color","Цвет бокса"},{"Thickness","Толщина"},{"Glow","Свечение"},{"ESP Follows Theme","ESP как тема"},{"Names","Имена"},{"Health By HP","Здоровье по HP"},{"Health Color","Цвет здоровья"},{"Enemy","Враг"},{"ESP Preview","Превью ESP"},
    {"Enable chams","Включить чамсы"},{"Visible color","Цвет видимых"},{"Hidden color","Цвет скрытых"},{"Material","Материал"},{"Through walls","Сквозь стены"},{"Opacity","Прозрачность"},{"Pulse","Пульсация"},{"Outline","Контур"},{"Outline color","Цвет контура"},
    {"Item ESP","Предметы ESP"},{"Loot filter","Фильтр лута"},{"Item distance","Дальность предметов"},{"Item color","Цвет предметов"},{"Vehicle ESP","Транспорт ESP"},{"Airdrop ESP","Аирдроп ESP"},{"Grenade warning","Предупр. о гранатах"},{"No fog","Без тумана"},{"Time of day","Время суток"},{"Sky color","Цвет неба"},{"No weather","Без погоды"},{"No grass","Без травы"},{"Night vision","Ночное зрение"},
    {"Aim key","Кнопка аима"},{"Aim FOV","FOV аима"},{"Smoothing","Плавность"},{"Visible only","Только видимые"},{"Prioritize head","Приоритет головы"},{"Prediction","Упреждение"},{"Aim lock","Захват цели"},{"Triggerbot","Триггербот"},{"Ignore team","Игнор команды"},{"Ignore bots","Игнор ботов"},{"Ignore knocked","Игнор сбитых"},{"Max distance","Макс. дистанция"},{"No recoil","Без отдачи"},{"No spread","Без разброса"},{"Recoil control","Контроль отдачи"},
    {"Silent FOV","FOV силента"},{"Hit chance","Шанс попадания"},{"Visible check","Проверка видимости"},{"Head hitbox","Хитбокс головы"},{"Chest hitbox","Хитбокс груди"},{"Auto fire","Автовыстрел"},
    {"Auto save","Автосохранение"},{"Auto load","Автозагрузка"},{"Cloud sync","Облачная синхронизация"},{"Save keybinds","Сохранять бинды"},{"Confirm overwrite","Подтверждать перезапись"},{"Backup configs","Резервные копии"},{"Share configs","Делиться конфигами"},{"Load on start","Загрузка при старте"},{"Sort by date","Сортировка по дате"},{"Config","Конфиг"},{"Save","Сохранить"},{"Load","Загрузить"},{"Reset","Сбросить"},
    {"Stream proof","Защита от стрима"},{"Safe mode","Безопасный режим"},{"Random delay","Случайная задержка"},{"Clear on exit","Очистка при выходе"},{"Auto attach","Автоподключение"},{"Read interval","Интервал чтения"},{"Cache entities","Кэш объектов"},{"Auto reconnect","Автопереподключение"},{"Scan range","Радиус скана"},{"Low CPU mode","Низкая нагрузка"},{"Debug log","Лог отладки"},
    {"Language","Язык"},{"UI scale","Масштаб UI"},{"Rounding","Скругление"},{"Glow strength","Сила свечения"},{"Animations","Анимации"},{"Animation speed","Скорость анимации"},{"Particles","Частицы"},{"Dim screen","Затемнение экрана"},{"Lock menu","Закрепить меню"},
    {"Show watermark","Показывать вотермарку"},{"Show FPS","Показывать FPS"},{"Sound effects","Звуки"},{"Auto start","Автозапуск"},{"Haptics","Вибрация"},{"Panic key","Паник-кнопка"},{"Streamer mode","Режим стримера"},{"Hide on start","Скрыть при старте"},{"Auto close menu","Автозакрытие меню"},{"Reset on exit","Сброс при выходе"},
    {"Tier: Lifetime","Тариф: навсегда"},
    {"Corners","Углы"},{"Full","Полный"},{"Flat","Плоский"},{"All","Все"},{"Weapons","Оружие"},{"Ammo","Патроны"},{"Medkits","Аптечки"},{"Head","Голова"},{"Neck","Шея"},{"Chest","Грудь"},{"Nearest","Ближайший"},{"Default","По умолчанию"},{"Legit","Легит"},{"Rage","Рейдж"},{"Closet","Клозет"},{"Wireframe","Каркас"},
    };
    return m;
}
static const char* T(const char* s) {
    if (g.lang == 0) return s;
    auto& m = RU(); auto it = m.find(s);
    return it == m.end() ? s : it->second;
}
static std::string Upper(const char* s) { std::string r(s); for (auto& c : r) if (c >= 'a' && c <= 'z') c -= 32; return r; }

// ------------------------------------------------------------------ particles
struct Particle { ImVec2 pos, vel; float life; ImU32 col; float r; bool ring; };
static std::vector<Particle> g_parts;
static unsigned g_seed = 12345;
static float Rand01() { g_seed = g_seed * 1664525u + 1013904223u; return (g_seed >> 8) / 16777216.f; }
static void Burst(ImVec2 c, float power = 1.f) {
    if (!g.particles) return;
    const ImU32 cols[5] = { cAccent(), C(1,1,1), Hex(0xfbbf24), Hex(0xf472b6), Hex(0x34d399) };
    for (int i = 0; i < 22; i++) {
        float a = 6.2831853f * i / 22.f + Rand01() * .3f, s = (2.f + Rand01() * 3.2f) * power * g.uiScale;
        g_parts.push_back({ c, P(cosf(a) * s, sinf(a) * s), 1.f, cols[i % 5], 2.f + Rand01() * 2.f, false });
    }
    g_parts.push_back({ c, P(0, 0), 1.f, cAccent(), 1.f, true });
}
static void UpdateParticles() {
    if (g_parts.empty()) return;
    ImDrawList* dl = ImGui::GetForegroundDrawList();
    float k = ImGui::GetIO().DeltaTime * 60.f;
    for (auto& p : g_parts) {
        if (p.ring) { p.r += 3.2f * k * g.uiScale; p.life -= .07f * k; dl->AddCircle(p.pos, p.r * 1.2f, Mul(p.col, p.life > 0 ? p.life : 0), 0, 3.f * (p.life > 0 ? p.life : 0)); continue; }
        p.pos = Add(p.pos, P(p.vel.x * k, p.vel.y * k));
        p.vel.x *= powf(.95f, k); p.vel.y = p.vel.y * powf(.95f, k) + .12f * k;
        p.life -= .028f * k;
        dl->AddCircleFilled(p.pos, p.r * (p.life > 0 ? p.life : 0) + .4f, Mul(p.col, p.life > 0 ? p.life : 0));
    }
    for (size_t i = g_parts.size(); i-- > 0;) if (g_parts[i].life <= 0) g_parts.erase(g_parts.begin() + i);
}

// ------------------------------------------------------------------ card + row widgets
static ImDrawListSplitter g_sp;
static ImVec2 g_cardP;
static float  g_cardW = 0, g_innerW = 0;
static bool   g_firstRow = true;

static void BeginCard(const char* title, float w) {
    ImDrawList* dl = ImGui::GetWindowDrawList();
    g_cardW = w; g_innerW = w - sc(32);
    g_cardP = ImGui::GetCursorScreenPos();
    g_sp.Split(dl, 2);
    g_sp.SetCurrentChannel(dl, 1);
    ImGui::SetCursorScreenPos(P(g_cardP.x + sc(16), g_cardP.y + sc(12)));
    ImGui::BeginGroup();
    std::string up = Upper(T(title));
    ImFont* f = ImGui::GetFont();
    float fs = ImGui::GetFontSize() * 0.74f;
    ImVec2 p = ImGui::GetCursorScreenPos();
    dl->AddText(f, fs, p, cMuted(), up.c_str());
    ImGui::Dummy(P(g_innerW, sc(18)));
    g_firstRow = true;
}
static void EndCard() {
    ImGui::EndGroup();
    ImDrawList* dl = ImGui::GetWindowDrawList();
    ImVec2 gmax = ImGui::GetItemRectMax();
    ImVec2 p1 = P(g_cardP.x + g_cardW, gmax.y + sc(6));
    g_sp.SetCurrentChannel(dl, 0);
    dl->AddRectFilled(g_cardP, p1, cCard(), rnd(16));
    dl->AddRect(g_cardP, p1, cBorder(), rnd(16), 0, 1.f);
    g_sp.Merge(dl);
    ImGui::SetCursorScreenPos(P(g_cardP.x, p1.y + sc(12)));
    ImGui::Dummy(P(g_cardW, 0));
}

static const float kRowH = 40.f;
static ImVec2 RowBegin(const char* label) {
    ImDrawList* dl = ImGui::GetWindowDrawList();
    ImVec2 p = ImGui::GetCursorScreenPos();
    float h = sc(kRowH);
    ImGui::Dummy(P(g_innerW, h));
    if (!g_firstRow) dl->AddLine(P(p.x, p.y), P(p.x + g_innerW, p.y), cLine(), 1.f);
    g_firstRow = false;
    dl->AddText(P(p.x, p.y + (h - ImGui::GetFontSize()) * .5f), cText(), T(label));
    return p;
}
static void RowEnd(ImVec2 p) { ImGui::SetCursorScreenPos(P(p.x, p.y + sc(kRowH))); }

static bool Toggle(const char* label, bool* v) {
    ImVec2 p = RowBegin(label);
    ImDrawList* dl = ImGui::GetWindowDrawList();
    float h = sc(kRowH), tw = sc(42), th = sc(24);
    ImVec2 pos = P(p.x + g_innerW - tw, p.y + (h - th) * .5f);
    ImGui::PushID(label);
    ImGui::SetCursorScreenPos(pos);
    bool clicked = ImGui::InvisibleButton("##tg", P(tw, th));
    float* t = ImGui::GetStateStorage()->GetFloatRef(ImGui::GetID("##tg"), *v ? 1.f : 0.f);
    *t = Anim(*t, *v ? 1.f : 0.f);
    ImGui::PopID();
    if (clicked) { *v = !*v; Burst(P(pos.x + tw * .5f, pos.y + th * .5f), *v ? 1.f : .6f); }
    ImVec4 off(0.80f, 0.82f, 0.87f, 1.f);
    ImVec4 bg(Lerp(off.x, kAccent.x, *t), Lerp(off.y, kAccent.y, *t), Lerp(off.z, kAccent.z, *t), 1.f);
    dl->AddRectFilled(pos, P(pos.x + tw, pos.y + th), Col(bg), th * .5f);
    float kx = pos.x + th * .5f + (tw - th) * *t;
    dl->AddCircleFilled(P(kx + 0.5f, pos.y + th * .5f + 1.f), th * .38f, C(0, 0, 0, .18f));
    dl->AddCircleFilled(P(kx, pos.y + th * .5f), th * .38f, C(1, 1, 1));
    RowEnd(p);
    return clicked;
}static bool Slider(const char* label, float* v, float mn, float mx, const char* fmt = "%.0f") {
    ImVec2 p = RowBegin(label);
    ImDrawList* dl = ImGui::GetWindowDrawList();
    float h = sc(kRowH), boxW = sc(48), gap = sc(8);
    float labelW = ImGui::CalcTextSize(T(label)).x;
    float trackW = Clamp(g_innerW - labelW - sc(16) - boxW - gap, sc(40), sc(130));
    float x1 = p.x + g_innerW - boxW - gap, x0 = x1 - trackW, cy = p.y + h * .5f;
    ImGui::PushID(label);
    ImGui::SetCursorScreenPos(P(x0 - sc(8), cy - sc(12)));
    ImGui::InvisibleButton("##sl", P(trackW + sc(16), sc(24)));
    bool changed = false;
    if (ImGui::IsItemActive()) {
        float t = Clamp((ImGui::GetIO().MousePos.x - x0) / (x1 - x0), 0.f, 1.f);
        float nv = mn + t * (mx - mn);
        if (nv != *v) { *v = nv; changed = true; }
    }
    ImGui::PopID();
    float t = Clamp((*v - mn) / (mx - mn), 0.f, 1.f);
    dl->AddRectFilled(P(x0, cy - sc(2)), P(x1, cy + sc(2)), C(0.12f, 0.16f, 0.23f, .16f), sc(2));
    dl->AddRectFilled(P(x0, cy - sc(2)), P(x0 + (x1 - x0) * t, cy + sc(2)), cAccent(), sc(2));
    dl->AddCircleFilled(P(x0 + (x1 - x0) * t, cy), sc(7.5f), C(1, 1, 1));
    dl->AddCircle(P(x0 + (x1 - x0) * t, cy), sc(7.5f), cAccent(), 0, sc(2));
    char buf[32]; snprintf(buf, sizeof buf, fmt, *v);
    ImVec2 ts = ImGui::CalcTextSize(buf);
    ImVec2 b0 = P(p.x + g_innerW - boxW, cy - sc(12)), b1 = P(p.x + g_innerW, cy + sc(12));
    dl->AddRectFilled(b0, b1, C(0.12f, 0.16f, 0.23f, .07f), sc(8));
    dl->AddText(P(b0.x + (boxW - ts.x) * .5f, cy - ts.y * .5f), cText(), buf);
    RowEnd(p);
    return changed;
}

static bool Combo(const char* label, int* cur, const char* const* items, int n) {
    ImVec2 p = RowBegin(label);
    ImDrawList* dl = ImGui::GetWindowDrawList();
    float h = sc(kRowH), bw = sc(124), bh = sc(28);
    ImVec2 b0 = P(p.x + g_innerW - bw, p.y + (h - bh) * .5f), b1 = P(b0.x + bw, b0.y + bh);
    ImGui::PushID(label);
    ImGui::SetCursorScreenPos(b0);
    if (ImGui::InvisibleButton("##cb", P(bw, bh))) ImGui::OpenPopup("##pop");
    bool hov = ImGui::IsItemHovered();
    dl->AddRectFilled(b0, b1, hov ? C(0.12f, 0.16f, 0.23f, .10f) : C(0.12f, 0.16f, 0.23f, .06f), sc(10));
    dl->AddRect(b0, b1, cBorder(), sc(10));
    const char* shown = T(items[*cur]);
    dl->AddText(P(b0.x + sc(10), b0.y + (bh - ImGui::GetFontSize()) * .5f), cText(), shown);
    ImVec2 ac = P(b1.x - sc(14), b0.y + bh * .5f);
    dl->AddTriangleFilled(P(ac.x - sc(4), ac.y - sc(2)), P(ac.x + sc(4), ac.y - sc(2)), P(ac.x, ac.y + sc(3)), cMuted());
    bool changed = false;
    ImGui::SetNextWindowPos(P(b0.x, b1.y + sc(4)));
    ImGui::SetNextWindowSize(P(bw, 0));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, sc(10));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, P(sc(4), sc(4)));
    if (ImGui::BeginPopup("##pop")) {
        for (int i = 0; i < n; i++)
            if (ImGui::Selectable(T(items[i]), i == *cur)) { *cur = i; changed = true; }
        ImGui::EndPopup();
    }
    ImGui::PopStyleVar(2);
    ImGui::PopID();
    RowEnd(p);
    return changed;
}

static bool ColorRow(const char* label, ImVec4* c) {
    ImVec2 p = RowBegin(label);
    ImDrawList* dl = ImGui::GetWindowDrawList();
    float h = sc(kRowH), s = sc(26);
    ImVec2 b0 = P(p.x + g_innerW - s, p.y + (h - s) * .5f), b1 = P(b0.x + s, b0.y + s);
    ImGui::PushID(label);
    ImGui::SetCursorScreenPos(b0);
    if (ImGui::InvisibleButton("##cl", P(s, s))) ImGui::OpenPopup("##cp");
    dl->AddRectFilled(b0, b1, Col(*c), sc(8));
    dl->AddRect(b0, b1, cBorder(), sc(8), 0, 1.5f);
    bool changed = false;
    ImGui::SetNextWindowPos(P(b1.x - sc(220), b1.y + sc(6)));
    if (ImGui::BeginPopup("##cp")) {
        changed = ImGui::ColorPicker3("##picker", &c->x, ImGuiColorEditFlags_NoSidePreview | ImGuiColorEditFlags_NoSmallPreview | ImGuiColorEditFlags_NoInputs);
        ImGui::EndPopup();
    }
    ImGui::PopID();
    RowEnd(p);
    return changed;
}

static int ButtonsRow(const char* const* labels, int n) {
    ImDrawList* dl = ImGui::GetWindowDrawList();
    ImVec2 p = ImGui::GetCursorScreenPos();
    float h = sc(kRowH), gap = sc(8), bw = (g_innerW - gap * (n - 1)) / n, bh = sc(30);
    if (!g_firstRow) dl->AddLine(P(p.x, p.y), P(p.x + g_innerW, p.y), cLine(), 1.f);
    g_firstRow = false;
    ImGui::Dummy(P(g_innerW, h));
    int clicked = -1;
    for (int i = 0; i < n; i++) {
        ImVec2 b0 = P(p.x + i * (bw + gap), p.y + (h - bh) * .5f), b1 = P(b0.x + bw, b0.y + bh);
        ImGui::PushID(i);
        ImGui::SetCursorScreenPos(b0);
        if (ImGui::InvisibleButton("##bt", P(bw, bh))) { clicked = i; Burst(P((b0.x + b1.x) * .5f, (b0.y + b1.y) * .5f)); }
        bool hov = ImGui::IsItemHovered(), act = ImGui::IsItemActive();
        ImGui::PopID();
        dl->AddRectFilled(b0, b1, act ? Mul(cAccent(), .35f) : (hov ? Mul(cAccent(), .20f) : C(0.12f, 0.16f, 0.23f, .06f)), sc(10));
        dl->AddRect(b0, b1, cBorder(), sc(10));
        const char* t = T(labels[i]); ImVec2 ts = ImGui::CalcTextSize(t);
        dl->AddText(P((b0.x + b1.x - ts.x) * .5f, (b0.y + b1.y - ts.y) * .5f), cText(), t);
    }
    ImGui::SetCursorScreenPos(P(p.x, p.y + h));
    return clicked;
}

static void DrawN(ImDrawList* dl, ImVec2 c, float size, ImU32 col) {
    float k = size / 100.f; ImVec2 o = P(c.x - size * .5f, c.y - size * .5f);
    ImVec2 pts[4] = { P(o.x + 24 * k, o.y + 64 * k), P(o.x + 39 * k, o.y + 32 * k), P(o.x + 61 * k, o.y + 68 * k), P(o.x + 77 * k, o.y + 34 * k) };
    float th = 13.f * k;
    for (int i = 0; i < 3; i++) dl->AddLine(pts[i], pts[i + 1], col, th);
    for (int i = 0; i < 4; i++) dl->AddCircleFilled(pts[i], th * .5f, col, 12);
}

static void DrawIcon(int i, ImDrawList* dl, ImVec2 c, float r, ImU32 col) {
    float th = sc(1.7f);
    switch (i) {
    case 0: { ImVec2 pt[8] = { P(c.x, c.y - r), P(c.x + r * .25f, c.y - r * .25f), P(c.x + r, c.y), P(c.x + r * .25f, c.y + r * .25f), P(c.x, c.y + r), P(c.x - r * .25f, c.y + r * .25f), P(c.x - r, c.y), P(c.x - r * .25f, c.y - r * .25f) };
              dl->AddPolyline(pt, 8, col, ImDrawFlags_Closed, th); break; }
    case 1: dl->AddCircle(P(c.x, c.y - r * .4f), r * .38f, col, 16, th);
            dl->PathArcTo(P(c.x, c.y + r * 1.0f), r * .85f, 3.14159f, 6.28318f, 16); dl->PathStroke(col, 0, th); break;
    case 2: { dl->AddCircle(c, r, col, 20, th); dl->AddLine(P(c.x - r, c.y), P(c.x + r, c.y), col, th);
              ImVec2 e[16]; for (int k = 0; k < 16; k++) { float a = 6.28318f * k / 16; e[k] = P(c.x + cosf(a) * r * .45f, c.y + sinf(a) * r); }
              dl->AddPolyline(e, 16, col, ImDrawFlags_Closed, th); break; }
    case 3: dl->AddCircle(c, r * .75f, col, 20, th); dl->AddCircleFilled(c, r * .12f, col);
            dl->AddLine(P(c.x, c.y - r), P(c.x, c.y - r * .5f), col, th); dl->AddLine(P(c.x, c.y + r), P(c.x, c.y + r * .5f), col, th);
            dl->AddLine(P(c.x - r, c.y), P(c.x - r * .5f, c.y), col, th); dl->AddLine(P(c.x + r, c.y), P(c.x + r * .5f, c.y), col, th); break;
    case 4: { ImVec2 pt[8] = { P(c.x, c.y - r), P(c.x + r * .2f, c.y - r * .2f), P(c.x + r * .8f, c.y), P(c.x + r * .2f, c.y + r * .2f), P(c.x, c.y + r), P(c.x - r * .2f, c.y + r * .2f), P(c.x - r * .8f, c.y), P(c.x - r * .2f, c.y - r * .2f) };
              dl->AddPolyline(pt, 8, col, ImDrawFlags_Closed, th); break; }
    case 5: for (int k = -1; k <= 1; k++) { dl->AddLine(P(c.x - r, c.y + k * r * .6f), P(c.x + r, c.y + k * r * .6f), col, th);
                dl->AddCircleFilled(P(c.x + k * r * .45f, c.y + k * r * .6f), r * .2f, col); } break;
    case 6: dl->AddRect(P(c.x - r * .6f, c.y - r * .6f), P(c.x + r * .6f, c.y + r * .6f), col, sc(2), 0, th);
            dl->AddRect(P(c.x - r * .25f, c.y - r * .25f), P(c.x + r * .25f, c.y + r * .25f), col, 0, 0, th);
            for (int k = -1; k <= 1; k++) { dl->AddLine(P(c.x + k * r * .4f, c.y - r), P(c.x + k * r * .4f, c.y - r * .6f), col, th); dl->AddLine(P(c.x + k * r * .4f, c.y + r), P(c.x + k * r * .4f, c.y + r * .6f), col, th); } break;
    case 7: dl->AddCircle(c, r, col, 20, th); dl->PathArcTo(c, r, -1.5708f, 1.5708f, 16); dl->PathFillConvex(col); break;
    }
}struct PageDef { const char* id; unsigned color; int group; int ntabs; const char* tabs[3]; };
static const PageDef kPages[8] = {
    { "Main",      0x8b5cf6, 0, 2, { "General", "Camera", "" } },
    { "Players",   0x2563eb, 0, 2, { "ESP", "Chams", "" } },
    { "World",     0x0d9488, 0, 2, { "Items", "Environment", "" } },
    { "Aimbot",    0xe11d48, 1, 2, { "Aimbot", "Filters", "" } },
    { "Silent",    0xdb2777, 1, 1, { "Silent aim", "", "" } },
    { "Configs",   0xd97706, 2, 1, { "Configs", "", "" } },
    { "Memory",    0x16a34a, 2, 1, { "Memory", "", "" } },
    { "Interface", 0x0891b2, 2, 3, { "Interface", "Account", "Quick actions" } },
};
static const char* kGroups[3] = { "Visuals", "Combat", "Miscellaneous" };
static const unsigned kGroupCol[3] = { 0x8b5cf6, 0xe11d48, 0xd97706 };
static int g_tab[8] = { 0, 0, 0, 0, 0, 0, 0, 0 };

#define CARD(title) for (bool _c = (BeginCard(title, colW), true); _c; _c = false, EndCard())

static void PageBody(int page, int tab, float colW, bool left) {
    static const char* zoomKeys[] = { "Mouse 4", "Mouse 5", "C", "Z" };
    static const char* boxStyles[] = { "Corners", "Full", "3D" };
    static const char* materials[] = { "Flat", "Glow", "Wireframe" };
    static const char* loot[] = { "All", "Weapons", "Ammo", "Medkits" };
    static const char* aimKeys[] = { "Mouse 1", "Mouse 2", "Shift", "Alt" };
    static const char* hitboxes[] = { "Head", "Neck", "Chest", "Nearest" };
    static const char* configs[] = { "Default", "Legit", "Rage", "Closet" };
    static const char* langs[] = { "English", "Русский" };
    static const char* cfgBtn[] = { "Save", "Load", "Reset" };
    State& s = g;
    switch (page * 10 + tab) {
    case 0: if (left) { CARD("Display") { Toggle("Crosshair", &s.crosshair); Toggle("Radar", &s.radar); Toggle("Draw FOV", &s.drawFov); Toggle("Hitmarker", &s.hitmarker); } }
            else { CARD("Crosshair") { Slider("Crosshair size", &s.chSize, 2, 30, "%.0fpx"); ColorRow("Crosshair color", &s.chColor); Toggle("Center dot", &s.centerDot); Slider("Crosshair gap", &s.chGap, 0, 20, "%.0fpx"); } } break;
    case 1: if (left) { CARD("Camera") { Slider("FOV changer", &s.fov, 60, 120, "%.0f°"); Combo("Zoom key", &s.zoomKey, zoomKeys, 4); Slider("Zoom FOV", &s.zoomFov, 10, 60, "%.0f°"); Toggle("Fullbright", &s.fullbright); } }
            else { CARD("View") { Toggle("No flash", &s.noFlash); Toggle("No smoke", &s.noSmoke); Toggle("Third person", &s.thirdPerson); Slider("Aspect ratio", &s.aspect, 100, 200, "%.0f%%"); } } break;
    case 10: if (left) { CARD("ESP") { Toggle("Enable", &s.esp); Toggle("Boxes", &s.boxes); Combo("Box Style", &s.boxStyle, boxStyles, 3); Toggle("Enemy Labels", &s.labels);
                Toggle("Distance", &s.dist); Toggle("Health", &s.health); Toggle("Lines", &s.lines); Toggle("Skeleton", &s.skeleton); Toggle("Head Circle", &s.headCircle); } }
             else { CARD("Style") { ColorRow("Box Color", &s.boxColor); Slider("Thickness", &s.thickness, 1, 6, "%.0f"); Toggle("Glow", &s.espGlow); Toggle("ESP Follows Theme", &s.followTheme); }
                    CARD("Colors") { ColorRow("Names", &s.nameColor); Toggle("Health By HP", &s.healthByHp); ColorRow("Health Color", &s.hpColor); ColorRow("Lines", &s.lineColor); } } break;
    case 11: if (left) { CARD("Chams") { Toggle("Enable chams", &s.chams); ColorRow("Visible color", &s.chamsVisible); ColorRow("Hidden color", &s.chamsHidden); Combo("Material", &s.material, materials, 3); Toggle("Through walls", &s.throughWalls); } }
             else { CARD("Style") { Slider("Opacity", &s.chamsOpacity, 10, 100, "%.0f%%"); Toggle("Pulse", &s.pulse); Toggle("Outline", &s.outline); ColorRow("Outline color", &s.outlineColor); } } break;
    case 20: if (left) { CARD("Loot") { Toggle("Item ESP", &s.itemEsp); Combo("Loot filter", &s.lootFilter, loot, 4); Slider("Item distance", &s.itemDist, 10, 500, "%.0fm"); ColorRow("Item color", &s.itemColor); } }
             else { CARD("Other") { Toggle("Vehicle ESP", &s.vehicleEsp); Toggle("Airdrop ESP", &s.airdropEsp); Toggle("Grenade warning", &s.grenadeWarning); } } break;
    case 21: if (left) { CARD("World") { Toggle("Fullbright", &s.fullbright); Toggle("No fog", &s.noFog); Slider("Time of day", &s.timeOfDay, 0, 24, "%.0fh"); ColorRow("Sky color", &s.skyColor); } }
             else { CARD("Effects") { Toggle("No weather", &s.noWeather); Toggle("No grass", &s.noGrass); Toggle("Night vision", &s.nightVision); } } break;
    case 30: if (left) { CARD("Aimbot") { Toggle("Aimbot", &s.aimbot); Combo("Aim key", &s.aimKey, aimKeys, 4); Slider("Aim FOV", &s.aimFov, 1, 180, "%.0f°"); Slider("Smoothing", &s.smoothing, 0, 100, "%.0f%%"); Toggle("Draw FOV", &s.aimDrawFov); } }
             else { CARD("Target") { Combo("Hitbox", &s.hitbox, hitboxes, 4); Toggle("Visible only", &s.visibleOnly); Toggle("Prioritize head", &s.prioritizeHead); Toggle("Prediction", &s.prediction); Toggle("Aim lock", &s.aimLock); Toggle("Triggerbot", &s.triggerbot); } } break;
    case 31: if (left) { CARD("Filters") { Toggle("Ignore team", &s.ignoreTeam); Toggle("Ignore bots", &s.ignoreBots); Toggle("Ignore knocked", &s.ignoreKnocked); Slider("Max distance", &s.maxDistance, 10, 500, "%.0fm"); } }
             else { CARD("Recoil") { Toggle("No recoil", &s.noRecoil); Toggle("No spread", &s.noSpread); Slider("Recoil control", &s.recoilControl, 0, 100, "%.0f%%"); } } break;
    case 40: if (left) { CARD("Silent aim") { Toggle("Silent aim", &s.silent); Slider("Silent FOV", &s.silentFov, 1, 180, "%.0f°"); Slider("Hit chance", &s.hitChance, 0, 100, "%.0f%%"); Toggle("Visible check", &s.visibleCheck); Toggle("Draw FOV", &s.silentDrawFov); } }
             else { CARD("Hitbox") { Toggle("Head hitbox", &s.headHitbox); Toggle("Chest hitbox", &s.chestHitbox); Toggle("Auto fire", &s.autoFire); Slider("Max distance", &s.silentMaxDistance, 10, 500, "%.0fm"); Toggle("Ignore team", &s.silentIgnoreTeam); } } break;
    case 50: if (left) { CARD("Configs") { Toggle("Auto save", &s.autoSave); Toggle("Auto load", &s.autoLoad); Toggle("Cloud sync", &s.cloudSync); Toggle("Save keybinds", &s.saveKeybinds); Toggle("Confirm overwrite", &s.confirmOverwrite); Toggle("Backup configs", &s.backupConfigs); } }
             else { CARD("Manage") { Combo("Config", &s.configIndex, configs, 4); int b = ButtonsRow(cfgBtn, 3); if (b >= 0 && OnConfigAction) OnConfigAction(b);
                    Toggle("Share configs", &s.shareConfigs); Toggle("Load on start", &s.loadOnStart); Toggle("Sort by date", &s.sortByDate); } } break;
    case 60: if (left) { CARD("Protection") { if (Toggle("Stream proof", &s.streamProof) && OnStreamProof) OnStreamProof(s.streamProof); Toggle("Safe mode", &s.safeMode); Toggle("Random delay", &s.randomDelay); Toggle("Clear on exit", &s.clearOnExit); } }
             else { CARD("Performance") { Toggle("Auto attach", &s.autoAttach); Slider("Read interval", &s.readInterval, 1, 100, "%.0fms"); Toggle("Cache entities", &s.cacheEntities); Toggle("Auto reconnect", &s.autoReconnect);
                    Slider("Scan range", &s.scanRange, 50, 1000, "%.0fm"); Toggle("Low CPU mode", &s.lowCpu); Toggle("Debug log", &s.debugLog); } } break;
    case 70: if (left) { CARD("Appearance") { if (Combo("Language", &s.lang, langs, 2)) {} Slider("UI scale", &s.uiScale, 0.6f, 1.6f, "%.2fx"); Slider("Rounding", &s.rounding, 0, 40, "%.0f");
                Toggle("Glow", &s.glow); Slider("Glow strength", &s.glowStrength, 0, 1, "%.2f"); } }
             else { CARD("Behavior") { Toggle("Animations", &s.animations); Slider("Animation speed", &s.animSpeed, 1, 6, "%.1fx"); Toggle("Particles", &s.particles); Toggle("Dim screen", &s.dimScreen); Toggle("Lock menu", &s.lockMenu); } } break;
    case 71: if (left) { CARD("Account") { Toggle("Show watermark", &s.showWatermark); Toggle("Show FPS", &s.showFps); Toggle("Sound effects", &s.soundEffects); } }
             else { CARD("Notifications") { Toggle("Notifications", &s.notifications); Toggle("Auto start", &s.autoStart); Toggle("Haptics", &s.haptics); } } break;
    case 72: if (left) { CARD("Panic") { Toggle("Panic key", &s.panicKey); Toggle("Streamer mode", &s.streamerMode); Toggle("Hide on start", &s.hideOnStart); } }
             else { CARD("Menu") { Toggle("Auto close menu", &s.autoCloseMenu); Toggle("Reset on exit", &s.resetOnExit); } } break;
    }
}

static void DrawPreview(ImDrawList* dl, ImVec2 p0, ImVec2 p1, ImTextureID tex) {
    State& s = g;
    dl->AddRectFilled(p0, p1, C(0.10f, 0.13f, 0.21f), rnd(16));
    dl->AddRectFilled(P(p0.x, p0.y + (p1.y - p0.y) * .5f), p1, C(0.03f, 0.04f, 0.07f, .6f), rnd(16), ImDrawFlags_RoundCornersBottom);
    float sw = p1.x - p0.x, sh = p1.y - p0.y, k = (sw / 260.f < sh / 380.f) ? sw / 260.f : sh / 380.f;
    float ox = p0.x + (sw - 260.f * k) * .5f, oy = p0.y + (sh - 380.f * k) * .5f;
    auto V = [&](float x, float y) { return P(ox + x * k, oy + y * k); };
    dl->PushClipRect(p0, p1, true);

    bool on = s.esp;
    ImU32 tint = s.chams ? Col(s.chamsVisible, s.chamsOpacity / 100.f + .2f) : C(1, 1, 1);
    if (tex) {
        dl->AddImage(tex, V(81, 52), V(179, 332), P(0, 0), P(1, 1), tint);
    } else {
        ImU32 skin = s.chams ? tint : Hex(0xf4c9a3), hair = cAccent();
        dl->AddLine(V(106, 140), V(84, 190), skin, 9 * k); dl->AddLine(V(154, 140), V(178, 172), skin, 9 * k);
        dl->AddRectFilled(V(108, 244), V(121, 316), skin, 6 * k); dl->AddRectFilled(V(139, 244), V(152, 316), skin, 6 * k);
        dl->AddCircleFilled(V(130, 96), 29 * k, hair);
        ImVec2 sk[4] = { V(100, 188), V(160, 188), V(174, 246), V(86, 246) }; dl->AddConvexPolyFilled(sk, 4, Hex(0x2b2f45));
        ImVec2 bl[4] = { V(106, 126), V(154, 126), V(160, 190), V(100, 190) }; dl->AddConvexPolyFilled(bl, 4, Hex(0xf3e6c8));
        dl->AddCircleFilled(V(130, 94), 17 * k, skin);
        dl->AddCircleFilled(V(123, 99), 2.6f * k, Hex(0x1b1330)); dl->AddCircleFilled(V(137, 99), 2.6f * k, Hex(0x1b1330));
    }
    if (on) {
        ImU32 bc = Col(s.followTheme ? kAccent : s.boxColor);
        auto box = [&](float th, ImU32 col) {
            if (s.boxStyle == 0) {
                auto poly3 = [&](ImVec2 a, ImVec2 b, ImVec2 c) { ImVec2 pts[3] = { a, b, c }; dl->AddPolyline(pts, 3, col, 0, th); };
                poly3(V(77,72), V(77,48), V(99,48));      poly3(V(162,48), V(184,48), V(184,72));
                poly3(V(184,314), V(184,338), V(162,338)); poly3(V(99,338), V(77,338), V(77,314));
            } else if (s.boxStyle == 1) dl->AddRect(V(77, 48), V(184, 338), col, 2 * k, 0, th);
            else {
                dl->AddRect(V(72, 60), V(172, 338), col, 0, 0, th); dl->AddRect(V(85, 46), V(185, 324), col, 0, 0, th);
                dl->AddLine(V(72,60), V(85,46), col, th); dl->AddLine(V(172,60), V(185,46), col, th); dl->AddLine(V(72,338), V(85,324), col, th); dl->AddLine(V(172,338), V(185,324), col, th);
            }
        };
        if (s.boxes) { if (s.espGlow) box(s.thickness * k * 4.f, Mul(bc, .18f)); box(s.thickness * k, bc); }
        if (s.lines) dl->AddLine(V(130, 338), V(130, 380), Mul(Col(s.lineColor), .85f), 1.5f * k);
        if (s.skeleton) {
            ImU32 w = C(1, 1, 1, .9f); float t = 2 * k;
            auto L = [&](float a, float b, float c, float d) { dl->AddLine(V(a, b), V(c, d), w, t); };
            L(130.5f,84,130.5f,177); L(108,118,151,118); L(108,118,102.5f,143.5f); L(102.5f,143.5f,120,154); L(151,118,150,143.5f); L(150,143.5f,127,154);
            L(114,177,147,177); L(114.4f,177,106.8f,254); L(106.8f,254,104.7f,308); L(146.6f,177,152,254); L(152,254,162.8f,308);
            const float J[7][2] = { {130.5f,177},{108,118},{151,118},{102.5f,143.5f},{150,143.5f},{106.8f,254},{152,254} };
            for (auto& j : J) dl->AddCircleFilled(V(j[0], j[1]), 2.5f * k, w);
        }
        if (s.headCircle) dl->AddCircle(V(130.5f, 82), 23 * k, bc, 24, 2 * k);
        ImFont* f = ImGui::GetFont();
        if (s.labels) { const char* n = T("Enemy"); ImVec2 ts = ImGui::CalcTextSize(n); dl->AddText(f, ImGui::GetFontSize() * 1.05f, P(V(130, 0).x - ts.x * .525f, V(0, 24).y), Col(s.nameColor), n); }
        ImU32 hc = s.healthByHp ? Hex(0x4ade80) : Col(s.hpColor);
        if (s.health) {
            dl->AddRectFilled(V(63, 48), V(69, 338), C(0, 0, 0, .5f), 3 * k);
            dl->AddRectFilled(V(63, 338 - 290 * .87f), V(69, 338), hc, 3 * k);
            ImVec2 ts = ImGui::CalcTextSize("87"); dl->AddText(P(V(58, 0).x - ts.x, V(0, 50).y), hc, "87");
        }
        if (s.dist) { ImVec2 ts = ImGui::CalcTextSize("42m"); dl->AddText(P(V(58, 0).x - ts.x, V(0, 68).y), Col(s.nameColor), "42m"); }
    }
    dl->PopClipRect();
}static void Watermark() {
    if (!g.showWatermark) return;
    ImGuiIO& io = ImGui::GetIO();
    float fs = ImGui::GetFontSize() * 0.92f;
    char fps[24]; snprintf(fps, sizeof fps, "FPS %d", (int)(io.Framerate + .5f));
    const char* items[5] = { "Halas client", "Berda", fps, "Integrated", "Lifetime" };
    int cnt = 5; float padX = sc(10), gap = sc(8), x = sc(10) + padX + sc(20) + gap;
    float w = padX + sc(20) + gap;
    for (int i = 0; i < cnt; i++) { if (i == 2 && !g.showFps) continue; w += gap + 1 + gap + sc(8) + ImGui::GetFont()->CalcTextSizeA(fs, 1000, 0, items[i]).x; }
    w += padX; (void)x;
    float h = sc(30);
    ImGui::SetNextWindowPos(P(sc(10), sc(10)));
    ImGui::SetNextWindowSize(P(w, h));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, P(0, 0));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0);
    ImGui::Begin("##hl_wm", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoFocusOnAppearing | ImGuiWindowFlags_NoNav | ImGuiWindowFlags_NoScrollbar);
    ImDrawList* dl = ImGui::GetWindowDrawList();
    ImVec2 p = ImGui::GetWindowPos();
    if (ImGui::InvisibleButton("##wmb", P(w, h))) menuOpen = !menuOpen;
    if (g.glow) for (int i = 0; i < 8; i++) dl->AddRect(P(p.x - i, p.y - i), P(p.x + w + i, p.y + h + i), Mul(cAccent(), g.glowStrength * .05f * (1.f - i / 8.f)), h * .5f + i, 0, 2);
    dl->AddRectFilled(p, P(p.x + w, p.y + h), C(1, 1, 1), h * .5f);
    dl->AddRect(p, P(p.x + w, p.y + h), Hex(0xe3e8f2), h * .5f);
    float blink = g.animations ? (0.6f + 0.4f * sinf((float)ImGui::GetTime() * 2.8f)) : 1.f;
    DrawN(dl, P(p.x + padX + sc(10), p.y + h * .5f), sc(17), Mul(cAccent(), blink));
    float cx = p.x + padX + sc(20) + gap;
    ImFont* f = ImGui::GetFont();
    for (int i = 0; i < cnt; i++) {
        if (i == 2 && !g.showFps) continue;
        cx += gap; dl->AddLine(P(cx, p.y + h * .5f - sc(6)), P(cx, p.y + h * .5f + sc(6)), Hex(0xd9dee8), 1.f); cx += 1 + gap;
        dl->AddCircleFilled(P(cx + sc(3), p.y + h * .5f), sc(2.6f), cAccent()); cx += sc(8);
        dl->AddText(f, fs, P(cx, p.y + (h - fs) * .5f), cText(), items[i]);
        cx += f->CalcTextSizeA(fs, 1000, 0, items[i]).x;
    }
    ImGui::End();
    ImGui::PopStyleVar(2);
}

void SetupStyle() {
    ImGuiStyle& st = ImGui::GetStyle();
    st.WindowBorderSize = 1.f; st.PopupBorderSize = 1.f; st.ScrollbarSize = 4.f; st.ScrollbarRounding = 4.f; st.FrameRounding = 8.f; st.PopupRounding = 10.f;
    ImVec4* c = st.Colors;
    c[ImGuiCol_WindowBg]  = ImVec4(0.97f, 0.975f, 0.985f, 0.82f);
    c[ImGuiCol_PopupBg]   = ImVec4(1, 1, 1, 0.98f);
    c[ImGuiCol_Border]    = ImVec4(1, 1, 1, 0.75f);
    c[ImGuiCol_Text]      = ImVec4(0.118f, 0.161f, 0.231f, 1);
    c[ImGuiCol_ScrollbarBg] = ImVec4(0, 0, 0, 0);
    c[ImGuiCol_ScrollbarGrab] = ImVec4(0.12f, 0.16f, 0.23f, 0.25f);
    c[ImGuiCol_Header] = ImVec4(0.145f, 0.388f, 0.922f, 0.18f);
    c[ImGuiCol_HeaderHovered] = ImVec4(0.145f, 0.388f, 0.922f, 0.28f);
    c[ImGuiCol_HeaderActive] = ImVec4(0.145f, 0.388f, 0.922f, 0.38f);
}

void LoadFonts(const char* ttfPath, float size) {
    ImGuiIO& io = ImGui::GetIO();
    ImFont* f = ttfPath ? io.Fonts->AddFontFromFileTTF(ttfPath, size, nullptr, io.Fonts->GetGlyphRangesCyrillic()) : nullptr;
    if (!f) io.Fonts->AddFontDefault();
}

void Draw(ImTextureID previewTexture) {
    ImGuiIO& io = ImGui::GetIO();
    if (ImGui::IsKeyPressed(ImGuiKey_Insert, false)) menuOpen = !menuOpen;
    io.FontGlobalScale = g.uiScale;

    static float openA = 0.f;
    openA = Anim(openA, menuOpen ? 1.f : 0.f, 12.f);
    Watermark();
    UpdateParticles();
    if (openA < 0.01f) return;

    ImDrawList* bg = ImGui::GetBackgroundDrawList();
    if (g.dimScreen) bg->AddRectFilled(P(0, 0), io.DisplaySize, C(0, 0, 0, .55f * openA));

    const float W = sc(880), H = sc(560), sideW = sc(204), pad = sc(18);
    ImGui::SetNextWindowSize(P(W, H), ImGuiCond_Always);
    ImGui::SetNextWindowPos(P((io.DisplaySize.x - W - sc(314)) * .5f, (io.DisplaySize.y - H) * .5f + sc(10)), ImGuiCond_FirstUseEver);
    ImGui::PushStyleVar(ImGuiStyleVar_Alpha, openA);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, rnd(24));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, P(0, 0));
    ImGuiWindowFlags wf = ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoSavedSettings;
    if (g.lockMenu) wf |= ImGuiWindowFlags_NoMove;
    ImVec2 wpos(0, 0);
    ImGui::Begin("##halas_main", nullptr, wf);
    wpos = ImGui::GetWindowPos();
    ImDrawList* dl = ImGui::GetWindowDrawList();

    if (g.glow) for (int i = 0; i < 16; i++)
        bg->AddRect(P(wpos.x - i * 2, wpos.y - i * 2), P(wpos.x + W + i * 2, wpos.y + H + i * 2), Mul(cAccent(), openA * g.glowStrength * .07f * (1.f - i / 16.f)), rnd(24) + i * 2, 0, 3);

    dl->AddRectFilled(wpos, P(wpos.x + sideW, wpos.y + H), C(1, 1, 1, .45f), rnd(24), ImDrawFlags_RoundCornersLeft);
    dl->AddLine(P(wpos.x + sideW, wpos.y), P(wpos.x + sideW, wpos.y + H), cLine());
    dl->AddRectFilled(P(wpos.x + W * .5f - sc(23), wpos.y + sc(7)), P(wpos.x + W * .5f + sc(23), wpos.y + sc(11)), C(0.12f, 0.16f, 0.23f, .22f), sc(2));

    static int prevPage = -1; static float pageAnim = 1.f, hlY = 0.f;
    ImGui::SetCursorPos(P(0, 0));
    ImGui::BeginChild("##side", P(sideW, H), false, ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
    {
        ImDrawList* sd = ImGui::GetWindowDrawList();
        ImVec2 sp = ImGui::GetWindowPos();
        DrawN(sd, P(sp.x + sc(34), sp.y + sc(38)), sc(28), cAccent());
        { float x = sp.x + sc(54); const char* b = "HALAS"; ImFont* f = ImGui::GetFont(); float fs = ImGui::GetFontSize() * 1.1f;
          for (const char* ch = b; *ch; ch++) { char t[2] = { *ch, 0 }; sd->AddText(f, fs, P(x + .5f, sp.y + sc(38) - fs * .5f), cText(), t); sd->AddText(f, fs, P(x, sp.y + sc(38) - fs * .5f), cText(), t); x += f->CalcTextSizeA(fs, 1000, 0, t).x + fs * .14f; } }
        float y = sc(66); const float itemH = sc(36);
        float targetY = 0; int idx = 0;
        float yy = y; for (int gi = 0; gi < 3; gi++) { yy += sc(30); for (int i = 0; i < 8; i++) if (kPages[i].group == gi) { if (i == currentPage) targetY = yy; yy += itemH; } }
        if (prevPage < 0) hlY = targetY;
        hlY = Anim(hlY, targetY, 16.f);
        ImU32 hc = Hex(kPages[currentPage].color);
        sd->AddRectFilled(P(sp.x + sc(12), sp.y + hlY), P(sp.x + sideW - sc(12), sp.y + hlY + itemH), Mul(hc, .20f), sc(12));
        sd->AddRect(P(sp.x + sc(12), sp.y + hlY), P(sp.x + sideW - sc(12), sp.y + hlY + itemH), Mul(hc, .5f), sc(12));
        for (int gi = 0; gi < 3; gi++) {
            std::string up = Upper(T(kGroups[gi]));
            sd->AddText(ImGui::GetFont(), ImGui::GetFontSize() * .74f, P(sp.x + sc(22), sp.y + y + sc(14)), Hex(kGroupCol[gi]), up.c_str());
            y += sc(30);
            for (int i = 0; i < 8; i++) {
                if (kPages[i].group != gi) continue;
                ImGui::SetCursorPos(P(sc(12), y)); ImGui::PushID(i);
                bool clk = ImGui::InvisibleButton("##nav", P(sideW - sc(24), itemH)); bool hov = ImGui::IsItemHovered(); ImGui::PopID();
                if (clk) { currentPage = i; Burst(P(sp.x + sideW * .5f, sp.y + y + itemH * .5f)); }
                ImU32 col = Mul(Hex(kPages[i].color), (i == currentPage || hov) ? 1.f : .82f);
                DrawIcon(i, sd, P(sp.x + sc(34), sp.y + y + itemH * .5f), sc(8.5f), col);
                sd->AddText(P(sp.x + sc(54), sp.y + y + (itemH - ImGui::GetFontSize()) * .5f), col, T(kPages[i].id));
                y += itemH; idx++;
            }
        }
        float uy = H - sc(54);
        sd->AddLine(P(sp.x + sc(12), sp.y + uy), P(sp.x + sideW - sc(12), sp.y + uy), cLine());
        ImVec2 uc = P(sp.x + sc(30), sp.y + uy + sc(28));
        sd->AddCircleFilled(uc, sc(17), Hex(0x0f1420), 24); DrawN(sd, uc, sc(20), C(1, 1, 1));
        sd->AddText(P(sp.x + sc(54), sp.y + uy + sc(10)), cText(), "halas_user");
        sd->AddText(ImGui::GetFont(), ImGui::GetFontSize() * .82f, P(sp.x + sc(54), sp.y + uy + sc(28)), cMuted(), T("Tier: Lifetime"));
    }
    ImGui::EndChild();

    if (prevPage != currentPage) { pageAnim = 0.f; prevPage = currentPage; }
    pageAnim = Anim(pageAnim, 1.f, 12.f);

    const PageDef& pd = kPages[currentPage];
    int& tab = g_tab[currentPage]; if (tab >= pd.ntabs) tab = 0;
    {
        ImFont* f = ImGui::GetFont(); float fs = ImGui::GetFontSize();
        float tx = wpos.x + sideW + pad, ty = wpos.y + sc(16), th = sc(40), tp = sc(4), padT = sc(18);
        float wsum = 0, ws[3];
        for (int i = 0; i < pd.ntabs; i++) { ws[i] = f->CalcTextSizeA(fs, 1000, 0, T(pd.tabs[i])).x + padT * 2; wsum += ws[i]; }
        dl->AddRectFilled(P(tx, ty), P(tx + wsum + tp * 2 + sc(2) * (pd.ntabs - 1), ty + th), C(1, 1, 1, .45f), sc(14));
        static float pillX = 0, pillW = 0; float cx = tx + tp, tgtX = cx, tgtW = ws[0];
        for (int i = 0; i < pd.ntabs; i++) { if (i == tab) { tgtX = cx; tgtW = ws[i]; } cx += ws[i] + sc(2); }
        if (pillW == 0) { pillX = tgtX; pillW = tgtW; }
        pillX = Anim(pillX, tgtX, 16.f); pillW = Anim(pillW, tgtW, 16.f);
        dl->AddRectFilled(P(pillX, ty + tp), P(pillX + pillW, ty + th - tp), C(1, 1, 1, .95f), sc(11));
        cx = tx + tp;
        for (int i = 0; i < pd.ntabs; i++) {
            ImGui::SetCursorScreenPos(P(cx, ty + tp)); ImGui::PushID(100 + i);
            if (ImGui::InvisibleButton("##tab", P(ws[i], th - tp * 2))) { tab = i; pageAnim = 0.f; Burst(P(cx + ws[i] * .5f, ty + th * .5f)); }
            ImGui::PopID();
            const char* t = T(pd.tabs[i]); ImVec2 ts = f->CalcTextSizeA(fs, 1000, 0, t);
            dl->AddText(P(cx + (ws[i] - ts.x) * .5f, ty + (th - ts.y) * .5f), i == tab ? cText() : cMuted(), t);
            cx += ws[i] + sc(2);
        }
        float lw = sc(40), lx = wpos.x + W - pad - sc(34) - sc(10) - lw * 2, lyy = ty + sc(6);
        dl->AddRect(P(lx, lyy), P(lx + lw * 2, lyy + sc(28)), cBorder(), sc(14));
        for (int i = 0; i < 2; i++) {
            ImGui::SetCursorScreenPos(P(lx + i * lw, lyy)); ImGui::PushID(200 + i);
            if (ImGui::InvisibleButton("##lang", P(lw, sc(28)))) { g.lang = i == 0 ? 1 : 0; Burst(P(lx + i * lw + lw * .5f, lyy + sc(14))); }
            ImGui::PopID();
            bool sel = (i == 0) == (g.lang == 1);
            if (sel) dl->AddRectFilled(P(lx + i * lw + 2, lyy + 2), P(lx + i * lw + lw - 2, lyy + sc(26)), cAccent(), sc(12));
            const char* t = i == 0 ? "RU" : "EN"; ImVec2 ts = ImGui::CalcTextSize(t);
            dl->AddText(P(lx + i * lw + (lw - ts.x) * .5f, lyy + (sc(28) - ts.y) * .5f), sel ? C(1, 1, 1) : cMuted(), t);
        }
        ImVec2 xc = P(wpos.x + W - pad - sc(14), ty + sc(20));
        ImGui::SetCursorScreenPos(P(xc.x - sc(14), xc.y - sc(14)));
        if (ImGui::InvisibleButton("##close", P(sc(28), sc(28)))) menuOpen = false;
        bool hov = ImGui::IsItemHovered();
        dl->AddCircle(xc, sc(14), cBorder(), 24); if (hov) dl->AddCircleFilled(xc, sc(14), C(0.12f, 0.16f, 0.23f, .08f), 24);
        float d = sc(4.5f); dl->AddLine(P(xc.x - d, xc.y - d), P(xc.x + d, xc.y + d), cText(), 1.6f); dl->AddLine(P(xc.x - d, xc.y + d), P(xc.x + d, xc.y - d), cText(), 1.6f);
    }

    {
        float cx = sideW + pad, cy = sc(16) + sc(40) + sc(12) + (1.f - pageAnim) * sc(12);
        float cw = W - cx - pad, ch = H - cy - sc(16);
        float gap = sc(12), colW = (cw - gap) * .5f;
        ImGui::PushStyleVar(ImGuiStyleVar_Alpha, openA * pageAnim);
        ImGui::SetCursorPos(P(cx, cy)); ImGui::PushID(currentPage * 8 + tab);
        ImGui::BeginChild("##cl", P(colW, ch), false, ImGuiWindowFlags_NoBackground);
        PageBody(currentPage, tab, colW - sc(6), true);
        ImGui::EndChild();
        ImGui::SetCursorPos(P(cx + colW + gap, cy));
        ImGui::BeginChild("##cr", P(colW, ch), false, ImGuiWindowFlags_NoBackground);
        PageBody(currentPage, tab, colW - sc(6), false);
        ImGui::EndChild();
        ImGui::PopID();
        ImGui::PopStyleVar();
    }
    ImGui::End();
    ImGui::PopStyleVar(3);

    if (currentPage == 1) {
        ImGui::SetNextWindowPos(P(wpos.x + W + sc(14), wpos.y), ImGuiCond_Always);
        ImGui::SetNextWindowSize(P(sc(300), H), ImGuiCond_Always);
        ImGui::PushStyleVar(ImGuiStyleVar_Alpha, openA);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, rnd(24));
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, P(0, 0));
        ImGui::Begin("##halas_prev", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoFocusOnAppearing | ImGuiWindowFlags_NoBringToFrontOnFocus);
        ImVec2 pp = ImGui::GetWindowPos(); ImDrawList* pd2 = ImGui::GetWindowDrawList();
        if (g.glow) for (int i = 0; i < 16; i++)
            bg->AddRect(P(pp.x - i * 2, pp.y - i * 2), P(pp.x + sc(300) + i * 2, pp.y + H + i * 2), Mul(cAccent(), openA * g.glowStrength * .07f * (1.f - i / 16.f)), rnd(24) + i * 2, 0, 3);
        pd2->AddText(ImGui::GetFont(), ImGui::GetFontSize() * 1.1f, P(pp.x + sc(18), pp.y + sc(18)), cText(), T("ESP Preview"));
        DrawPreview(pd2, P(pp.x + sc(18), pp.y + sc(54)), P(pp.x + sc(282), pp.y + H - sc(18)), previewTexture);
        ImGui::End();
        ImGui::PopStyleVar(3);
    }
}

} // namespace halas
