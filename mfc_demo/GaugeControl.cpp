#include "framework.h"
#include "GaugeControl.h"
#include <sstream>
#include <iomanip>

#define GAUGE_WINDOW_CLASS _T("CGaugeControlClass")

BOOL CGaugeControl::RegisterWindowClass(HINSTANCE hInstance)
{
    WNDCLASSEXW wcex = { 0 };
    wcex.cbSize = sizeof(WNDCLASSEXW);
    wcex.style = CS_HREDRAW | CS_VREDRAW | CS_DBLCLKS;
    wcex.lpfnWndProc = CGaugeControl::StaticWndProc;
    wcex.hInstance = hInstance;
    wcex.hCursor = LoadCursor(NULL, IDC_ARROW);
    wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wcex.lpszClassName = GAUGE_WINDOW_CLASS;

    return RegisterClassExW(&wcex) || GetLastError() == ERROR_CLASS_ALREADY_EXISTS;
}

LRESULT CALLBACK CGaugeControl::StaticWndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    CGaugeControl* pThis = NULL;

    if (message == WM_CREATE)
    {
        LPCREATESTRUCT pcs = (LPCREATESTRUCT)lParam;
        pThis = (CGaugeControl*)pcs->lpCreateParams;
        SetWindowLongPtrW(hWnd, GWLP_USERDATA, (LONG_PTR)pThis);
        pThis->m_hWnd = hWnd;
    }
    else
    {
        pThis = (CGaugeControl*)GetWindowLongPtrW(hWnd, GWLP_USERDATA);
    }

    if (pThis)
    {
        return pThis->WndProc(message, wParam, lParam);
    }
    else
    {
        return DefWindowProcW(hWnd, message, wParam, lParam);
    }
}

CGaugeControl::CGaugeControl()
    : m_hWnd(NULL)
    , m_clrBackground(RGB(30, 30, 30))
    , m_clrPointer(RGB(255, 50, 50))
    , m_dRangeMin(0.0)
    , m_dRangeMax(100.0)
    , m_dCurrentValue(0.0)
    , m_dStepInterval(0.0)
    , m_dMajorTickInterval(10.0)
    , m_dMinorTickInterval(2.0)
    , m_gdiplusToken(NULL)
{
    m_strName = _T("Gauge");
    InitializeGdiPlus();
}

CGaugeControl::~CGaugeControl()
{
    ShutdownGdiPlus();
}

void CGaugeControl::InitializeGdiPlus()
{
    GdiplusStartup(&m_gdiplusToken, &m_gdiplusStartupInput, NULL);
}

void CGaugeControl::ShutdownGdiPlus()
{
    if (m_gdiplusToken)
    {
        GdiplusShutdown(m_gdiplusToken);
        m_gdiplusToken = NULL;
    }
}

BOOL CGaugeControl::Create(LPCTSTR lpszWindowName, DWORD dwStyle, const RECT& rect, HWND hParentWnd, UINT nID, HINSTANCE hInstance)
{
    RegisterWindowClass(hInstance);

    m_hWnd = CreateWindowExW(
        0,
        GAUGE_WINDOW_CLASS,
        lpszWindowName,
        dwStyle | WS_CHILD | WS_VISIBLE,
        rect.left, rect.top,
        rect.right - rect.left,
        rect.bottom - rect.top,
        hParentWnd,
        (HMENU)(UINT_PTR)nID,
        hInstance,
        this
    );

    return (m_hWnd != NULL);
}

CString CGaugeControl::GetName() const
{
    return m_strName;
}

void CGaugeControl::SetName(LPCTSTR lpszName)
{
    m_strName = lpszName;
    if (m_hWnd)
    {
        InvalidateRect(m_hWnd, NULL, TRUE);
    }
}

COLORREF CGaugeControl::GetBackgroundColor() const
{
    return m_clrBackground;
}

void CGaugeControl::SetBackgroundColor(COLORREF color)
{
    m_clrBackground = color;
    if (m_hWnd)
    {
        InvalidateRect(m_hWnd, NULL, TRUE);
    }
}

COLORREF CGaugeControl::GetPointerColor() const
{
    return m_clrPointer;
}

void CGaugeControl::SetPointerColor(COLORREF color)
{
    m_clrPointer = color;
    if (m_hWnd)
    {
        InvalidateRect(m_hWnd, NULL, TRUE);
    }
}

double CGaugeControl::GetRangeMin() const
{
    return m_dRangeMin;
}

double CGaugeControl::GetRangeMax() const
{
    return m_dRangeMax;
}

void CGaugeControl::SetRange(double dMin, double dMax)
{
    if (dMin < dMax)
    {
        m_dRangeMin = dMin;
        m_dRangeMax = dMax;
        if (m_dCurrentValue < m_dRangeMin)
            m_dCurrentValue = m_dRangeMin;
        if (m_dCurrentValue > m_dRangeMax)
            m_dCurrentValue = m_dRangeMax;
        if (m_dStepInterval > 0.0)
        {
            m_dCurrentValue = ApplyStepInterval(m_dCurrentValue);
        }
        if (m_hWnd)
        {
            InvalidateRect(m_hWnd, NULL, TRUE);
        }
    }
}

double CGaugeControl::GetValue() const
{
    return m_dCurrentValue;
}

void CGaugeControl::SetValue(double dValue)
{
    dValue = ApplyStepInterval(dValue);
    if (dValue < m_dRangeMin)
        dValue = m_dRangeMin;
    if (dValue > m_dRangeMax)
        dValue = m_dRangeMax;
    m_dCurrentValue = dValue;
    if (m_hWnd)
    {
        InvalidateRect(m_hWnd, NULL, TRUE);
    }
}

double CGaugeControl::GetStepInterval() const
{
    return m_dStepInterval;
}

void CGaugeControl::SetStepInterval(double dInterval)
{
    if (dInterval < 0.0)
        dInterval = 0.0;
    m_dStepInterval = dInterval;
    if (m_hWnd && m_dStepInterval > 0.0)
    {
        double dAdjustedValue = ApplyStepInterval(m_dCurrentValue);
        if (dAdjustedValue != m_dCurrentValue)
        {
            m_dCurrentValue = dAdjustedValue;
            InvalidateRect(m_hWnd, NULL, TRUE);
        }
    }
}

double CGaugeControl::ApplyStepInterval(double dValue) const
{
    if (m_dStepInterval <= 0.0)
    {
        return dValue;
    }

    double dOffset = dValue - m_dRangeMin;
    double dSteps = floor(dOffset / m_dStepInterval + 0.5);
    double dResult = m_dRangeMin + dSteps * m_dStepInterval;

    return dResult;
}

double CGaugeControl::GetMajorTickInterval() const
{
    return m_dMajorTickInterval;
}

void CGaugeControl::SetMajorTickInterval(double dInterval)
{
    if (dInterval <= 0.0)
        return;
    m_dMajorTickInterval = dInterval;
    if (m_hWnd)
    {
        InvalidateRect(m_hWnd, NULL, TRUE);
    }
}

double CGaugeControl::GetMinorTickInterval() const
{
    return m_dMinorTickInterval;
}

void CGaugeControl::SetMinorTickInterval(double dInterval)
{
    if (dInterval <= 0.0)
        return;
    m_dMinorTickInterval = dInterval;
    if (m_hWnd)
    {
        InvalidateRect(m_hWnd, NULL, TRUE);
    }
}

void CGaugeControl::SetPosition(int x, int y, int nWidth, int nHeight)
{
    if (m_hWnd)
    {
        SetWindowPos(m_hWnd, NULL, x, y, nWidth, nHeight, SWP_NOZORDER);
    }
}

double CGaugeControl::GetAngleFromValue(double dValue)
{
    double startAngle = 135.0;
    double sweepAngle = 270.0;
    double range = m_dRangeMax - m_dRangeMin;
    if (range <= 0.0)
        return startAngle;
    double normalized = (dValue - m_dRangeMin) / range;
    return startAngle + normalized * sweepAngle;
}

void CGaugeControl::DrawGauge(Graphics& graphics)
{
    RECT rect;
    GetClientRect(m_hWnd, &rect);

    int width = rect.right - rect.left;
    int height = rect.bottom - rect.top;
    int size = min(width, height);
    int centerX = width / 2;
    int centerY = height / 2;
    int radius = size / 2 - 20;

    graphics.SetSmoothingMode(SmoothingModeAntiAlias);

    Color bgColor(
        GetRValue(m_clrBackground),
        GetGValue(m_clrBackground),
        GetBValue(m_clrBackground)
    );
    graphics.Clear(bgColor);

    Pen outerPen(Color(200, 200, 200), 3.0f);
    graphics.DrawEllipse(&outerPen, centerX - radius, centerY - radius, radius * 2, radius * 2);

    Pen innerPen(Color(80, 80, 80), 2.0f);
    int innerRadius = radius - 10;
    graphics.DrawEllipse(&innerPen, centerX - innerRadius, centerY - innerRadius, innerRadius * 2, innerRadius * 2);

    double startAngle = 135.0;
    double sweepAngle = 270.0;
    double dRange = m_dRangeMax - m_dRangeMin;

    if (dRange <= 0.0 || m_dMinorTickInterval <= 0.0)
    {
        return;
    }

    Pen majorTickPen(Color(200, 200, 200), 2.0f);
    Pen minorTickPen(Color(120, 120, 120), 1.0f);

    int nMajorStep = 0;
    if (m_dMajorTickInterval > 0.0 && m_dMinorTickInterval > 0.0)
    {
        nMajorStep = (int)(m_dMajorTickInterval / m_dMinorTickInterval + 0.5);
    }
    if (nMajorStep <= 0)
        nMajorStep = 1;

    int nTotalSteps = (int)(dRange / m_dMinorTickInterval + 0.5);

    for (int i = 0; i <= nTotalSteps; i++)
    {
        double dValue = m_dRangeMin + i * m_dMinorTickInterval;
        double angle = startAngle + (sweepAngle * i) / nTotalSteps;
        double rad = angle * REAL(3.1415926535) / 180.0;

        int tickOuterRadius = radius - 15;
        int tickInnerRadius = tickOuterRadius - 8;

        BOOL bIsMajorTick = FALSE;
        if (i % nMajorStep == 0)
        {
            bIsMajorTick = TRUE;
        }

        if (bIsMajorTick)
        {
            tickInnerRadius = tickOuterRadius - 15;
            int x1 = (int)(centerX + cos(rad) * tickOuterRadius);
            int y1 = (int)(centerY + sin(rad) * tickOuterRadius);
            int x2 = (int)(centerX + cos(rad) * tickInnerRadius);
            int y2 = (int)(centerY + sin(rad) * tickInnerRadius);
            graphics.DrawLine(&majorTickPen, x1, y1, x2, y2);

            CString strValue;
            strValue.Format(_T("%.0f"), dValue);

            int labelRadius = tickInnerRadius - 20;
            int labelX = (int)(centerX + cos(rad) * labelRadius);
            int labelY = (int)(centerY + sin(rad) * labelRadius);

            FontFamily fontFamily(_T("Arial"));
            Font font(&fontFamily, 10, FontStyleRegular, UnitPixel);
            SolidBrush textBrush(Color(200, 200, 200));
            StringFormat stringFormat;
            stringFormat.SetAlignment(StringAlignmentCenter);
            stringFormat.SetLineAlignment(StringAlignmentCenter);
            RectF labelRect((REAL)labelX - 20, (REAL)labelY - 10, 40.0f, 20.0f);
            graphics.DrawString(strValue, -1, &font, labelRect, &stringFormat, &textBrush);
        }
        else
        {
            int x1 = (int)(centerX + cos(rad) * tickOuterRadius);
            int y1 = (int)(centerY + sin(rad) * tickOuterRadius);
            int x2 = (int)(centerX + cos(rad) * tickInnerRadius);
            int y2 = (int)(centerY + sin(rad) * tickInnerRadius);
            graphics.DrawLine(&minorTickPen, x1, y1, x2, y2);
        }
    }

    double currentAngle = GetAngleFromValue(m_dCurrentValue);
    double rad = currentAngle * REAL(3.1415926535) / 180.0;

    Color pointerColor(
        GetRValue(m_clrPointer),
        GetGValue(m_clrPointer),
        GetBValue(m_clrPointer)
    );
    Pen pointerPen(pointerColor, 3.0f);
    SolidBrush pointerBrush(pointerColor);

    int pointerLength = innerRadius - 30;
    int pointerTail = 25;

    PointF pointerPoints[3];
    pointerPoints[0] = PointF(
        (REAL)(centerX + cos(rad) * pointerLength),
        (REAL)(centerY + sin(rad) * pointerLength)
    );

    double perpRad1 = rad + REAL(3.1415926535) / 2;
    double perpRad2 = rad - REAL(3.1415926535) / 2;
    int sideWidth = 5;

    pointerPoints[1] = PointF(
        (REAL)(centerX + cos(rad + 3.1415926535) * pointerTail + cos(perpRad1) * sideWidth),
        (REAL)(centerY + sin(rad + 3.1415926535) * pointerTail + sin(perpRad1) * sideWidth)
    );

    pointerPoints[2] = PointF(
        (REAL)(centerX + cos(rad + 3.1415926535) * pointerTail + cos(perpRad2) * sideWidth),
        (REAL)(centerY + sin(rad + 3.1415926535) * pointerTail + sin(perpRad2) * sideWidth)
    );

    graphics.FillPolygon(&pointerBrush, pointerPoints, 3);

    SolidBrush centerBrush(Color(50, 50, 50));
    int centerRadius = 12;
    graphics.FillEllipse(&centerBrush, centerX - centerRadius, centerY - centerRadius, centerRadius * 2, centerRadius * 2);

    Pen centerPen(Color(100, 100, 100), 2.0f);
    graphics.DrawEllipse(&centerPen, centerX - centerRadius, centerY - centerRadius, centerRadius * 2, centerRadius * 2);

    CString strValue;
    strValue.Format(_T("%.1f"), m_dCurrentValue);
    FontFamily fontFamily(_T("Arial"));
    Font valueFont(&fontFamily, 16, FontStyleBold, UnitPixel);
    SolidBrush valueBrush(Color(255, 255, 255));
    StringFormat valueFormat;
    valueFormat.SetAlignment(StringAlignmentCenter);
    valueFormat.SetLineAlignment(StringAlignmentNear);

    int valueY = centerY + radius - 60;
    RectF valueRect((REAL)centerX - 50, (REAL)valueY, 100.0f, 30.0f);
    graphics.DrawString(strValue, -1, &valueFont, valueRect, &valueFormat, &valueBrush);

    Font nameFont(&fontFamily, 12, FontStyleRegular, UnitPixel);
    SolidBrush nameBrush(Color(180, 180, 180));
    int nameY = valueY + 25;
    RectF nameRect((REAL)centerX - 60, (REAL)nameY, 120.0f, 20.0f);
    graphics.DrawString(m_strName, -1, &nameFont, nameRect, &valueFormat, &nameBrush);
}

void CGaugeControl::OnPaint()
{
    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(m_hWnd, &ps);

    RECT rect;
    GetClientRect(m_hWnd, &rect);

    HDC hMemDC = CreateCompatibleDC(hdc);
    HBITMAP hMemBitmap = CreateCompatibleBitmap(hdc, rect.right - rect.left, rect.bottom - rect.top);
    HBITMAP hOldBitmap = (HBITMAP)SelectObject(hMemDC, hMemBitmap);

    {
        Graphics graphics(hMemDC);
        DrawGauge(graphics);
    }

    BitBlt(hdc, 0, 0, rect.right - rect.left, rect.bottom - rect.top, hMemDC, 0, 0, SRCCOPY);

    SelectObject(hMemDC, hOldBitmap);
    DeleteObject(hMemBitmap);
    DeleteDC(hMemDC);

    EndPaint(m_hWnd, &ps);
}

LRESULT CGaugeControl::WndProc(UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_PAINT:
        OnPaint();
        return 0;

    case WM_ERASEBKGND:
        return 1;

    default:
        return DefWindowProcW(m_hWnd, message, wParam, lParam);
    }
}
