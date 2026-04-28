#pragma once

#include <gdiplus.h>
#pragma comment(lib, "gdiplus.lib")

using namespace Gdiplus;

class CGaugeControl
{
public:
    static BOOL RegisterWindowClass(HINSTANCE hInstance);
    static LRESULT CALLBACK StaticWndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);

    CGaugeControl();
    ~CGaugeControl();

    BOOL Create(LPCTSTR lpszWindowName, DWORD dwStyle, const RECT& rect, HWND hParentWnd, UINT nID, HINSTANCE hInstance);
    HWND GetSafeHwnd() const { return m_hWnd; }

    CString GetName() const;
    void SetName(LPCTSTR lpszName);

    COLORREF GetBackgroundColor() const;
    void SetBackgroundColor(COLORREF color);

    COLORREF GetPointerColor() const;
    void SetPointerColor(COLORREF color);

    double GetRangeMin() const;
    double GetRangeMax() const;
    void SetRange(double dMin, double dMax);

    double GetValue() const;
    void SetValue(double dValue);

    double GetStepInterval() const;
    void SetStepInterval(double dInterval);

    double GetMajorTickInterval() const;
    void SetMajorTickInterval(double dInterval);

    double GetMinorTickInterval() const;
    void SetMinorTickInterval(double dInterval);

    void SetPosition(int x, int y, int nWidth, int nHeight);

private:
    HWND m_hWnd;
    CString m_strName;
    COLORREF m_clrBackground;
    COLORREF m_clrPointer;
    double m_dRangeMin;
    double m_dRangeMax;
    double m_dCurrentValue;
    double m_dStepInterval;
    double m_dMajorTickInterval;
    double m_dMinorTickInterval;

    GdiplusStartupInput m_gdiplusStartupInput;
    ULONG_PTR m_gdiplusToken;

    double ApplyStepInterval(double dValue) const;

    void InitializeGdiPlus();
    void ShutdownGdiPlus();

    LRESULT WndProc(UINT message, WPARAM wParam, LPARAM lParam);
    void OnPaint();
    void DrawGauge(Graphics& graphics);
    double GetAngleFromValue(double dValue);
};
