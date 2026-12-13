#include <SDL.h>
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <map>
#include <random>
#include <set>
#include <string>
#include <vector>
#include "Money.h" // My own library :steamhappy:

using namespace std;

const double PI = 3.14159265358979323846;

// Window layout
const int    PANEL_W = 300;
const int    RIGHT_X = 940;
const int    WIN_W = 1240;
const int    WIN_H = 780;
const double RING_CX = 620.0;
const double RING_CY = 380.0;
const double OUTER_R = 300.0;   // outer radius 
const double INNER_R = 240.0;   // inner radius
const int    FONT_SCALE = 3;

const SDL_Rect BUTTON = { 520, 700, 200, 60 };

// Ball (Ball)
const int    BALL_R = 9;
const double TRACK_R = INNER_R - 12.0;
const double POCKET_R = INNER_R + 10.0;
const int    EXTRA_LAPS = 5;
const double ROLL_TIME_S = 7.0;
const int    BALL_SUB = 8;
const int    BALL_TEX = BALL_R * 2 + 4;

// Run rules
const Money  START_MONEY = 1000;
const SDL_Rect END_BTN = { 750, 700, 170, 60 };   
const SDL_Rect NEW_RUN = { 470, 545, 300, 60 };  


const int CHIPS[] = { 5, 10, 25, 50, 100, 250, 500, 1000 };
const int CHIP_COUNT = 8;

// again copied from the internet
static const map<char, array<uint8_t, 7>> FONT = {
    {' ', {0,0,0,0,0,0,0}},
    {'0', {0b01110,0b10001,0b10011,0b10101,0b11001,0b10001,0b01110}},
    {'1', {0b00100,0b01100,0b00100,0b00100,0b00100,0b00100,0b01110}},
    {'2', {0b01110,0b10001,0b00001,0b00010,0b00100,0b01000,0b11111}},
    {'3', {0b11110,0b00001,0b00001,0b01110,0b00001,0b00001,0b11110}},
    {'4', {0b00010,0b00110,0b01010,0b10010,0b11111,0b00010,0b00010}},
    {'5', {0b11111,0b10000,0b11110,0b00001,0b00001,0b10001,0b01110}},
    {'6', {0b00110,0b01000,0b10000,0b11110,0b10001,0b10001,0b01110}},
    {'7', {0b11111,0b00001,0b00010,0b00100,0b01000,0b01000,0b01000}},
    {'8', {0b01110,0b10001,0b10001,0b01110,0b10001,0b10001,0b01110}},
    {'9', {0b01110,0b10001,0b10001,0b01111,0b00001,0b00010,0b01100}},
    {'$', {0b00100,0b01111,0b10100,0b01110,0b00101,0b11110,0b00100}},
    {'!', {0b00100,0b00100,0b00100,0b00100,0b00100,0b00000,0b00100}},
    {'?', {0b01110,0b10001,0b00001,0b00010,0b00100,0b00000,0b00100}},
    {'A', {0b01110,0b10001,0b10001,0b11111,0b10001,0b10001,0b10001}},
    {'B', {0b11110,0b10001,0b10001,0b11110,0b10001,0b10001,0b11110}},
    {'C', {0b01110,0b10001,0b10000,0b10000,0b10000,0b10001,0b01110}},
    {'E', {0b11111,0b10000,0b10000,0b11110,0b10000,0b10000,0b11111}},
    {'F', {0b11111,0b10000,0b10000,0b11110,0b10000,0b10000,0b10000}},
    {'G', {0b01110,0b10001,0b10000,0b10111,0b10001,0b10001,0b01111}},
    {'H', {0b10001,0b10001,0b10001,0b11111,0b10001,0b10001,0b10001}},
    {'I', {0b01110,0b00100,0b00100,0b00100,0b00100,0b00100,0b01110}},
    {'L', {0b10000,0b10000,0b10000,0b10000,0b10000,0b10000,0b11111}},
    {'M', {0b10001,0b11011,0b10101,0b10101,0b10001,0b10001,0b10001}},
    {'N', {0b10001,0b11001,0b10101,0b10011,0b10001,0b10001,0b10001}},
    {'O', {0b01110,0b10001,0b10001,0b10001,0b10001,0b10001,0b01110}},
    {'P', {0b11110,0b10001,0b10001,0b11110,0b10000,0b10000,0b10000}},
    {'R', {0b11110,0b10001,0b10001,0b11110,0b10100,0b10010,0b10001}},
    {'S', {0b01111,0b10000,0b10000,0b01110,0b00001,0b00001,0b11110}},
    {'T', {0b11111,0b00100,0b00100,0b00100,0b00100,0b00100,0b00100}},
    {'U', {0b10001,0b10001,0b10001,0b10001,0b10001,0b10001,0b01110}},
    {'W', {0b10001,0b10001,0b10001,0b10101,0b10101,0b11011,0b10001}},
    {'Y', {0b10001,0b10001,0b01010,0b00100,0b00100,0b00100,0b00100}},
    {'X', {0b10001,0b10001,0b01010,0b00100,0b01010,0b10001,0b10001}},
    {'.', {0,0,0,0,0,0b00110,0b00110}},
    {'/', {0b00001,0b00010,0b00010,0b00100,0b01000,0b01000,0b10000}},
    {'D', {0b11110,0b10001,0b10001,0b10001,0b10001,0b10001,0b11110}},
    {'K', {0b10001,0b10010,0b10100,0b11000,0b10100,0b10010,0b10001}},
    {'V', {0b10001,0b10001,0b10001,0b10001,0b10001,0b01010,0b00100}},
    {'(', {0b00010,0b00100,0b01000,0b01000,0b01000,0b00100,0b00010}},
    {')', {0b01000,0b00100,0b00010,0b00010,0b00010,0b00100,0b01000}},
    {'+', {0,0b00100,0b00100,0b11111,0b00100,0b00100,0}},
    {'-', {0,0,0,0b11111,0,0,0}},
    {':', {0,0b00100,0b00100,0,0b00100,0b00100,0}},
};

// wheel order
const int WHEEL[37] = {
    0, 32, 15, 19, 4, 21, 2, 25, 17, 34, 6, 27, 13, 36, 11, 30, 8, 23, 10,
    5, 24, 16, 33, 1, 20, 14, 31, 9, 22, 18, 29, 7, 28, 12, 35, 3, 26
};

struct Color { int r, g, b; };

bool isRed(int n)
{
    static const set<int> reds = { 1, 3, 5, 7, 9, 12, 14, 16, 18, 19, 21, 23,
                                   25, 27, 30, 32, 34, 36 };
    return reds.count(n) > 0;
}

Color colorFor(int n)
{
    if (n == 0)   return { 0, 110, 0 };     // green
    if (isRed(n)) return { 255, 0, 0 };     // red
    return { 0, 0, 0 };                     // black
}


enum BetKind { BET_RED, BET_BLACK, BET_GREEN, BET_ODD, BET_EVEN, BET_NUMBER };

struct Area {
    SDL_Rect rect;
    BetKind  kind;
    int      number;
    int      mult;
    int      amount;
    string   name;
    Color    fill;
};

bool wins(const Area& a, int n)
{
    switch (a.kind) {
    case BET_RED:    return n != 0 && isRed(n);
    case BET_BLACK:  return n != 0 && !isRed(n);
    case BET_GREEN:  return n == 0;
    case BET_ODD:    return n != 0 && n % 2 == 1;
    case BET_EVEN:   return n != 0 && n % 2 == 0;
    case BET_NUMBER: return n == a.number;
    }
    return false;
}



struct Upgrade {
    string  name;
    int     level;
    int     maxLevel;
    double  baseCost;
    double  growth;     // every level costs more
    double  perLevel;
    SDL_Rect card;
    SDL_Rect buy;
};

Money upgradeCost(const Upgrade& u)
{
    return (Money)llround(u.baseCost * pow(u.growth, u.level));
}


double upgradeMult(const Upgrade& u)
{
    return pow(u.perLevel, u.level);
}

string twoDecimals(double v)
{
    char buf[32];
    snprintf(buf, sizeof(buf), "%.2f", v);
    return string(buf);
}

string compactNumber(double v)
{
    char buf[32];
    snprintf(buf, sizeof(buf), "%g", v);
    return string(buf);
}


struct Label {
    SDL_Texture* tex;
    int w, h;
};

Label createTextTexture(SDL_Renderer* ren, const string& text, int scale)
{
    Label label = { nullptr, 0, 0 };
    if (text.empty()) return label;

    const int glyphW = 5, glyphH = 7, spacing = 1;
    int cols = (int)text.size() * (glyphW + spacing) - spacing;
    int W = cols * scale;
    int H = glyphH * scale;

    vector<Uint32> pixels((size_t)W * H, 0x00000000u);

    for (size_t ci = 0; ci < text.size(); ci++) {
        map<char, array<uint8_t, 7>>::const_iterator it = FONT.find(text[ci]);
        if (it == FONT.end()) continue;

        for (int row = 0; row < glyphH; row++) {
            for (int col = 0; col < glyphW; col++) {
                if (!(it->second[row] & (1 << (glyphW - 1 - col)))) continue;

                int px = ((int)ci * (glyphW + spacing) + col) * scale;
                int py = row * scale;
                for (int dy = 0; dy < scale; dy++)
                    for (int dx = 0; dx < scale; dx++)
                        pixels[(size_t)(py + dy) * W + (px + dx)] = 0xFFFFFFFFu;
            }
        }
    }

    label.tex = SDL_CreateTexture(ren, SDL_PIXELFORMAT_ARGB8888,
        SDL_TEXTUREACCESS_STATIC, W, H);
    if (label.tex) {
        SDL_UpdateTexture(label.tex, nullptr, pixels.data(), W * (int)sizeof(Uint32));
        SDL_SetTextureBlendMode(label.tex, SDL_BLENDMODE_BLEND);
    }
    label.w = W;
    label.h = H;
    return label;
}


struct TextCache {
    SDL_Renderer* ren;
    map<string, Label> items;

    Label& get(const string& text, int scale)
    {
        string key = to_string(scale) + "|" + text;
        map<string, Label>::iterator it = items.find(key);
        if (it == items.end())
            it = items.insert(make_pair(key, createTextTexture(ren, text, scale))).first;
        return it->second;
    }

    int width(const string& text, int scale) const
    {
        return text.empty() ? 0 : ((int)text.size() * 6 - 1) * scale;
    }

    void draw(const string& text, int scale, int x, int y, Color c)
    {
        Label& l = get(text, scale);
        if (!l.tex) return;
        SDL_SetTextureColorMod(l.tex, (Uint8)c.r, (Uint8)c.g, (Uint8)c.b);
        SDL_Rect dst = { x, y, l.w, l.h };
        SDL_RenderCopy(ren, l.tex, nullptr, &dst);
    }

    void drawCentered(const string& text, int scale, int cx, int cy, Color c)
    {
        draw(text, scale, cx - width(text, scale) / 2, cy - (7 * scale) / 2, c);
    }

    void trim()
    {
        if (items.size() > 300) clear();
    }

    void clear()
    {
        for (map<string, Label>::iterator it = items.begin(); it != items.end(); ++it)
            if (it->second.tex) SDL_DestroyTexture(it->second.tex);
        items.clear();
    }
};

// drawing helpers

void fillRect(SDL_Renderer* ren, const SDL_Rect& rc, Color c)
{
    SDL_SetRenderDrawColor(ren, (Uint8)c.r, (Uint8)c.g, (Uint8)c.b, 255);
    SDL_RenderFillRect(ren, &rc);
}

void borderRect(SDL_Renderer* ren, const SDL_Rect& rc, int th, Color c)
{
    SDL_Rect top = { rc.x, rc.y, rc.w, th };
    SDL_Rect bottom = { rc.x, rc.y + rc.h - th, rc.w, th };
    SDL_Rect left = { rc.x, rc.y, th, rc.h };
    SDL_Rect right = { rc.x + rc.w - th, rc.y, th, rc.h };
    fillRect(ren, top, c);
    fillRect(ren, bottom, c);
    fillRect(ren, left, c);
    fillRect(ren, right, c);
}

// darkens an area 
void dimRect(SDL_Renderer* ren, const SDL_Rect& rc, Uint8 alpha)
{
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(ren, 0, 0, 0, alpha);
    SDL_RenderFillRect(ren, &rc);
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_NONE);
}

bool inRect(const SDL_Rect& r, int x, int y)
{
    return x >= r.x && x < r.x + r.w && y >= r.y && y < r.y + r.h;
}

SDL_Texture* createRingTexture(SDL_Renderer* ren)
{
    const double step = 360.0 / 37.0;
    vector<Uint32> pixels((size_t)WIN_W * WIN_H);

    for (int y = 0; y < WIN_H; y++) {
        for (int x = 0; x < WIN_W; x++) {
            int sumR = 0, sumG = 0, sumB = 0;


            for (int sy = 0; sy < 2; sy++) {
                for (int sx = 0; sx < 2; sx++) {
                    double dx = x + 0.25 + 0.5 * sx - RING_CX;
                    double dy = y + 0.25 + 0.5 * sy - RING_CY;
                    double r = sqrt(dx * dx + dy * dy);

                    Color c = { 30, 10, 46 };
                    if (r >= INNER_R && r <= OUTER_R) {
                        double ang = atan2(dx, -dy) * 180.0 / PI;
                        if (ang < 0) ang += 360.0;
                        int idx = (int)floor((ang + step / 2) / step) % 37;
                        c = colorFor(WHEEL[idx]);
                    }
                    sumR += c.r; sumG += c.g; sumB += c.b;
                }
            }
            pixels[(size_t)y * WIN_W + x] = 0xFF000000u
                | ((Uint32)(sumR / 4) << 16)
                | ((Uint32)(sumG / 4) << 8)
                | (Uint32)(sumB / 4);
        }
    }

    SDL_Texture* tex = SDL_CreateTexture(ren, SDL_PIXELFORMAT_ARGB8888,
        SDL_TEXTUREACCESS_STATIC, WIN_W, WIN_H);
    if (tex) SDL_UpdateTexture(tex, nullptr, pixels.data(), WIN_W * (int)sizeof(Uint32));
    return tex;
}

// satisfying math problems to make ball satisfying (DONT TOUCH IT)
SDL_Texture* createBallTexture(SDL_Renderer* ren, int subX, int subY)
{
    const int D = BALL_TEX;
    const double cx = D / 2.0 + (double)subX / BALL_SUB;
    const double cy = D / 2.0 + (double)subY / BALL_SUB;
    vector<Uint32> pixels((size_t)D * D, 0x00000000u);

    for (int y = 0; y < D; y++) {
        for (int x = 0; x < D; x++) {
            int cover = 0;
            for (int sy = 0; sy < 4; sy++) {
                for (int sx = 0; sx < 4; sx++) {
                    double dx = x + (sx + 0.5) / 4.0 - cx;
                    double dy = y + (sy + 0.5) / 4.0 - cy;
                    if (dx * dx + dy * dy <= (double)BALL_R * BALL_R) cover++;
                }
            }
            if (!cover) continue;

            double hx = x + 0.5 - (cx - 3.0);
            double hy = y + 0.5 - (cy - 3.0);
            double d = sqrt(hx * hx + hy * hy) / (BALL_R * 2.0);
            double f = 1.25 - 0.6 * d;

            Uint32 r = (Uint32)min(255.0, 240.0 * f);
            Uint32 g = (Uint32)min(255.0, 200.0 * f);
            Uint32 b = (Uint32)min(255.0, 20.0 * f);
            Uint32 a = (Uint32)(cover * 255 / 16);
            pixels[(size_t)y * D + x] = (a << 24) | (r << 16) | (g << 8) | b;
        }
    }

    SDL_Texture* tex = SDL_CreateTexture(ren, SDL_PIXELFORMAT_ARGB8888,
        SDL_TEXTUREACCESS_STATIC, D, D);
    if (tex) {
        SDL_UpdateTexture(tex, nullptr, pixels.data(), D * (int)sizeof(Uint32));
        SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_BLEND);
    }
    return tex;
}

// draw ball as a circle
void drawBall(SDL_Renderer* ren, const vector<SDL_Texture*>& tex,
    double angleDeg, double radius, Uint8 alpha)
{
    double a = angleDeg * PI / 180.0;
    double bx = RING_CX + radius * sin(a);
    double by = RING_CY - radius * cos(a);

    long qx = lround(bx * BALL_SUB);
    long qy = lround(by * BALL_SUB);
    int ix = (int)(qx / BALL_SUB), sx = (int)(qx % BALL_SUB);
    int iy = (int)(qy / BALL_SUB), sy = (int)(qy % BALL_SUB);

    SDL_Texture* t = tex[sy * BALL_SUB + sx];
    if (!t) return;
    SDL_SetTextureAlphaMod(t, alpha);
    SDL_Rect dst = { ix - BALL_TEX / 2, iy - BALL_TEX / 2, BALL_TEX, BALL_TEX };
    SDL_RenderCopy(ren, t, nullptr, &dst);
}



int main(int argc, char* argv[])
{
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        cerr << "SDL_Init failed: " << SDL_GetError() << "\n";
        return 1;
    }

    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "1");

    SDL_Window* window = SDL_CreateWindow(
        "Roulette",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        WIN_W, WIN_H, SDL_WINDOW_SHOWN);
    SDL_Renderer* renderer = window
        ? SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC)
        : nullptr;

    if (!window || !renderer) {
        cerr << "Setup failed: " << SDL_GetError() << "\n";
        if (renderer) SDL_DestroyRenderer(renderer);
        if (window) SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    SDL_Texture* ring = createRingTexture(renderer);

    vector<SDL_Texture*> ballTex(BALL_SUB * BALL_SUB, nullptr);
    for (int sy = 0; sy < BALL_SUB; sy++)
        for (int sx = 0; sx < BALL_SUB; sx++)
            ballTex[sy * BALL_SUB + sx] = createBallTexture(renderer, sx, sy);

    vector<Label> labels(37);
    for (int i = 0; i < 37; i++)
        labels[i] = createTextTexture(renderer, to_string(WHEEL[i]), FONT_SCALE);

    TextCache text;
    text.ren = renderer;

    // Colors
    const Color GOLD = { 255, 215, 0 };
    const Color WHITE = { 255, 255, 255 };
    const Color PANEL_BG = { 44, 18, 66 };
    const Color BTN = { 90, 50, 140 };
    const Color BTN_HOT = { 120, 80, 180 };
    const Color BTN_OFF = { 80, 70, 95 };
    const Color EDGE = { 150, 110, 200 };
    const Color EDGE_HOT = { 235, 210, 255 };
    const Color BUY = { 40, 170, 70 };
    const Color BUY_HOT = { 60, 205, 95 };
    const Color BUY_EDGE = { 215, 160, 30 };
    const Color HINT = { 175, 150, 205 };
    const Color RED_TEXT = { 255, 100, 100 };

    // Betting
    vector<Area> areas;
    areas.push_back({ { 10, 20, 88, 80 },  BET_RED,   0, 2,  0, "RED",   { 200, 25, 25 } });
    areas.push_back({ { 106, 20, 88, 80 }, BET_BLACK, 0, 2,  0, "BLACK", { 0, 0, 0 } });
    areas.push_back({ { 202, 20, 88, 80 }, BET_GREEN, 0, 36, 0, "GREEN", { 0, 120, 0 } });
    areas.push_back({ { 10, 112, 136, 56 },  BET_ODD,  0, 2, 0, "ODD",  BTN });
    areas.push_back({ { 154, 112, 136, 56 }, BET_EVEN, 0, 2, 0, "EVEN", BTN });
    for (int n = 1; n <= 36; n++) {
        int row = (n - 1) / 6, col = (n - 1) % 6;
        SDL_Rect rc = { 13 + col * 46, 212 + row * 42, 44, 40 };
        areas.push_back({ rc, BET_NUMBER, n, 36, 0, to_string(n), colorFor(n) });
    }

    // chip chip chip
    const SDL_Rect MINUS = { 10, 484, 44, 44 };
    const SDL_Rect PLUS = { 246, 484, 44, 44 };
    const SDL_Rect CLEAR = { 10, 574, 280, 44 };
    int chipIdx = 1;   // $10

    Money money = START_MONEY;

    // upgrades stufff
    vector<Upgrade> upgrades;
    {
        Upgrade luck = { "BETTER LUCK", 0, 30, 40, 1.6, 1.1,  { RIGHT_X + 10, 80,  280, 200 }, { RIGHT_X + 20, 80 + 138,  140, 46 } };
        Upgrade speed = { "FAST SPINS", 0, 35, 30, 1.45, 1.05, { RIGHT_X + 10, 290, 280, 200 }, { RIGHT_X + 20, 290 + 138, 140, 46 } };
        upgrades.push_back(luck);
        upgrades.push_back(speed);
    }

    const double step = 360.0 / 37.0;
    const double textR = (OUTER_R + INNER_R) / 2.0;

    mt19937 rng((unsigned)random_device {}());
    uniform_int_distribution<int> pocketDist(0, 36);

    // Round / ball state
    bool ballVisible = false;
    bool rolling = false;
    Uint64 rollStart = 0;
    int startIdx = 0, targetIdx = 0;
    double totalAngle = 0.0;
    double ballAngle = 0.0, ballRadius = POCKET_R;
    double frameDelta = 0.0;
    double rollDuration = ROLL_TIME_S;
    int rolledBet = 0;
    int resultNumber = -1;
    string message = "PLACE YOUR BETS";
    Color messageColor = WHITE;

    // Run stats 
    int runNumber = 1;
    int spins = 0;
    Money biggestWin = 0;
    Money peak = START_MONEY;
    Money bestPeak = START_MONEY;
    bool newRecord = false;
    bool gameOver = false;
    float gameOverTimer = 0.0f;         
    float endConfirmTimer = 0.0f;      

    // save file: line 1 = best peak, line 2 = runs you lost
    int runsPlayed = 0;
    {
        ifstream f("best.txt");
        if (f) { f >> bestPeak; f >> runsPlayed; }
    }
    runNumber = runsPlayed + 1;        

    auto totalBet = [&]() {
        int sum = 0;
        for (size_t i = 0; i < areas.size(); i++) sum += areas[i].amount;
        return sum;
        };


    auto payoutFor = [&](int number) {
        int sum = 0;
        for (size_t i = 0; i < areas.size(); i++)
            if (areas[i].amount > 0 && wins(areas[i], number))
                sum += areas[i].amount * areas[i].mult;
        return sum;
        };

    // fresh run: everything resets (upgrades too), only the save file survives
    auto newRun = [&]() {
        money = START_MONEY;
        for (size_t i = 0; i < areas.size(); i++) areas[i].amount = 0;
        for (size_t i = 0; i < upgrades.size(); i++) upgrades[i].level = 0;
        spins = 0;
        biggestWin = 0;
        peak = START_MONEY;
        newRecord = false;
        gameOver = false;
        gameOverTimer = 0.0f;
        endConfirmTimer = 0.0f;
        resultNumber = -1;
        ballVisible = false;
        ++runNumber;
        message = "NEW RUN PLACE YOUR BETS";
        messageColor = WHITE;
        };

    // run is lost
    auto endRun = [&]() {
        gameOver = true;
        gameOverTimer = 0.0f;
        endConfirmTimer = 0.0f;
        ++runsPlayed;
        if (peak > bestPeak) {
            bestPeak = peak;
            newRecord = true;
        }
        ofstream f("best.txt");
        if (f) f << bestPeak << "\n" << runsPlayed;
        };

    auto canEndRun = [&]() { return !rolling && !gameOver && gameOverTimer <= 0.0f; };

    bool running = true;
    SDL_Event event;
    Uint64 prevTicks = SDL_GetPerformanceCounter();

    while (running) {
        text.trim();

        // time since the last frame
        Uint64 nowTicks = SDL_GetPerformanceCounter();
        float dt = (float)((nowTicks - prevTicks) / (double)SDL_GetPerformanceFrequency());
        prevTicks = nowTicks;
        if (dt > 0.05f) dt = 0.05f;

        if (endConfirmTimer > 0.0f) endConfirmTimer = max(0.0f, endConfirmTimer - dt);

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) running = false;
            if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_ESCAPE) running = false;

            if (event.type != SDL_MOUSEBUTTONDOWN) continue;
            int cx = event.button.x, cy = event.button.y;

            bool onEnd = inRect(END_BTN, cx, cy);
            if (!onEnd) endConfirmTimer = 0.0f;      

           
            if (gameOver) {
                if (event.button.button == SDL_BUTTON_LEFT && inRect(NEW_RUN, cx, cy)) newRun();
                continue;
            }

            if (rolling || gameOverTimer > 0.0f) continue;

            if (event.button.button == SDL_BUTTON_LEFT) {

                if (onEnd) {
                    if (endConfirmTimer > 0.0f) endRun();     
                    else endConfirmTimer = 3.0f;              
                    continue;
                }

                for (size_t i = 0; i < areas.size(); i++) {
                    if (inRect(areas[i].rect, cx, cy) && totalBet() + CHIPS[chipIdx] <= money)
                        areas[i].amount += CHIPS[chipIdx];
                }

                if (inRect(MINUS, cx, cy)) chipIdx = max(0, chipIdx - 1);
                if (inRect(PLUS, cx, cy))  chipIdx = min(CHIP_COUNT - 1, chipIdx + 1);
                if (inRect(CLEAR, cx, cy))
                    for (size_t i = 0; i < areas.size(); i++) areas[i].amount = 0;


                for (size_t i = 0; i < upgrades.size(); i++) {
                    Upgrade& u = upgrades[i];
                    if (!inRect(u.buy, cx, cy) || u.level >= u.maxLevel) continue;

                    Money cost = upgradeCost(u);
                    if (money < cost + CHIPS[0]) {      
                        message = "NOT ENOUGH MONEY";
                        messageColor = RED_TEXT;
                    }
                    else {
                        money -= cost;
                        u.level++;
                        message = "BOUGHT " + u.name;
                        messageColor = GOLD;
                    }
                }


                int bet = totalBet();
                if (inRect(BUTTON, cx, cy) && bet > 0 && bet <= money) {
                    money -= bet;
                    rolledBet = bet;
                    spins++;

                    startIdx = pocketDist(rng);

                   
                    double luckMult = upgradeMult(upgrades[0]);
                    vector<double> weights(37);
                    for (int i = 0; i < 37; i++)
                        weights[i] = payoutFor(WHEEL[i]) > 0 ? luckMult : 1.0;
                    discrete_distribution<int> luckyDist(weights.begin(), weights.end());
                    targetIdx = luckyDist(rng);


                    rollDuration = ROLL_TIME_S / upgradeMult(upgrades[1]);
                    double delta = ((targetIdx - startIdx + 37) % 37) * step;
                    totalAngle = EXTRA_LAPS * 360.0 + delta;

                    resultNumber = -1;
                    message.clear();

                    rolling = true;
                    ballVisible = true;
                    rollStart = SDL_GetPerformanceCounter();
                    ballAngle = startIdx * step;
                    ballRadius = TRACK_R;
                    frameDelta = 0.0;
                }
            }
            else if (event.button.button == SDL_BUTTON_RIGHT) {

                for (size_t i = 0; i < areas.size(); i++)
                    if (inRect(areas[i].rect, cx, cy))
                        areas[i].amount = max(0, areas[i].amount - CHIPS[chipIdx]);
            }
        }

        // updating THE ball
        frameDelta = 0.0;
        if (rolling) {
            double elapsed = (double)(SDL_GetPerformanceCounter() - rollStart)
                / (double)SDL_GetPerformanceFrequency();
            double t = elapsed / rollDuration;
            double oldAngle = ballAngle;

            if (t >= 1.0) {
                t = 1.0;
                rolling = false;


                resultNumber = WHEEL[targetIdx];
                int winnings = 0;
                for (size_t i = 0; i < areas.size(); i++)
                    if (areas[i].amount > 0 && wins(areas[i], resultNumber))
                        winnings += areas[i].amount * areas[i].mult;
                money += winnings;

                if (winnings > biggestWin) biggestWin = winnings;
                if (money > peak) peak = money;

                int net = winnings - rolledBet;
                if (net > 0) { message = "WON $" + formatMoney(net);   messageColor = { 90, 255, 130 }; }
                else if (net < 0) { message = "LOST $" + formatMoney(-net); messageColor = RED_TEXT; }
                else { message = "PUSH";                     messageColor = WHITE; }

                if (money < CHIPS[0]) {   // Game over broke boy
                    gameOverTimer = 1.4f;
                    message = "BROKE BOY!";
                    messageColor = RED_TEXT;
                }
            }

            double eased = 1.0 - pow(1.0 - t, 3.0);         
            ballAngle = startIdx * step + totalAngle * eased;
            frameDelta = ballAngle - oldAngle;


            double d = min(1.0, max(0.0, (t - 0.8) / 0.2));
            d = d * d * (3.0 - 2.0 * d);
            ballRadius = TRACK_R + (POCKET_R - TRACK_R) * d;
        }

        // broke broke broke
        if (gameOverTimer > 0.0f && !rolling && !gameOver) {
            gameOverTimer -= dt;
            if (gameOverTimer <= 0.0f) endRun();
        }

        int mx, my;
        SDL_GetMouseState(&mx, &my);
        bool locked = rolling || gameOver || gameOverTimer > 0.0f;


        SDL_SetRenderDrawColor(renderer, 30, 10, 46, 255);
        SDL_RenderClear(renderer);
        SDL_RenderCopy(renderer, ring, nullptr, nullptr);

        // Wheel numbers
        for (int i = 0; i < 37; i++) {
            if (!labels[i].tex) continue;
            double center = i * step;                 
            double a = center * PI / 180.0;
            double px = RING_CX + textR * sin(a);
            double py = RING_CY - textR * cos(a);

            SDL_Rect dst;
            dst.w = labels[i].w;
            dst.h = labels[i].h;
            dst.x = (int)lround(px - dst.w / 2.0);
            dst.y = (int)lround(py - dst.h / 2.0);

            SDL_RenderCopyEx(renderer, labels[i].tex, nullptr, &dst,
                center, nullptr, SDL_FLIP_NONE);
        }


        if (resultNumber >= 0) {
            Color col = colorFor(resultNumber);
            if (col.r == 0 && col.g == 0 && col.b == 0) col = WHITE;
            text.drawCentered(to_string(resultNumber), 10, (int)RING_CX, (int)RING_CY - 20, col);
        }
        if (!message.empty()) {
            int msgScale = text.width(message, 4) <= 440 ? 4 : 3;
            text.drawCentered(message, msgScale, (int)RING_CX, (int)RING_CY + 60, messageColor);
        }


        if (ballVisible) {
            double travelPx = fabs(frameDelta) * PI / 180.0 * ballRadius;
            if (travelPx > 2.0) {
                const int TRAIL = 10;
                for (int k = TRAIL; k >= 1; k--) {
                    double ang = ballAngle - frameDelta * k / (TRAIL + 1);
                    Uint8 alpha = (Uint8)(200 * (TRAIL + 1 - k) / (TRAIL + 1) * 0.6);
                    drawBall(renderer, ballTex, ang, ballRadius, alpha);
                }
            }
            drawBall(renderer, ballTex, ballAngle, ballRadius, 255);
        }

        // betting panel
        SDL_Rect panel = { 0, 0, PANEL_W, WIN_H };
        fillRect(renderer, panel, PANEL_BG);
        SDL_Rect panelEdge = { PANEL_W - 3, 0, 3, WIN_H };
        fillRect(renderer, panelEdge, EDGE);

        for (size_t i = 0; i < areas.size(); i++) {
            const Area& a = areas[i];
            fillRect(renderer, a.rect, a.fill);

            bool hot = !locked && inRect(a.rect, mx, my);
            if (a.amount > 0)  borderRect(renderer, a.rect, 3, GOLD);
            else if (hot)      borderRect(renderer, a.rect, 2, EDGE_HOT);
            else               borderRect(renderer, a.rect, 1, EDGE);

            int cx = a.rect.x + a.rect.w / 2;
            int y = a.rect.y;
            int fitW = a.rect.w - 6;

            string multText = "(" + to_string(a.mult) + "X)";

            if (a.kind == BET_RED || a.kind == BET_BLACK || a.kind == BET_GREEN) {
                text.drawCentered(a.name, 2, cx, y + 18, WHITE);
                text.drawCentered(multText, 2, cx, y + 36, WHITE);
                if (a.amount > 0) {
                    string s = "$" + formatMoney(a.amount);
                    text.drawCentered(s, text.width(s, 2) <= fitW ? 2 : 1, cx, y + 62, GOLD);
                }
            }
            else if (a.kind == BET_ODD || a.kind == BET_EVEN) {
                text.drawCentered(a.name + multText, 2, cx, y + 16, WHITE);
                if (a.amount > 0) {
                    string s = "$" + formatMoney(a.amount);
                    text.drawCentered(s, text.width(s, 2) <= fitW ? 2 : 1, cx, y + 40, GOLD);
                }
            }
            else {
                text.drawCentered(a.name, 2, cx, y + 13, WHITE);
                if (a.amount > 0) {
                    string s = formatMoney(a.amount);
                    text.drawCentered(s, text.width(s, 2) <= fitW ? 2 : 1, cx, y + 30, GOLD);
                }
            }
        }

        text.draw("NUMBERS(36X)", 2, 13, 186, WHITE);

        // Chip selector
        bool minusHot = !locked && inRect(MINUS, mx, my);
        bool plusHot = !locked && inRect(PLUS, mx, my);
        fillRect(renderer, MINUS, minusHot ? BTN_HOT : BTN);
        fillRect(renderer, PLUS, plusHot ? BTN_HOT : BTN);
        text.drawCentered("-", 4, MINUS.x + MINUS.w / 2, MINUS.y + MINUS.h / 2, WHITE);
        text.drawCentered("+", 4, PLUS.x + PLUS.w / 2, PLUS.y + PLUS.h / 2, WHITE);
        text.drawCentered("BET $" + formatMoney(CHIPS[chipIdx]), 3, PANEL_W / 2 - 2, 506, GOLD);

        text.draw("TOTAL BET $" + formatMoney(totalBet()), 2, 13, 546, WHITE);

        bool clearHot = !locked && inRect(CLEAR, mx, my);
        fillRect(renderer, CLEAR, clearHot ? BTN_HOT : BTN);
        text.drawCentered("CLEAR BETS", 3, CLEAR.x + CLEAR.w / 2, CLEAR.y + CLEAR.h / 2, WHITE);

        text.draw("L-CLICK ADD", 2, 13, 650, HINT);
        text.draw("R-CLICK REMOVE", 2, 13, 672, HINT);

        // upgrades panel
        SDL_Rect rpanel = { RIGHT_X, 0, WIN_W - RIGHT_X, WIN_H };
        fillRect(renderer, rpanel, PANEL_BG);
        SDL_Rect rEdge = { RIGHT_X, 0, 3, WIN_H };
        fillRect(renderer, rEdge, EDGE);
        text.drawCentered("UPGRADES", 4, RIGHT_X + (WIN_W - RIGHT_X) / 2, 42, WHITE);

        for (size_t i = 0; i < upgrades.size(); i++) {
            const Upgrade& u = upgrades[i];
            bool maxed = u.level >= u.maxLevel;
            int x = u.card.x + 10;
            int y = u.card.y;

            SDL_Rect divider = { u.card.x, y, u.card.w, 1 };
            fillRect(renderer, divider, BTN);

            text.draw(u.name, 3, x, y + 12, WHITE);
            text.draw(compactNumber(u.perLevel) + "X PER LEVEL", 2, x, y + 38, HINT);
            text.draw("LEVEL " + to_string(u.level) + "/" + to_string(u.maxLevel), 2, x, y + 62, WHITE);
            text.draw("NOW " + twoDecimals(upgradeMult(u)) + "X", 2, x, y + 84, GOLD);

            if (maxed) text.draw("MAX LEVEL", 3, x, y + 108, Color{ 120, 230, 120 });
            else       text.draw("COST $" + formatMoney(upgradeCost(u)), 3, x, y + 108, GOLD);

            bool canBuy = !locked && !maxed && money >= upgradeCost(u) + CHIPS[0];
            bool buyHot = canBuy && inRect(u.buy, mx, my);
            fillRect(renderer, u.buy, !canBuy ? BTN_OFF : (buyHot ? BUY_HOT : BUY));
            borderRect(renderer, u.buy, 1, canBuy ? BUY_EDGE : EDGE);
            text.drawCentered(maxed ? "MAX" : "BUY", 3, u.buy.x + u.buy.w / 2, u.buy.y + u.buy.h / 2, WHITE);
        }

		// Text text text text
        SDL_Rect statDivider = { RIGHT_X + 10, 500, 280, 1 };
        fillRect(renderer, statDivider, BTN);
        text.draw("THIS RUN", 3, RIGHT_X + 20, 512, WHITE);
        text.draw("SPINS " + to_string(spins), 2, RIGHT_X + 20, 548, HINT);
        text.draw("BIGGEST WIN $" + formatMoney(biggestWin), 2, RIGHT_X + 20, 572, HINT);
        text.draw("PEAK $" + formatMoney(peak), 2, RIGHT_X + 20, 596, HINT);
        text.draw("RUNS LOST " + to_string(runsPlayed), 2, RIGHT_X + 20, 620, HINT);

		// more text text
        text.draw("RUN " + to_string(runNumber), 3, 316, 14, WHITE);
        text.draw("BEST $" + formatMoney(max(bestPeak, peak)), 2, 316, 44, HINT);

        // Money at the top (again the same quote)
        text.drawCentered("$" + formatMoney(money), 5, (int)RING_CX, 42, GOLD);

        // Roll button
        int bet = totalBet();
        bool canRoll = !locked && bet > 0 && bet <= money;
        bool hover = inRect(BUTTON, mx, my);
        fillRect(renderer, BUTTON, !canRoll ? BTN_OFF : (hover ? BTN_HOT : BTN));
        text.drawCentered("ROLL", 5, BUTTON.x + BUTTON.w / 2, BUTTON.y + BUTTON.h / 2, WHITE);

		// END RUN button workabbility
        {
            bool armed = endConfirmTimer > 0.0f;
            bool usable = canEndRun();
            bool hov = usable && inRect(END_BTN, mx, my);
            Color fill, txt;
            if (!usable) {
                fill = { 70, 60, 75 };  txt = { 140, 130, 150 };
            }
            else if (armed) {
                bool flash = (SDL_GetTicks() / 200) % 2 == 0;     // blinking so you notice it
                fill = flash ? Color{ 255, 50, 50 } : Color{ 190, 20, 20 };
                txt = WHITE;
            }
            else {
                fill = hov ? Color{ 190, 40, 40 } : Color{ 140, 25, 30 };
                txt = WHITE;
            }
            fillRect(renderer, END_BTN, fill);
            borderRect(renderer, END_BTN, 1, BUY_EDGE);
            text.drawCentered(armed ? "CONFIRM?" : "END RUN", 3, END_BTN.x + END_BTN.w / 2,
                END_BTN.y + END_BTN.h / 2, txt);
        }

        // GAME OVER overlay
        if (gameOver) {
            SDL_Rect all = { 0, 0, WIN_W, WIN_H };
            dimRect(renderer, all, 200);

            SDL_Rect box = { 350, 130, 540, 520 };
            fillRect(renderer, box, Color{ 40, 14, 56 });
            for (int k = 0; k < 4; ++k) {
                SDL_Rect fr = { box.x - k, box.y - k, box.w + 2 * k, box.h + 2 * k };
                borderRect(renderer, fr, 1, BUY_EDGE);
            }

            text.drawCentered("GAME OVER", 9, (int)RING_CX, 170, Color{ 230, 40, 40 });
            text.drawCentered("YOU LOST YOUR RUN", 3, (int)RING_CX, 262, WHITE);

            struct Row { string label; string value; };
            Row rows[] = {
                { "SPINS",        to_string(spins) },
                { "BIGGEST WIN",  "$" + formatMoney(biggestWin) },
                { "PEAK BALANCE", "$" + formatMoney(peak) },
                { "BEST PEAK",    "$" + formatMoney(bestPeak) },
            };
            int y = 330;
            for (size_t i = 0; i < 4; i++) {
                text.draw(rows[i].label, 3, box.x + 40, y, HINT);
                text.draw(rows[i].value, 3, box.x + box.w - 40 - text.width(rows[i].value, 3), y, GOLD);
                y += 42;
            }
            if (newRecord) text.drawCentered("NEW RECORD!", 3, (int)RING_CX, 510, GOLD);

            bool hot = inRect(NEW_RUN, mx, my);
            fillRect(renderer, NEW_RUN, hot ? Color{ 255, 60, 60 } : Color{ 220, 30, 30 });
            borderRect(renderer, NEW_RUN, 1, BUY_EDGE);
            text.drawCentered("NEW RUN", 4, NEW_RUN.x + NEW_RUN.w / 2, NEW_RUN.y + NEW_RUN.h / 2, WHITE);
        }

        SDL_RenderPresent(renderer);
    }

    text.clear();
    for (size_t i = 0; i < labels.size(); i++)
        if (labels[i].tex) SDL_DestroyTexture(labels[i].tex);
    for (size_t i = 0; i < ballTex.size(); i++)
        if (ballTex[i]) SDL_DestroyTexture(ballTex[i]);
    if (ring) SDL_DestroyTexture(ring);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
// So close so far (almost almost)