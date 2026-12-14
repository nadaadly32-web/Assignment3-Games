#define NOMINMAX
#include <windows.h>
#include <array>
#include <cctype>
#include <fstream>
#include <memory>
#include <string>
#include <vector>

#include "Obstacle_XO.h"
#include "Ultimate_XO.h"
#include "SUS_game.h"
#include "FourInRow_game.h"
#include "Five_By_Five.h"
#include "Word_Game.h"
#include "Misere.h"
#include "Diamond_Game.h"
#include "Infinity_XO.h"
#include "Pyramid_Game.h"
#include "FourByFour_Game.h"

// ==================== Games and colors ====================
const wchar_t* GAMES[11] = {
    L"🧱 Obstacles XO", L"♾️ Infinity XO", L"🌟 Ultimate XO", L"🔤 SUS",
    L"🔵 Four in a Row", L"❎ Five by Five XO", L"📝 Word XO", L"💀 Misere XO",
    L"💎 Diamond XO", L"🎯 Four by Four XO", L"🔺 Pyramid XO"
};

enum GameId {
    OBSTACLES, INFINITY_XO, ULTIMATE, SUS, FOUR_IN_ROW, FIVE_BY_FIVE,
    WORD_XO, MISERE, DIAMOND, FOUR_BY_FOUR, PYRAMID
};

const COLORREF C_PINK = RGB(190, 24, 93), C_BLUE = RGB(29, 78, 216),
    C_INDIGO = RGB(55, 48, 163), C_MAGENTA = RGB(162, 28, 175),
    C_PURPLE = RGB(126, 34, 206), C_CELL = RGB(76, 60, 140),
    C_DARK = RGB(48, 38, 84), C_NONE = CLR_INVALID;

const COLORREF MENU_COLORS[11] = {
    RGB(236, 72, 153), RGB(219, 39, 119), RGB(192, 38, 211), RGB(168, 85, 247),
    RGB(147, 51, 234), RGB(139, 92, 246), RGB(99, 102, 241), RGB(79, 70, 229),
    RGB(59, 130, 246), RGB(14, 165, 233), RGB(6, 182, 212)
};

const int ID_MENU = 100, ID_BACK = 200, ID_RESTART = 201,
    ID_TYPE = 300, ID_NAME = 400, ID_CELL = 1000;

struct Box {
    int x, y, w, h;
    std::wstring text;
    int id = 0;
    COLORREF color = C_NONE;
    int font = 20;
};

// ==================== Current state ====================
std::unique_ptr<bgf::GameEngine<char>> g_game;
int g_id = 0, g_typing = -1, g_type[2];
std::string g_name[2];
char g_letter = 'A';
bool g_full = false;
int g_selectedRow = -1, g_selectedCol = -1;

// ==================== Helpers ====================
bool IsOver() { return g_game->get_status() != bgf::GameStatus::IN_PROGRESS; }
bool HasSmartAI() { return g_id >= SUS && g_id <= PYRAMID; }
std::wstring W(const std::string& s) { return std::wstring(s.begin(), s.end()); }
void ClearSelection() { g_selectedRow = g_selectedCol = -1; }

char SymbolOf(int p) {
    return g_id == SUS ? "SU"[p] : g_id == WORD_XO ? "12"[p] : "XO"[p];
}

std::shared_ptr<bgf::Board<char>> MakeBoard() {
    switch (g_id) {
    case OBSTACLES:    return std::make_shared<ObstacleBoard>();
    case INFINITY_XO:  return std::make_shared<InfinityBoard>();
    case ULTIMATE:     return std::make_shared<UltimateBoard>();
    case SUS:          return std::make_shared<SUSBoard>();
    case FOUR_IN_ROW:  return std::make_shared<FourInRowBoard>();
    case FIVE_BY_FIVE: return std::make_shared<FiveByFiveBoard>();
    case WORD_XO:      return std::make_shared<WordBoard>();
    case MISERE:       return std::make_shared<MisereBoard>();
    case FOUR_BY_FOUR: return std::make_shared<FourByFourBoard>();
    case PYRAMID:      return std::make_shared<PyramidBoard>();
    default:           return std::make_shared<DiamondBoard>();
    }
}

std::shared_ptr<bgf::Player<char>> MakePlayer(int p) {
    char s = SymbolOf(p);
    std::string name = "Player " + std::string(1, s);
    if (g_type[p] == 1)
        return std::make_shared<bgf::RandomPlayer<char>>("Random " + name, s);
    if (g_type[p] == 2) {
        name = "AI " + name;
        switch (g_id) {
        case SUS:          return std::make_shared<SUSMinimaxPlayer>(name, s);
        case FOUR_IN_ROW:  return std::make_shared<FourInRowMinimaxPlayer>(name, s);
        case FIVE_BY_FIVE: return std::make_shared<FiveByFiveAI>(name, s);
        case WORD_XO:      return std::make_shared<WordMinimaxPlayer>(name, s);
        case MISERE:       return std::make_shared<MisereMinimaxPlayer>(name, s);
        case DIAMOND:      return std::make_shared<DiamondMinimaxPlayer>(name, s);
        case FOUR_BY_FOUR: return std::make_shared<FourByFourAIPlayer>(name, s);
        case PYRAMID:      return std::make_shared<PyramidAIPlayer>(name, s);
        }
    }
    if (!g_name[p].empty()) name = g_name[p];
    return std::make_shared<bgf::Player<char>>(name, s, bgf::PlayerType::HUMAN);
}

void StartGame() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players = { MakePlayer(0), MakePlayer(1) };
    ClearSelection();
    g_game = std::make_unique<bgf::GameEngine<char>>(MakeBoard(), players, nullptr);
}

std::string Score() {
    const auto& b = g_game->get_board();
    if (auto big = dynamic_cast<const UltimateBoard*>(&b)) {
        int x = 0, o = 0;
        for (int i = 0; i < 9; ++i) {
            char st = big->get_small_board_status(i / 3, i % 3);
            x += st == 'X';
            o += st == 'O';
        }
        return "Small boards won    X: " + std::to_string(x) + "    O: " + std::to_string(o);
    }
    if (auto sus = dynamic_cast<const SUSBoard*>(&b))
        return "S: " + std::to_string(sus->get_score('S')) + "    U: " + std::to_string(sus->get_score('U'));
    if (auto five = dynamic_cast<const FiveByFiveBoard*>(&b))
        return "X: " + std::to_string(five->count_sequences('X')) + "    O: " + std::to_string(five->count_sequences('O'));
    return "";
}

// ==================== What is on the screen ====================
std::vector<Box> GetBoxes() {
    std::vector<Box> boxes;
    if (!g_game) {
        boxes.push_back({ 20, 30, 480, 60, L"🎮 BOARD GAMES 🎮", 0, C_NONE, 44 });
        for (int i = 0; i < 11; ++i)
            boxes.push_back({ 30 + (i % 2) * 240, 115 + (i / 2) * 80, 220, 62,
                              GAMES[i], ID_MENU + i, MENU_COLORS[i] });
        return boxes;
    }
    boxes.push_back({ 20, 12, 85, 36, L"Menu", ID_BACK, C_PURPLE });
    boxes.push_back({ 110, 12, 300, 36, GAMES[g_id], 0, C_NONE, 28 });
    boxes.push_back({ 415, 12, 85, 36, L"Restart", ID_RESTART, C_MAGENTA });

    const char* types[3] = { "Human", "Random", "Smart AI" };
    for (int p = 0; p < 2; ++p) {
        boxes.push_back({ 20 + p * 245, 60, 235, 36,
                          W(std::string(1, SymbolOf(p)) + " :  " + types[g_type[p]]),
                          ID_TYPE + p, p == 0 ? C_BLUE : C_PINK });
        if (g_type[p] != 0) continue;
        std::string name = g_typing == p ? g_name[p] + "|"
            : g_name[p].empty() ? "Type your name" : g_name[p];
        boxes.push_back({ 20 + p * 245, 104, 235, 30, W(name), ID_NAME + p, C_DARK, 18 });
    }

    std::string message = IsOver() ? g_game->get_status_message()
                                   : "Turn: " + g_game->get_current_player().get_name();
    boxes.push_back({ 20, 142, 480, 28, W(message), 0, C_NONE, 24 });

    std::string extra = g_id == WORD_XO ? "Press a key, then click.  Letter: " + std::string(1, g_letter)
                                        : Score();
    if (g_id == FOUR_BY_FOUR)
        extra = g_selectedRow == -1 ? "Select your token, then select destination"
                                    : "Now select the destination cell";
    boxes.push_back({ 20, 170, 480, 24, W(extra) });

    // ==================== The board ====================
    const bgf::Board<char>& board = g_game->get_board();
    auto matrix = board.get_display_matrix();
    char me = g_game->get_current_player().get_symbol();
    auto moves = board.get_valid_moves(me);
    auto diamond = dynamic_cast<const DiamondBoard*>(&board);
    int rows = board.get_rows(), cols = board.get_columns();
    int size = cols < 4 ? 120 : 420 / cols;
    int gap = g_id == ULTIMATE ? 8 : 0;
    int left = (520 - cols * size - 2 * gap) / 2;

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            char s = matrix[r][c];
            if (diamond && !diamond->is_valid_cell(r, c)) continue;
            if (g_id == PYRAMID && s == '#') continue;

            char shown = ((g_id == INFINITY_XO || g_id == WORD_XO) && s == '.') ? ' ' : s;

            bool usable = g_id == FOUR_IN_ROW || (g_id == FOUR_BY_FOUR && s == me);
            for (const auto& m : moves) {
                if (m.get_x() != r || m.get_y() != c) continue;
                if (g_id != FOUR_BY_FOUR ||
                    (g_selectedRow != -1 && m.has_origin() &&
                     m.get_from_x().value() == g_selectedRow &&
                     m.get_from_y().value() == g_selectedCol))
                    usable = true;
            }

            COLORREF color = usable && !IsOver() ? C_CELL : C_DARK;
            if (s == 'X' || s == 'S') color = C_BLUE;
            else if (s == 'O' || s == 'U') color = C_PINK;
            else if (s == '#') color = C_INDIGO;
            else if (s != ' ' && s != '.') color = C_PURPLE;
            if (g_id == FOUR_BY_FOUR && r == g_selectedRow && c == g_selectedCol)
                color = C_MAGENTA;

            boxes.push_back({ left + c * size + (c / 3) * gap, 200 + r * size + (r / 3) * gap,
                              size - 6, size - 6, std::wstring(1, (wchar_t)shown),
                              ID_CELL + r * cols + c, color, size * 3 / 5 });
        }
    }
    return boxes;
}

// ==================== Drawing ====================
void SetZoom(HDC dc, HWND hwnd) {
    RECT win;
    GetClientRect(hwnd, &win);
    SetMapMode(dc, MM_ISOTROPIC);
    SetWindowExtEx(dc, 520, 640, nullptr);
    SetViewportExtEx(dc, win.right, win.bottom, nullptr);
    SetWindowOrgEx(dc, 260, 320, nullptr);
    SetViewportOrgEx(dc, win.right / 2, win.bottom / 2, nullptr);
}

void Rounded(HDC dc, const Box& b, int down, COLORREF color) {
    SetDCBrushColor(dc, color);
    RoundRect(dc, b.x, b.y + down, b.x + b.w, b.y + b.h + down, 22, 22);
}

void Paint(HWND hwnd) {
    PAINTSTRUCT ps;
    HDC screen = BeginPaint(hwnd, &ps);
    RECT win;
    GetClientRect(hwnd, &win);
    HDC dc = CreateCompatibleDC(screen);
    HBITMAP picture = CreateCompatibleBitmap(screen, win.right, win.bottom);

    SelectObject(dc, picture);
    SelectObject(dc, GetStockObject(DC_BRUSH));
    SelectObject(dc, GetStockObject(NULL_PEN));
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, RGB(255, 255, 255));

    for (int y = 0; y < win.bottom; y += 4) {
        int t = y * 100 / win.bottom;
        SetDCBrushColor(dc, RGB(72 - t / 2, 24, 112 - t / 2));
        RECT line = { 0, y, win.right, y + 4 };
        FillRect(dc, &line, (HBRUSH)GetStockObject(DC_BRUSH));
    }

    SetZoom(dc, hwnd);
    for (const Box& b : GetBoxes()) {
        if (b.color != C_NONE) {
            Rounded(dc, b, 5, RGB(20, 10, 45));
            Rounded(dc, b, 0, b.color);
        }
        HFONT font = CreateFontA(b.font, 0, 0, 0, FW_BOLD, 0, 0, 0, DEFAULT_CHARSET,
                                 0, 0, CLEARTYPE_QUALITY, 0, "Segoe UI");
        HGDIOBJ old = SelectObject(dc, font);
        RECT area = { b.x, b.y, b.x + b.w, b.y + b.h };
        DrawTextW(dc, b.text.c_str(), -1, &area,
                  DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
        SelectObject(dc, old);
        DeleteObject(font);
    }

    SetMapMode(dc, MM_TEXT);
    SetWindowOrgEx(dc, 0, 0, nullptr);
    SetViewportOrgEx(dc, 0, 0, nullptr);
    BitBlt(screen, 0, 0, win.right, win.bottom, dc, 0, 0, SRCCOPY);
    DeleteDC(dc);
    DeleteObject(picture);
    EndPaint(hwnd, &ps);
}

// ==================== Actions ====================
void AfterMove(HWND hwnd) {
    InvalidateRect(hwnd, nullptr, FALSE);
    UpdateWindow(hwnd);
    if (IsOver())
        MessageBoxA(hwnd, g_game->get_status_message().c_str(), "Game Over", MB_OK);
}

// Four by Four: click a token, then click its destination.
void FourByFourClick(HWND hwnd, int row, int col, char s) {
    auto matrix = g_game->get_board().get_display_matrix();
    bool own = matrix[row][col] == s;
    auto select = [&] { g_selectedRow = row; g_selectedCol = col; };

    if (g_selectedRow == -1) {
        if (own) select();
    }
    else if (row == g_selectedRow && col == g_selectedCol) {
        ClearSelection();
    }
    else if (g_game->submit_move(bgf::Move<char>(row, col, s, g_selectedRow, g_selectedCol))) {
        ClearSelection();
        AfterMove(hwnd);
    }
    else if (own) {
        select();
    }
    InvalidateRect(hwnd, nullptr, FALSE);
}

void Click(HWND hwnd, LPARAM mouse) {
    POINT p = { (short)LOWORD(mouse), (short)HIWORD(mouse) };
    HDC dc = GetDC(hwnd);
    SetZoom(dc, hwnd);
    DPtoLP(dc, &p, 1);
    ReleaseDC(hwnd, dc);

    int id = 0;
    for (const Box& b : GetBoxes())
        if (p.x >= b.x && p.x < b.x + b.w && p.y >= b.y && p.y < b.y + b.h && b.id != 0)
            id = b.id;

    g_typing = -1;
    if (id >= ID_CELL) {
        if (IsOver() || g_game->get_current_player().get_type() != bgf::PlayerType::HUMAN)
            return;
        int cols = g_game->get_board().get_columns();
        int row = (id - ID_CELL) / cols, col = (id - ID_CELL) % cols;
        char s = g_id == WORD_XO ? g_letter : g_game->get_current_player().get_symbol();

        if (g_id == FOUR_BY_FOUR) FourByFourClick(hwnd, row, col, s);
        else if (g_game->submit_move(bgf::Move<char>(row, col, s))) AfterMove(hwnd);
    }
    else if (id >= ID_NAME) {
        g_typing = id - ID_NAME;
    }
    else if (id >= ID_TYPE) {
        int i = id - ID_TYPE;
        g_type[i] = (g_type[i] + 1) % (HasSmartAI() ? 3 : 2);
        StartGame();
    }
    else if (id == ID_RESTART) {
        StartGame();
    }
    else if (id == ID_BACK) {
        g_game.reset();
        ClearSelection();
    }
    else if (id >= ID_MENU) {
        g_id = id - ID_MENU;
        g_type[0] = g_type[1] = 0;
        StartGame();
        if (g_id == WORD_XO && !std::ifstream("dic.txt"))
            MessageBoxA(hwnd, "dic.txt was not found, so no word can win.", "Warning", MB_OK);
    }
}

void KeyTyped(char key) {
    if (!g_game) return;
    if (g_typing >= 0) {
        std::string& name = g_name[g_typing];
        if (key == '\r') g_typing = -1;
        else if (key == '\b') { if (!name.empty()) name.pop_back(); }
        else if (key >= ' ' && key <= '~' && name.size() < 15) name += key;
        if (g_game->get_board().get_n_moves() == 0) StartGame();
    }
    else if (std::isalpha((unsigned char)key)) {
        g_letter = (char)std::toupper((unsigned char)key);
    }
}

void ToggleFullScreen(HWND hwnd) {
    static RECT old;
    g_full = !g_full;
    if (g_full) GetWindowRect(hwnd, &old);
    RECT r = g_full ? RECT{ 0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN) } : old;
    SetWindowLongA(hwnd, GWL_STYLE, (g_full ? WS_POPUP : WS_OVERLAPPEDWINDOW) | WS_VISIBLE);
    SetWindowPos(hwnd, g_full ? HWND_TOPMOST : HWND_NOTOPMOST, r.left, r.top,
                 r.right - r.left, r.bottom - r.top, SWP_FRAMECHANGED | SWP_SHOWWINDOW);
    InvalidateRect(hwnd, nullptr, FALSE);
}

// ==================== Window ====================
LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_PAINT:      Paint(hwnd); return 0;
    case WM_ERASEBKGND: return 1;
    case WM_LBUTTONDOWN: Click(hwnd, lParam); break;
    case WM_CHAR:       KeyTyped((char)wParam); break;
    case WM_KEYDOWN:
        if (wParam == VK_F11 || (wParam == VK_ESCAPE && g_full)) ToggleFullScreen(hwnd);
        break;
    case WM_SIZE:       InvalidateRect(hwnd, nullptr, FALSE); break;
    case WM_TIMER:
        if (g_game && g_game->step_ai()) AfterMove(hwnd);
        return 0;
    case WM_DESTROY:    PostQuitMessage(0); return 0;
    default:            return DefWindowProcA(hwnd, msg, wParam, lParam);
    }
    InvalidateRect(hwnd, nullptr, FALSE);
    return 0;
}

// ==================== Main ====================
int WINAPI WinMain(HINSTANCE app, HINSTANCE, LPSTR, int show) {
    SetProcessDPIAware();
    WNDCLASSA wc = {};
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = app;
    wc.lpszClassName = "Games";
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    RegisterClassA(&wc);
    HWND hwnd = CreateWindowA("Games", "Board Games", WS_OVERLAPPEDWINDOW,
                              CW_USEDEFAULT, CW_USEDEFAULT, 700, 900,
                              nullptr, nullptr, app, nullptr);
    ShowWindow(hwnd, show);
    SetTimer(hwnd, 1, 600, nullptr);
    MSG msg;
    while (GetMessageA(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
    return 0;
}