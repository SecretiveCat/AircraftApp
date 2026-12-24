#include "framework.h"
#include "AircraftApp.h"
#include "AircraftLogic.h"
#include <commdlg.h>
#include <cstdio>

#define MAX_LOADSTRING 100

enum ControlId {
    ID_EDIT_MODEL = 1001,
    ID_COMBO_TYPE = 1002,
    ID_EDIT_WINGSPAN = 1003,
    ID_EDIT_LENGTH = 1004,
    ID_EDIT_MASS = 1005,
    ID_EDIT_SPEED = 1006,
    ID_EDIT_CONSTRUCTION = 1007,
    ID_BTN_VISUALIZE = 1008,
    ID_BTN_SAVE = 1009,
    ID_BTN_LOAD = 1010,
    ID_BTN_CLEAR = 1011
};

HINSTANCE hInst;
WCHAR szTitle[MAX_LOADSTRING];
WCHAR szWindowClass[MAX_LOADSTRING];

HWND g_hEditModel = nullptr;
HWND g_hComboType = nullptr;
HWND g_hEditWingspan = nullptr;
HWND g_hEditLength = nullptr;
HWND g_hEditMass = nullptr;
HWND g_hEditSpeed = nullptr;
HWND g_hEditConstruction = nullptr;

AircraftData g_currentAircraft = {
    L"Ан-2",
    0,
    18.18,
    12.74,
    5500.0,
    258.0,
    L"Біплан, одномоторний, металева та полотняна обшивка"
};
bool g_hasVisualized = true;
std::wstring g_statusText = L"Готово до роботи. Заповніть дані або завантажте файл.";

ATOM MyRegisterClass(HINSTANCE hInstance);
BOOL InitInstance(HINSTANCE, int);
LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK About(HWND, UINT, WPARAM, LPARAM);

static void CreateUiControls(HWND hWnd, HINSTANCE hInstance) {
    HFONT hFont = (HFONT)GetStockObject(DEFAULT_GUI_FONT);

    struct LabelSpec {
        const wchar_t* text;
        int y;
    };

    LabelSpec labels[] = {
        { L"Модель / назва ЛА:", 20 },
        { L"Тип ЛА:", 56 },
        { L"Розмах / діаметр (м):", 92 },
        { L"Довжина фюзеляжу (м):", 128 },
        { L"Злітна маса (кг):", 164 },
        { L"Макс. швидкість (км/год):", 200 },
        { L"Конструкція:", 236 }
    };

    for (const auto& lbl : labels) {
        HWND hLbl = CreateWindowW(
            L"STATIC", lbl.text,
            WS_CHILD | WS_VISIBLE,
            20, lbl.y + 3, 175, 22,
            hWnd, nullptr, hInstance, nullptr
        );
        SendMessageW(hLbl, WM_SETFONT, (WPARAM)hFont, TRUE);
    }

    g_hEditModel = CreateWindowW(
        L"EDIT", L"Ан-2",
        WS_CHILD | WS_VISIBLE | WS_BORDER | ES_AUTOHSCROLL,
        200, 20, 210, 24,
        hWnd, (HMENU)ID_EDIT_MODEL, hInstance, nullptr
    );
    SendMessageW(g_hEditModel, WM_SETFONT, (WPARAM)hFont, TRUE);

    g_hComboType = CreateWindowW(
        L"COMBOBOX", nullptr,
        WS_CHILD | WS_VISIBLE | CBS_DROPDOWNLIST | CBS_HASSTRINGS | WS_VSCROLL,
        200, 56, 210, 120,
        hWnd, (HMENU)ID_COMBO_TYPE, hInstance, nullptr
    );
    SendMessageW(g_hComboType, WM_SETFONT, (WPARAM)hFont, TRUE);
    SendMessageW(g_hComboType, CB_ADDSTRING, 0, (LPARAM)L"Літак");
    SendMessageW(g_hComboType, CB_ADDSTRING, 0, (LPARAM)L"БПЛА");
    SendMessageW(g_hComboType, CB_ADDSTRING, 0, (LPARAM)L"Вертоліт");
    SendMessageW(g_hComboType, CB_SETCURSEL, 0, 0);

    g_hEditWingspan = CreateWindowW(
        L"EDIT", L"18.18",
        WS_CHILD | WS_VISIBLE | WS_BORDER | ES_AUTOHSCROLL,
        200, 92, 210, 24,
        hWnd, (HMENU)ID_EDIT_WINGSPAN, hInstance, nullptr
    );
    SendMessageW(g_hEditWingspan, WM_SETFONT, (WPARAM)hFont, TRUE);

    g_hEditLength = CreateWindowW(
        L"EDIT", L"12.74",
        WS_CHILD | WS_VISIBLE | WS_BORDER | ES_AUTOHSCROLL,
        200, 128, 210, 24,
        hWnd, (HMENU)ID_EDIT_LENGTH, hInstance, nullptr
    );
    SendMessageW(g_hEditLength, WM_SETFONT, (WPARAM)hFont, TRUE);

    g_hEditMass = CreateWindowW(
        L"EDIT", L"5500",
        WS_CHILD | WS_VISIBLE | WS_BORDER | ES_AUTOHSCROLL,
        200, 164, 210, 24,
        hWnd, (HMENU)ID_EDIT_MASS, hInstance, nullptr
    );
    SendMessageW(g_hEditMass, WM_SETFONT, (WPARAM)hFont, TRUE);

    g_hEditSpeed = CreateWindowW(
        L"EDIT", L"258",
        WS_CHILD | WS_VISIBLE | WS_BORDER | ES_AUTOHSCROLL,
        200, 200, 210, 24,
        hWnd, (HMENU)ID_EDIT_SPEED, hInstance, nullptr
    );
    SendMessageW(g_hEditSpeed, WM_SETFONT, (WPARAM)hFont, TRUE);

    g_hEditConstruction = CreateWindowW(
        L"EDIT", L"Біплан, одномоторний, металева та полотняна обшивка",
        WS_CHILD | WS_VISIBLE | WS_BORDER | ES_MULTILINE | ES_AUTOVSCROLL,
        200, 236, 210, 56,
        hWnd, (HMENU)ID_EDIT_CONSTRUCTION, hInstance, nullptr
    );
    SendMessageW(g_hEditConstruction, WM_SETFONT, (WPARAM)hFont, TRUE);

    HWND hBtnVis = CreateWindowW(
        L"BUTTON", L"Візуалізувати",
        WS_CHILD | WS_VISIBLE | BS_DEFPUSHBUTTON,
        20, 310, 185, 34,
        hWnd, (HMENU)ID_BTN_VISUALIZE, hInstance, nullptr
    );
    SendMessageW(hBtnVis, WM_SETFONT, (WPARAM)hFont, TRUE);

    HWND hBtnClear = CreateWindowW(
        L"BUTTON", L"Очистити поля",
        WS_CHILD | WS_VISIBLE,
        225, 310, 185, 34,
        hWnd, (HMENU)ID_BTN_CLEAR, hInstance, nullptr
    );
    SendMessageW(hBtnClear, WM_SETFONT, (WPARAM)hFont, TRUE);

    HWND hBtnSave = CreateWindowW(
        L"BUTTON", L"Зберегти у файл",
        WS_CHILD | WS_VISIBLE,
        20, 354, 185, 34,
        hWnd, (HMENU)ID_BTN_SAVE, hInstance, nullptr
    );
    SendMessageW(hBtnSave, WM_SETFONT, (WPARAM)hFont, TRUE);

    HWND hBtnLoad = CreateWindowW(
        L"BUTTON", L"Зчитати з файлу",
        WS_CHILD | WS_VISIBLE,
        225, 354, 185, 34,
        hWnd, (HMENU)ID_BTN_LOAD, hInstance, nullptr
    );
    SendMessageW(hBtnLoad, WM_SETFONT, (WPARAM)hFont, TRUE);
}
static std::wstring GetWindowTextAsWstring(HWND hControl) {
    int len = GetWindowTextLengthW(hControl);
    if (len <= 0) return L"";
    std::wstring buf(len + 1, L'\0');
    GetWindowTextW(hControl, &buf[0], len + 1);
    buf.resize(len);
    return buf;
}

static void SetControlsFromAircraft(const AircraftData& data) {
    SetWindowTextW(g_hEditModel, data.modelName.c_str());
    SendMessageW(g_hComboType, CB_SETCURSEL, (WPARAM)data.aircraftType, 0);

    wchar_t numBuf[64];
    swprintf_s(numBuf, L"%.2f", data.wingspan);
    SetWindowTextW(g_hEditWingspan, numBuf);

    swprintf_s(numBuf, L"%.2f", data.length);
    SetWindowTextW(g_hEditLength, numBuf);

    swprintf_s(numBuf, L"%.2f", data.mass);
    SetWindowTextW(g_hEditMass, numBuf);

    swprintf_s(numBuf, L"%.2f", data.maxSpeed);
    SetWindowTextW(g_hEditSpeed, numBuf);

    SetWindowTextW(g_hEditConstruction, data.construction.c_str());
}

static void ClearFormControls() {
    SetWindowTextW(g_hEditModel, L"");
    SendMessageW(g_hComboType, CB_SETCURSEL, 0, 0);
    SetWindowTextW(g_hEditWingspan, L"");
    SetWindowTextW(g_hEditLength, L"");
    SetWindowTextW(g_hEditMass, L"");
    SetWindowTextW(g_hEditSpeed, L"");
    SetWindowTextW(g_hEditConstruction, L"");
}

static bool ReadAndValidateForm(HWND hWnd, AircraftData& outData) {
    std::wstring model = GetWindowTextAsWstring(g_hEditModel);
    int typeIdx = (int)SendMessageW(g_hComboType, CB_GETCURSEL, 0, 0);
    std::wstring wingspan = GetWindowTextAsWstring(g_hEditWingspan);
    std::wstring length = GetWindowTextAsWstring(g_hEditLength);
    std::wstring mass = GetWindowTextAsWstring(g_hEditMass);
    std::wstring speed = GetWindowTextAsWstring(g_hEditSpeed);
    std::wstring construction = GetWindowTextAsWstring(g_hEditConstruction);

    std::wstring errorMsg;
    if (!ValidateAircraftInput(
        model, typeIdx, wingspan, length, mass, speed, construction, outData, errorMsg))
    {
        MessageBoxW(hWnd, errorMsg.c_str(), L"Помилка введення даних", MB_OK | MB_ICONWARNING);
        return false;
    }
    return true;
}

static bool PromptFilePath(HWND hWnd, bool isSave, std::wstring& outPath) {
    wchar_t fileName[MAX_PATH] = L"aircraft_info.txt";

    OPENFILENAMEW ofn = {};
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = hWnd;
    ofn.lpstrFilter = L"Текстові файли (*.txt)\0*.txt\0Усі файли (*.*)\0*.*\0";
    ofn.lpstrFile = fileName;
    ofn.nMaxFile = MAX_PATH;
    ofn.lpstrDefExt = L"txt";
    ofn.Flags = isSave
        ? (OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST)
        : (OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST);

    BOOL ok = isSave ? GetSaveFileNameW(&ofn) : GetOpenFileNameW(&ofn);
    if (!ok) return false;

    outPath = fileName;
    return true;
}

static void DrawAircraftVisualization(HDC hdc, const AircraftData& data) {
    RECT panel = { 435, 20, 960, 390 };
    HBRUSH hPanelBrush = CreateSolidBrush(RGB(248, 250, 253));
    HPEN hBorderPen = CreatePen(PS_SOLID, 1, RGB(180, 190, 205));

    HGDIOBJ oldBrush = SelectObject(hdc, hPanelBrush);
    HGDIOBJ oldPen = SelectObject(hdc, hBorderPen);
    Rectangle(hdc, panel.left, panel.top, panel.right, panel.bottom);

    HPEN hDrawPen = CreatePen(PS_SOLID, 2, RGB(25, 75, 145));
    HBRUSH hFillBrush = CreateSolidBrush(RGB(190, 215, 245));
    SelectObject(hdc, hDrawPen);
    SelectObject(hdc, hFillBrush);

    int cx = 595;
    int cy = 195;

    double ratio = data.wingspan / (data.length > 0.1 ? data.length : 1.0);
    if (ratio < 0.5) ratio = 0.5;
    if (ratio > 2.2) ratio = 2.2;

    int halfSpanPx = (int)(55.0 * ratio);
    if (halfSpanPx < 35) halfSpanPx = 35;
    if (halfSpanPx > 125) halfSpanPx = 125;

    int noseY = cy - 85;
    int tailY = cy + 85;

    if (data.aircraftType == 2) {
        Ellipse(hdc, cx - 12, noseY, cx + 12, tailY - 10);
        MoveToEx(hdc, cx, tailY - 10, nullptr);
        LineTo(hdc, cx, tailY + 22);
        MoveToEx(hdc, cx - 18, tailY + 22, nullptr);
        LineTo(hdc, cx + 18, tailY + 22);

        HPEN hRotorPen = CreatePen(PS_DASH, 1, RGB(50, 110, 180));
        SelectObject(hdc, hRotorPen);
        Ellipse(hdc, cx - halfSpanPx, cy - 25 - halfSpanPx / 2, cx + halfSpanPx, cy - 25 + halfSpanPx / 2);
        SelectObject(hdc, hDrawPen);
        DeleteObject(hRotorPen);
    }
    else {
        POINT fuselage[6] = {
            { cx, noseY },
            { cx + 12, noseY + 25 },
            { cx + 12, tailY - 15 },
            { cx, tailY + 12 },
            { cx - 12, tailY - 15 },
            { cx - 12, noseY + 25 }
        };
        Polygon(hdc, fuselage, 6);

        int wingY = cy - 15;
        int wingChord = (data.aircraftType == 1) ? 18 : 26;
        POINT wingFull[6] = {
            { cx - halfSpanPx, wingY + 8 },
            { cx - halfSpanPx, wingY + 8 + wingChord },
            { cx - 12, wingY + wingChord },
            { cx + 12, wingY + wingChord },
            { cx + halfSpanPx, wingY + 8 + wingChord },
            { cx + halfSpanPx, wingY + 8 }
        };
        Polygon(hdc, wingFull, 6);

        int stabY = tailY - 8;
        int stabSpan = halfSpanPx / 2;
        if (stabSpan < 22) stabSpan = 22;
        POINT stab[4] = {
            { cx - stabSpan, stabY },
            { cx + stabSpan, stabY },
            { cx + stabSpan, stabY + 14 },
            { cx - stabSpan, stabY + 14 }
        };
        Polygon(hdc, stab, 4);
    }

    SetBkMode(hdc, TRANSPARENT);
    HFONT hFont = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
    HGDIOBJ oldFont = SelectObject(hdc, hFont);
    SetTextColor(hdc, RGB(20, 30, 45));

    const wchar_t* typeNames[] = { L"Літак", L"БПЛА", L"Вертоліт" };
    const wchar_t* typeName = (data.aircraftType >= 0 && data.aircraftType <= 2)
        ? typeNames[data.aircraftType]
        : L"Невідомо";

    double wingLoad = CalculateWingLoading(data);

    int infoX = 735;
    int infoY = 38;
    wchar_t lineBuf[256];

    swprintf_s(lineBuf, L"Модель: %ls", data.modelName.c_str());
    TextOutW(hdc, infoX, infoY, lineBuf, lstrlenW(lineBuf));

    swprintf_s(lineBuf, L"Тип: %ls", typeName);
    TextOutW(hdc, infoX, infoY + 24, lineBuf, lstrlenW(lineBuf));

    swprintf_s(lineBuf, L"Розмах / діаметр: %.2f м", data.wingspan);
    TextOutW(hdc, infoX, infoY + 48, lineBuf, lstrlenW(lineBuf));

    swprintf_s(lineBuf, L"Довжина: %.2f м", data.length);
    TextOutW(hdc, infoX, infoY + 72, lineBuf, lstrlenW(lineBuf));

    swprintf_s(lineBuf, L"Злітна маса: %.2f кг", data.mass);
    TextOutW(hdc, infoX, infoY + 96, lineBuf, lstrlenW(lineBuf));

    swprintf_s(lineBuf, L"Макс. швидкість: %.2f км/год", data.maxSpeed);
    TextOutW(hdc, infoX, infoY + 120, lineBuf, lstrlenW(lineBuf));

    swprintf_s(lineBuf, L"Питоме навантаження: %.2f кг/м", wingLoad);
    TextOutW(hdc, infoX, infoY + 144, lineBuf, lstrlenW(lineBuf));

    TextOutW(hdc, infoX, infoY + 174, L"Конструкція:", 12);
    RECT constrRect = { infoX, infoY + 196, 945, 365 };
    DrawTextW(hdc, data.construction.c_str(), -1, &constrRect, DT_LEFT | DT_WORDBREAK);

    SelectObject(hdc, oldFont);
    SelectObject(hdc, oldBrush);
    SelectObject(hdc, oldPen);

    DeleteObject(hDrawPen);
    DeleteObject(hFillBrush);
    DeleteObject(hBorderPen);
    DeleteObject(hPanelBrush);
}
LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
    case WM_CREATE:
        CreateUiControls(hWnd, hInst);
        break;

    case WM_COMMAND: {
        int wmId = LOWORD(wParam);
        if (wmId == ID_BTN_VISUALIZE) {
            AircraftData parsed;
            if (ReadAndValidateForm(hWnd, parsed)) {
                g_currentAircraft = parsed;
                g_hasVisualized = true;
                g_statusText = L"Візуалізацію оновлено.";
                InvalidateRect(hWnd, nullptr, TRUE);
            }
        }
        else if (wmId == ID_BTN_CLEAR) {
            ClearFormControls();
            g_hasVisualized = false;
            g_statusText = L"Поля очищено. Введіть нові дані.";
            InvalidateRect(hWnd, nullptr, TRUE);
        }
        else if (wmId == ID_BTN_SAVE) {
            AircraftData parsed;
            if (ReadAndValidateForm(hWnd, parsed)) {
                std::wstring path;
                if (PromptFilePath(hWnd, true, path)) {
                    std::wstring err;
                    if (SaveAircraftToFile(path, parsed, err)) {
                        g_currentAircraft = parsed;
                        g_hasVisualized = true;
                        g_statusText = L"Дані успішно збережено у файл.";
                        InvalidateRect(hWnd, nullptr, TRUE);
                        MessageBoxW(hWnd, L"Дані успішно збережено у файл.", L"Збереження", MB_OK | MB_ICONINFORMATION);
                    }
                    else {
                        MessageBoxW(hWnd, err.c_str(), L"Помилка збереження", MB_OK | MB_ICONERROR);
                    }
                }
            }
        }
        else if (wmId == ID_BTN_LOAD) {
            std::wstring path;
            if (PromptFilePath(hWnd, false, path)) {
                AircraftData loaded;
                std::wstring err;
                if (LoadAircraftFromFile(path, loaded, err)) {
                    g_currentAircraft = loaded;
                    g_hasVisualized = true;
                    SetControlsFromAircraft(loaded);
                    g_statusText = L"Дані успішно зчитано з файлу.";
                    InvalidateRect(hWnd, nullptr, TRUE);
                }
                else {
                    MessageBoxW(hWnd, err.c_str(), L"Помилка читання", MB_OK | MB_ICONERROR);
                }
            }
        }
        else if (wmId == IDM_ABOUT) {
            DialogBox(hInst, MAKEINTRESOURCE(IDD_ABOUTBOX), hWnd, About);
        }
        else if (wmId == IDM_EXIT) {
            DestroyWindow(hWnd);
        }
        else {
            return DefWindowProc(hWnd, message, wParam, lParam);
        }
        break;
    }

    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hWnd, &ps);
        if (g_hasVisualized) {
            DrawAircraftVisualization(hdc, g_currentAircraft);
        }
        HFONT hFont = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
        HGDIOBJ oldFont = SelectObject(hdc, hFont);
        SetBkMode(hdc, TRANSPARENT);
        SetTextColor(hdc, RGB(60, 70, 85));
        TextOutW(hdc, 20, 400, g_statusText.c_str(), lstrlenW(g_statusText.c_str()));
        SelectObject(hdc, oldFont);
        EndPaint(hWnd, &ps);
        break;
    }

    case WM_DESTROY:
        PostQuitMessage(0);
        break;

    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}
int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
    _In_opt_ HINSTANCE hPrevInstance,
    _In_ LPWSTR    lpCmdLine,
    _In_ int       nCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    LoadStringW(hInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING);
    LoadStringW(hInstance, IDC_AIRCRAFTAPP, szWindowClass, MAX_LOADSTRING);
    MyRegisterClass(hInstance);

    if (!InitInstance(hInstance, nCmdShow))
    {
        return FALSE;
    }

    HACCEL hAccelTable = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_AIRCRAFTAPP));

    MSG msg;
    while (GetMessage(&msg, nullptr, 0, 0))
    {
        if (!TranslateAccelerator(msg.hwnd, hAccelTable, &msg))
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }

    return (int)msg.wParam;
}

ATOM MyRegisterClass(HINSTANCE hInstance)
{
    WNDCLASSEXW wcex;

    wcex.cbSize = sizeof(WNDCLASSEX);

    wcex.style = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc = WndProc;
    wcex.cbClsExtra = 0;
    wcex.cbWndExtra = 0;
    wcex.hInstance = hInstance;
    wcex.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_AIRCRAFTAPP));
    wcex.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wcex.lpszMenuName = MAKEINTRESOURCEW(IDC_AIRCRAFTAPP);
    wcex.lpszClassName = szWindowClass;
    wcex.hIconSm = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

    return RegisterClassExW(&wcex);
}

BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
    hInst = hInstance;

    HWND hWnd = CreateWindowW(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, 0, 1000, 470, nullptr, nullptr, hInstance, nullptr);

    if (!hWnd)
    {
        return FALSE;
    }

    ShowWindow(hWnd, nCmdShow);
    UpdateWindow(hWnd);

    return TRUE;
}

INT_PTR CALLBACK About(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    UNREFERENCED_PARAMETER(lParam);
    switch (message)
    {
    case WM_INITDIALOG:
        return (INT_PTR)TRUE;

    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL)
        {
            EndDialog(hDlg, LOWORD(wParam));
            return (INT_PTR)TRUE;
        }
        break;
    }
    return (INT_PTR)FALSE;
}

