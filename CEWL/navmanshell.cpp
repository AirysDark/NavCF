#include <windows.h>
#include <commctrl.h>
#include <tchar.h>

#pragma comment(lib, "commctrl.lib")

#define ID_BTN_GPS       1001
#define ID_BTN_CAMERA    1002
#define ID_BTN_BLUETOOTH 1003
#define ID_BTN_FILES     1004
#define ID_BTN_SETTINGS  1005
#define ID_BTN_EXIT      1006

static HWND g_buttons[6] = { NULL, NULL, NULL, NULL, NULL, NULL };
static HFONT g_titleFont = NULL;
static HFONT g_buttonFont = NULL;
static HFONT g_smallFont = NULL;

static HFONT MakeFont(int height, int weight)
{
    LOGFONT lf;
    ZeroMemory(&lf, sizeof(lf));
    lf.lfHeight = height;
    lf.lfWeight = weight;
    lf.lfCharSet = DEFAULT_CHARSET;
    lf.lfOutPrecision = OUT_DEFAULT_PRECIS;
    lf.lfClipPrecision = CLIP_DEFAULT_PRECIS;
    lf.lfQuality = DEFAULT_QUALITY;
    lf.lfPitchAndFamily = DEFAULT_PITCH | FF_SWISS;
    _tcscpy(lf.lfFaceName, TEXT("Tahoma"));
    return CreateFontIndirect(&lf);
}

static void ShowPlaceholder(HWND hwnd, LPCTSTR title, LPCTSTR message)
{
    MessageBox(hwnd, message, title, MB_OK | MB_ICONINFORMATION);
}

static void CreateMenuButton(HWND hwnd, int id, LPCTSTR label,
                             int x, int y, int width, int height)
{
    HWND button = CreateWindow(
        TEXT("BUTTON"), label,
        WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON,
        x, y, width, height,
        hwnd, (HMENU)(INT_PTR)id,
        GetModuleHandle(NULL), NULL);

    if (button != NULL && g_buttonFont != NULL)
        SendMessage(button, WM_SETFONT, (WPARAM)g_buttonFont, TRUE);

    if (id >= ID_BTN_GPS && id <= ID_BTN_EXIT)
        g_buttons[id - ID_BTN_GPS] = button;
}

static void LayoutControls(HWND hwnd)
{
    RECT rc;
    int width, height, margin, gap, buttonW, buttonH, startY;
    int col, row, x, y;
    LPCTSTR labels[6] = {
        TEXT("GPS NAVIGATION"),
        TEXT("DASH CAMERA"),
        TEXT("BLUETOOTH"),
        TEXT("FILE EXPLORER"),
        TEXT("SETTINGS"),
        TEXT("EXIT")
    };
    int ids[6] = {
        ID_BTN_GPS, ID_BTN_CAMERA, ID_BTN_BLUETOOTH,
        ID_BTN_FILES, ID_BTN_SETTINGS, ID_BTN_EXIT
    };
    int i;

    GetClientRect(hwnd, &rc);
    width = rc.right - rc.left;
    height = rc.bottom - rc.top;
    margin = 18;
    gap = 12;
    buttonW = (width - margin * 2 - gap) / 2;
    buttonH = (height - 150 - margin - gap * 2) / 3;
    if (buttonH < 38) buttonH = 38;
    startY = 105;

    for (i = 0; i < 6; ++i)
    {
        col = i % 2;
        row = i / 2;
        x = margin + col * (buttonW + gap);
        y = startY + row * (buttonH + gap);

        if (g_buttons[i] == NULL)
            CreateMenuButton(hwnd, ids[i], labels[i], x, y, buttonW, buttonH);
        else
            MoveWindow(g_buttons[i], x, y, buttonW, buttonH, TRUE);
    }
}

static void PaintShell(HWND hwnd)
{
    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(hwnd, &ps);
    RECT rc;
    HBRUSH background;
    HBRUSH header;
    RECT headerRc;

    GetClientRect(hwnd, &rc);
    background = CreateSolidBrush(RGB(22, 28, 38));
    FillRect(hdc, &rc, background);
    DeleteObject(background);

    headerRc.left = 0;
    headerRc.top = 0;
    headerRc.right = rc.right;
    headerRc.bottom = 82;
    header = CreateSolidBrush(RGB(0, 82, 145));
    FillRect(hdc, &headerRc, header);
    DeleteObject(header);

    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, RGB(255, 255, 255));
    if (g_titleFont != NULL)
        SelectObject(hdc, g_titleFont);
    DrawText(hdc, TEXT("DRIVE DUO"), -1, &headerRc,
             DT_CENTER | DT_VCENTER | DT_SINGLELINE);

    if (g_smallFont != NULL)
        SelectObject(hdc, g_smallFont);
    SetTextColor(hdc, RGB(210, 225, 240));
    headerRc.top = 57;
    headerRc.bottom = 80;
    DrawText(hdc, TEXT("CUSTOM WINDOWS CE MENU"), -1, &headerRc,
             DT_CENTER | DT_VCENTER | DT_SINGLELINE);

    EndPaint(hwnd, &ps);
}

static LRESULT CALLBACK ShellWndProc(HWND hwnd, UINT msg,
                                     WPARAM wParam, LPARAM lParam)
{
    switch (msg)
    {
    case WM_CREATE:
        LayoutControls(hwnd);
        return 0;

    case WM_SIZE:
        LayoutControls(hwnd);
        InvalidateRect(hwnd, NULL, TRUE);
        return 0;

    case WM_PAINT:
        PaintShell(hwnd);
        return 0;

    case WM_COMMAND:
        switch (LOWORD(wParam))
        {
        case ID_BTN_GPS:
            ShowPlaceholder(hwnd, TEXT("GPS Navigation"),
                TEXT("GPS launch is not configured yet. SmartST_CE.exe has not been changed."));
            return 0;
        case ID_BTN_CAMERA:
            ShowPlaceholder(hwnd, TEXT("Dash Camera"),
                TEXT("Camera launch path is not configured yet."));
            return 0;
        case ID_BTN_BLUETOOTH:
            ShowPlaceholder(hwnd, TEXT("Bluetooth"),
                TEXT("Bluetooth launch path is not configured yet."));
            return 0;
        case ID_BTN_FILES:
            ShowPlaceholder(hwnd, TEXT("File Explorer"),
                TEXT("File Explorer launch is not configured yet."));
            return 0;
        case ID_BTN_SETTINGS:
            ShowPlaceholder(hwnd, TEXT("Settings"),
                TEXT("Settings shortcuts are not configured yet."));
            return 0;
        case ID_BTN_EXIT:
            if (MessageBox(hwnd, TEXT("Close the custom shell?"),
                TEXT("Exit"), MB_YESNO | MB_ICONQUESTION) == IDYES)
                DestroyWindow(hwnd);
            return 0;
        }
        break;

    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProc(hwnd, msg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
                   LPTSTR lpCmdLine, int nCmdShow)
{
    WNDCLASS wc;
    HWND hwnd;
    MSG msg;

    (void)hPrevInstance;
    (void)lpCmdLine;
    (void)nCmdShow;

    InitCommonControls();

    g_titleFont = MakeFont(26, FW_BOLD);
    g_buttonFont = MakeFont(17, FW_BOLD);
    g_smallFont = MakeFont(12, FW_NORMAL);

    ZeroMemory(&wc, sizeof(wc));
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = ShellWndProc;
    wc.hInstance = hInstance;
    wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
    wc.lpszClassName = TEXT("CEWLShellWindow");

    if (!RegisterClass(&wc))
    {
        MessageBox(NULL, TEXT("Could not register shell window class."),
                   TEXT("CEWL"), MB_OK | MB_ICONERROR);
        return 1;
    }

    hwnd = CreateWindow(
        TEXT("CEWLShellWindow"),
        TEXT("CEWL - Drive Duo"),
        WS_POPUP | WS_VISIBLE,
        0, 0,
        GetSystemMetrics(SM_CXSCREEN),
        GetSystemMetrics(SM_CYSCREEN),
        NULL, NULL, hInstance, NULL);

    if (hwnd == NULL)
    {
        MessageBox(NULL, TEXT("Could not create shell window."),
                   TEXT("CEWL"), MB_OK | MB_ICONERROR);
        return 1;
    }

    ShowWindow(hwnd, SW_SHOW);
    UpdateWindow(hwnd);

    while (GetMessage(&msg, NULL, 0, 0) > 0)
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    if (g_titleFont != NULL) DeleteObject(g_titleFont);
    if (g_buttonFont != NULL) DeleteObject(g_buttonFont);
    if (g_smallFont != NULL) DeleteObject(g_smallFont);

    return (int)msg.wParam;
}