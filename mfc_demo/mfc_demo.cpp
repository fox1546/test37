// mfc_demo.cpp : 定义应用程序的入口点。
//

#include "framework.h"
#include "mfc_demo.h"
#include "GaugeControl.h"
#include <commctrl.h>
#pragma comment(lib, "comctl32.lib")

#define MAX_LOADSTRING 100

HINSTANCE hInst;
WCHAR szTitle[MAX_LOADSTRING];
WCHAR szWindowClass[MAX_LOADSTRING];

CGaugeControl* g_pGaugeControl = NULL;
HWND g_hEditName = NULL;
HWND g_hEditBgColor = NULL;
HWND g_hEditPointerColor = NULL;
HWND g_hEditRangeMin = NULL;
HWND g_hEditRangeMax = NULL;
HWND g_hEditValue = NULL;
HWND g_hSliderValue = NULL;
HWND g_hEditStepInterval = NULL;
HWND g_hEditMajorTickInterval = NULL;
HWND g_hEditMinorTickInterval = NULL;

ATOM                MyRegisterClass(HINSTANCE hInstance);
BOOL                InitInstance(HINSTANCE, int);
LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK    About(HWND, UINT, WPARAM, LPARAM);

void CreateGaugeControls(HWND hWnd);
void OnBtnSetName(HWND hWnd);
void OnBtnSetBgColor(HWND hWnd);
void OnBtnSetPointerColor(HWND hWnd);
void OnBtnSetRange(HWND hWnd);
void OnBtnSetValue(HWND hWnd);
void OnBtnSetStepInterval(HWND hWnd);
void OnBtnSetMajorTickInterval(HWND hWnd);
void OnBtnSetMinorTickInterval(HWND hWnd);
void OnSliderValue(HWND hWnd, WPARAM wParam, LPARAM lParam);
void UpdateSliderRange();
COLORREF ColorFromString(LPCTSTR lpszColor);
CString StringFromColor(COLORREF color);

int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
                     _In_opt_ HINSTANCE hPrevInstance,
                     _In_ LPWSTR    lpCmdLine,
                     _In_ int       nCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    InitCommonControls();

    LoadStringW(hInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING);
    LoadStringW(hInstance, IDC_MFCDEMO, szWindowClass, MAX_LOADSTRING);
    MyRegisterClass(hInstance);

    if (!InitInstance (hInstance, nCmdShow))
    {
        return FALSE;
    }

    HACCEL hAccelTable = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_MFCDEMO));

    MSG msg;

    while (GetMessage(&msg, nullptr, 0, 0))
    {
        if (!TranslateAccelerator(msg.hwnd, hAccelTable, &msg))
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }

    return (int) msg.wParam;
}



ATOM MyRegisterClass(HINSTANCE hInstance)
{
    WNDCLASSEXW wcex;

    wcex.cbSize = sizeof(WNDCLASSEX);

    wcex.style          = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc    = WndProc;
    wcex.cbClsExtra     = 0;
    wcex.cbWndExtra     = 0;
    wcex.hInstance      = hInstance;
    wcex.hIcon          = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_MFCDEMO));
    wcex.hCursor        = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground  = (HBRUSH)(COLOR_BTNFACE+1);
    wcex.lpszMenuName   = MAKEINTRESOURCEW(IDC_MFCDEMO);
    wcex.lpszClassName  = szWindowClass;
    wcex.hIconSm        = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

    return RegisterClassExW(&wcex);
}

BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
   hInst = hInstance;

   HWND hWnd = CreateWindowW(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW,
      CW_USEDEFAULT, 0, 800, 720, nullptr, nullptr, hInstance, nullptr);

   if (!hWnd)
   {
      return FALSE;
   }

   ShowWindow(hWnd, nCmdShow);
   UpdateWindow(hWnd);

   return TRUE;
}

void CreateGaugeControls(HWND hWnd)
{
    g_pGaugeControl = new CGaugeControl();
    RECT rectGauge = { 20, 20, 420, 440 };
    g_pGaugeControl->Create(_T("Gauge"), WS_VISIBLE | WS_CHILD, rectGauge, hWnd, IDC_GAUGE_CONTROL, hInst);

    int nLeft = 460;
    int nTop = 20;
    int nWidth = 280;
    int nHeight = 25;
    int nBtnWidth = 80;
    int nSpacing = 10;

    CreateWindowW(L"STATIC", L"名称:", WS_VISIBLE | WS_CHILD | SS_LEFT,
        nLeft, nTop, 60, nHeight, hWnd, (HMENU)IDC_STATIC_NAME, hInst, NULL);

    g_hEditName = CreateWindowW(L"EDIT", L"速度", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL,
        nLeft + 65, nTop, nWidth - 65 - nBtnWidth - 5, nHeight, hWnd, (HMENU)IDC_EDIT_NAME, hInst, NULL);

    CreateWindowW(L"BUTTON", L"设置", WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
        nLeft + nWidth - nBtnWidth, nTop, nBtnWidth, nHeight, hWnd, (HMENU)IDC_BTN_SET_NAME, hInst, NULL);

    nTop += nHeight + nSpacing;

    CreateWindowW(L"STATIC", L"背景色(R,G,B):", WS_VISIBLE | WS_CHILD | SS_LEFT,
        nLeft, nTop, 100, nHeight, hWnd, (HMENU)IDC_STATIC_BG_COLOR, hInst, NULL);

    g_hEditBgColor = CreateWindowW(L"EDIT", L"30,30,30", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL,
        nLeft + 105, nTop, nWidth - 105 - nBtnWidth - 5, nHeight, hWnd, (HMENU)IDC_EDIT_BG_COLOR, hInst, NULL);

    CreateWindowW(L"BUTTON", L"设置", WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
        nLeft + nWidth - nBtnWidth, nTop, nBtnWidth, nHeight, hWnd, (HMENU)IDC_BTN_SET_BG_COLOR, hInst, NULL);

    nTop += nHeight + nSpacing;

    CreateWindowW(L"STATIC", L"指针色(R,G,B):", WS_VISIBLE | WS_CHILD | SS_LEFT,
        nLeft, nTop, 100, nHeight, hWnd, (HMENU)IDC_STATIC_POINTER_COLOR, hInst, NULL);

    g_hEditPointerColor = CreateWindowW(L"EDIT", L"255,50,50", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL,
        nLeft + 105, nTop, nWidth - 105 - nBtnWidth - 5, nHeight, hWnd, (HMENU)IDC_EDIT_POINTER_COLOR, hInst, NULL);

    CreateWindowW(L"BUTTON", L"设置", WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
        nLeft + nWidth - nBtnWidth, nTop, nBtnWidth, nHeight, hWnd, (HMENU)IDC_BTN_SET_POINTER_COLOR, hInst, NULL);

    nTop += nHeight + nSpacing;

    CreateWindowW(L"STATIC", L"量程范围:", WS_VISIBLE | WS_CHILD | SS_LEFT,
        nLeft, nTop, 60, nHeight, hWnd, (HMENU)IDC_STATIC_RANGE, hInst, NULL);

    g_hEditRangeMin = CreateWindowW(L"EDIT", L"0", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL,
        nLeft + 65, nTop, 50, nHeight, hWnd, (HMENU)IDC_EDIT_RANGE_MIN, hInst, NULL);

    CreateWindowW(L"STATIC", L"~", WS_VISIBLE | WS_CHILD | SS_CENTER,
        nLeft + 120, nTop, 20, nHeight, hWnd, (HMENU)IDC_STATIC, hInst, NULL);

    g_hEditRangeMax = CreateWindowW(L"EDIT", L"100", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL,
        nLeft + 145, nTop, 50, nHeight, hWnd, (HMENU)IDC_EDIT_RANGE_MAX, hInst, NULL);

    CreateWindowW(L"BUTTON", L"设置", WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
        nLeft + nWidth - nBtnWidth, nTop, nBtnWidth, nHeight, hWnd, (HMENU)IDC_BTN_SET_RANGE, hInst, NULL);

    nTop += nHeight + nSpacing;

    CreateWindowW(L"STATIC", L"当前值:", WS_VISIBLE | WS_CHILD | SS_LEFT,
        nLeft, nTop, 60, nHeight, hWnd, (HMENU)IDC_STATIC_VALUE, hInst, NULL);

    g_hEditValue = CreateWindowW(L"EDIT", L"0", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL,
        nLeft + 65, nTop, 80, nHeight, hWnd, (HMENU)IDC_EDIT_VALUE, hInst, NULL);

    CreateWindowW(L"BUTTON", L"设置", WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
        nLeft + 155, nTop, nBtnWidth, nHeight, hWnd, (HMENU)IDC_BTN_SET_VALUE, hInst, NULL);

    nTop += nHeight + nSpacing + 5;

    g_hSliderValue = CreateWindowW(TRACKBAR_CLASSW, L"", WS_VISIBLE | WS_CHILD | TBS_AUTOTICKS | TBS_ENABLESELRANGE,
        nLeft, nTop, nWidth, 40, hWnd, (HMENU)IDC_SLIDER_VALUE, hInst, NULL);

    SendMessage(g_hSliderValue, TBM_SETRANGE, TRUE, MAKELONG(0, 100));
    SendMessage(g_hSliderValue, TBM_SETPOS, TRUE, 0);
    SendMessage(g_hSliderValue, TBM_SETTICFREQ, 10, 0);

    nTop += 40 + nSpacing;

    CreateWindowW(L"STATIC", L"取值间隔:", WS_VISIBLE | WS_CHILD | SS_LEFT,
        nLeft, nTop, 60, nHeight, hWnd, (HMENU)IDC_STATIC_STEP_INTERVAL, hInst, NULL);

    g_hEditStepInterval = CreateWindowW(L"EDIT", L"0", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL,
        nLeft + 65, nTop, 80, nHeight, hWnd, (HMENU)IDC_EDIT_STEP_INTERVAL, hInst, NULL);

    CreateWindowW(L"BUTTON", L"设置", WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
        nLeft + 155, nTop, nBtnWidth, nHeight, hWnd, (HMENU)IDC_BTN_SET_STEP_INTERVAL, hInst, NULL);

    nTop += nHeight + nSpacing;

    CreateWindowW(L"STATIC", L"主刻度间隔:", WS_VISIBLE | WS_CHILD | SS_LEFT,
        nLeft, nTop, 70, nHeight, hWnd, (HMENU)IDC_STATIC_MAJOR_TICK_INTERVAL, hInst, NULL);

    g_hEditMajorTickInterval = CreateWindowW(L"EDIT", L"10", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL,
        nLeft + 75, nTop, 80, nHeight, hWnd, (HMENU)IDC_EDIT_MAJOR_TICK_INTERVAL, hInst, NULL);

    CreateWindowW(L"BUTTON", L"设置", WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
        nLeft + 160, nTop, nBtnWidth, nHeight, hWnd, (HMENU)IDC_BTN_SET_MAJOR_TICK_INTERVAL, hInst, NULL);

    nTop += nHeight + nSpacing;

    CreateWindowW(L"STATIC", L"次刻度间隔:", WS_VISIBLE | WS_CHILD | SS_LEFT,
        nLeft, nTop, 70, nHeight, hWnd, (HMENU)IDC_STATIC_MINOR_TICK_INTERVAL, hInst, NULL);

    g_hEditMinorTickInterval = CreateWindowW(L"EDIT", L"2", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL,
        nLeft + 75, nTop, 80, nHeight, hWnd, (HMENU)IDC_EDIT_MINOR_TICK_INTERVAL, hInst, NULL);

    CreateWindowW(L"BUTTON", L"设置", WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
        nLeft + 160, nTop, nBtnWidth, nHeight, hWnd, (HMENU)IDC_BTN_SET_MINOR_TICK_INTERVAL, hInst, NULL);
}

void UpdateSliderRange()
{
    if (g_pGaugeControl && g_hSliderValue)
    {
        double dMin = g_pGaugeControl->GetRangeMin();
        double dMax = g_pGaugeControl->GetRangeMax();
        double dValue = g_pGaugeControl->GetValue();

        int nMin = (int)(dMin * 10);
        int nMax = (int)(dMax * 10);
        int nValue = (int)(dValue * 10);

        SendMessage(g_hSliderValue, TBM_SETRANGE, TRUE, MAKELONG(nMin, nMax));
        SendMessage(g_hSliderValue, TBM_SETPOS, TRUE, nValue);
        SendMessage(g_hSliderValue, TBM_SETTICFREQ, (nMax - nMin) / 10, 0);
    }
}

COLORREF ColorFromString(LPCTSTR lpszColor)
{
    int r = 0, g = 0, b = 0;
    swscanf_s(lpszColor, L"%d,%d,%d", &r, &g, &b);
    r = max(0, min(255, r));
    g = max(0, min(255, g));
    b = max(0, min(255, b));
    return RGB(r, g, b);
}

CString StringFromColor(COLORREF color)
{
    CString str;
    str.Format(L"%d,%d,%d", GetRValue(color), GetGValue(color), GetBValue(color));
    return str;
}

void OnBtnSetName(HWND hWnd)
{
    if (g_pGaugeControl && g_hEditName)
    {
        CString strName;
        GetWindowText(g_hEditName, strName.GetBuffer(256), 256);
        strName.ReleaseBuffer();
        if (!strName.IsEmpty())
        {
            g_pGaugeControl->SetName(strName);
        }
    }
}

void OnBtnSetBgColor(HWND hWnd)
{
    if (g_pGaugeControl && g_hEditBgColor)
    {
        CString strColor;
        GetWindowText(g_hEditBgColor, strColor.GetBuffer(256), 256);
        strColor.ReleaseBuffer();
        COLORREF color = ColorFromString(strColor);
        g_pGaugeControl->SetBackgroundColor(color);
    }
}

void OnBtnSetPointerColor(HWND hWnd)
{
    if (g_pGaugeControl && g_hEditPointerColor)
    {
        CString strColor;
        GetWindowText(g_hEditPointerColor, strColor.GetBuffer(256), 256);
        strColor.ReleaseBuffer();
        COLORREF color = ColorFromString(strColor);
        g_pGaugeControl->SetPointerColor(color);
    }
}

void OnBtnSetRange(HWND hWnd)
{
    if (g_pGaugeControl && g_hEditRangeMin && g_hEditRangeMax)
    {
        CString strMin, strMax;
        GetWindowText(g_hEditRangeMin, strMin.GetBuffer(256), 256);
        GetWindowText(g_hEditRangeMax, strMax.GetBuffer(256), 256);
        strMin.ReleaseBuffer();
        strMax.ReleaseBuffer();

        double dMin = _wtof(strMin);
        double dMax = _wtof(strMax);

        if (dMin < dMax)
        {
            g_pGaugeControl->SetRange(dMin, dMax);
            UpdateSliderRange();

            CString strValue;
            strValue.Format(L"%.1f", g_pGaugeControl->GetValue());
            SetWindowText(g_hEditValue, strValue);
        }
    }
}

void OnBtnSetValue(HWND hWnd)
{
    if (g_pGaugeControl && g_hEditValue)
    {
        CString strValue;
        GetWindowText(g_hEditValue, strValue.GetBuffer(256), 256);
        strValue.ReleaseBuffer();
        double dValue = _wtof(strValue);
        g_pGaugeControl->SetValue(dValue);
        UpdateSliderRange();
    }
}

void OnBtnSetStepInterval(HWND hWnd)
{
    if (g_pGaugeControl && g_hEditStepInterval)
    {
        CString strInterval;
        GetWindowText(g_hEditStepInterval, strInterval.GetBuffer(256), 256);
        strInterval.ReleaseBuffer();
        double dInterval = _wtof(strInterval);
        g_pGaugeControl->SetStepInterval(dInterval);
        UpdateSliderRange();

        CString strValue;
        strValue.Format(L"%.1f", g_pGaugeControl->GetValue());
        SetWindowText(g_hEditValue, strValue);
    }
}

void OnBtnSetMajorTickInterval(HWND hWnd)
{
    if (g_pGaugeControl && g_hEditMajorTickInterval)
    {
        CString strInterval;
        GetWindowText(g_hEditMajorTickInterval, strInterval.GetBuffer(256), 256);
        strInterval.ReleaseBuffer();
        double dInterval = _wtof(strInterval);
        g_pGaugeControl->SetMajorTickInterval(dInterval);
    }
}

void OnBtnSetMinorTickInterval(HWND hWnd)
{
    if (g_pGaugeControl && g_hEditMinorTickInterval)
    {
        CString strInterval;
        GetWindowText(g_hEditMinorTickInterval, strInterval.GetBuffer(256), 256);
        strInterval.ReleaseBuffer();
        double dInterval = _wtof(strInterval);
        g_pGaugeControl->SetMinorTickInterval(dInterval);
    }
}

void OnSliderValue(HWND hWnd, WPARAM wParam, LPARAM lParam)
{
    if (g_pGaugeControl && g_hSliderValue)
    {
        int nPos = (int)SendMessage(g_hSliderValue, TBM_GETPOS, 0, 0);
        double dValue = nPos / 10.0;
        g_pGaugeControl->SetValue(dValue);

        double dActualValue = g_pGaugeControl->GetValue();
        CString strValue;
        strValue.Format(L"%.1f", dActualValue);
        SetWindowText(g_hEditValue, strValue);
    }
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_CREATE:
        CreateGaugeControls(hWnd);
        break;

    case WM_COMMAND:
        {
            int wmId = LOWORD(wParam);
            switch (wmId)
            {
            case IDM_ABOUT:
                DialogBox(hInst, MAKEINTRESOURCE(IDD_ABOUTBOX), hWnd, About);
                break;
            case IDM_EXIT:
                DestroyWindow(hWnd);
                break;
            case IDC_BTN_SET_NAME:
                OnBtnSetName(hWnd);
                break;
            case IDC_BTN_SET_BG_COLOR:
                OnBtnSetBgColor(hWnd);
                break;
            case IDC_BTN_SET_POINTER_COLOR:
                OnBtnSetPointerColor(hWnd);
                break;
            case IDC_BTN_SET_RANGE:
                OnBtnSetRange(hWnd);
                break;
            case IDC_BTN_SET_VALUE:
                OnBtnSetValue(hWnd);
                break;
            case IDC_BTN_SET_STEP_INTERVAL:
                OnBtnSetStepInterval(hWnd);
                break;
            case IDC_BTN_SET_MAJOR_TICK_INTERVAL:
                OnBtnSetMajorTickInterval(hWnd);
                break;
            case IDC_BTN_SET_MINOR_TICK_INTERVAL:
                OnBtnSetMinorTickInterval(hWnd);
                break;
            default:
                return DefWindowProc(hWnd, message, wParam, lParam);
            }
        }
        break;

    case WM_HSCROLL:
        if ((HWND)lParam == g_hSliderValue)
        {
            OnSliderValue(hWnd, wParam, lParam);
        }
        break;

    case WM_PAINT:
        {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hWnd, &ps);
            EndPaint(hWnd, &ps);
        }
        break;

    case WM_DESTROY:
        if (g_pGaugeControl)
        {
            delete g_pGaugeControl;
            g_pGaugeControl = NULL;
        }
        PostQuitMessage(0);
        break;

    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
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
