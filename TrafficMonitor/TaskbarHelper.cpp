#include "stdafx.h"
#include "TaskbarHelper.h"
#include <algorithm>

// 从显示器设备名（如 \\.\DISPLAY2）中解析Windows显示器编号
static int GetDisplayNumberFromDeviceName(LPCTSTR device_name)
{
    if (device_name == nullptr)
        return 0;
    const TCHAR* p = device_name;
    const TCHAR* end = p + _tcslen(p);
    while (end > p && !(end[-1] >= _T('0') && end[-1] <= _T('9')))
        --end;
    const TCHAR* begin = end;
    while (begin > p && begin[-1] >= _T('0') && begin[-1] <= _T('9'))
        --begin;
    if (begin == end)
        return 0;
    int number = 0;
    for (const TCHAR* q = begin; q < end; ++q)
        number = number * 10 + (*q - _T('0'));
    return number;
}

// 存储显示器信息
struct MonitorInfo
{
    HMONITOR hMonitor;
    CRect rect;
    int display_number{};
    bool is_primary{};
};

// 存储任务栏信息
struct TaskbarInfo
{
    HWND hwnd;
    CRect rect;
    int display_number{};
};

std::vector<MonitorInfo> monitors;
std::vector<TaskbarInfo> taskbars;

// 枚举显示器的回调函数
static BOOL CALLBACK MonitorEnumProc(HMONITOR hMonitor, HDC hdcMonitor, LPRECT lprcMonitor, LPARAM dwData)
{
    MonitorInfo info;
    info.hMonitor = hMonitor;
    info.rect = *lprcMonitor;
    MONITORINFOEX monitor_info{};
    monitor_info.cbSize = sizeof(monitor_info);
    if (::GetMonitorInfo(hMonitor, &monitor_info))
    {
        info.display_number = GetDisplayNumberFromDeviceName(monitor_info.szDevice);
        info.is_primary = (monitor_info.dwFlags & MONITORINFOF_PRIMARY) != 0;
    }
    if (!info.rect.IsRectEmpty())
        monitors.push_back(info);
    else
        ASSERT(FALSE);
    return TRUE;
}

// 枚举窗口的回调函数
static BOOL CALLBACK EnumWindowsProc(HWND hwnd, LPARAM lParam)
{
    TCHAR className[256];
    GetClassName(hwnd, className, 256);

    // 检查是否是副显示器的任务栏
    if (_tcscmp(className, _T("Shell_SecondaryTrayWnd")) == 0)
    {
        TaskbarInfo info;
        info.hwnd = hwnd;
        GetWindowRect(hwnd, &info.rect);
        HMONITOR hMonitor = ::MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
        MONITORINFOEX monitor_info{};
        monitor_info.cbSize = sizeof(monitor_info);
        if (hMonitor != nullptr && ::GetMonitorInfo(hMonitor, &monitor_info))
            info.display_number = GetDisplayNumberFromDeviceName(monitor_info.szDevice);
        taskbars.push_back(info);
    }

    return TRUE;
}

// 比较函数：按显示器的左上角坐标排序
static bool CompareTaskbarByMonitorOrder(const TaskbarInfo& a, const TaskbarInfo& b)
{
    // 遍历所有显示器
    for (const auto& monitor : monitors)
    {
        // 检查任务栏 a 是否在当前显示器内
        bool aInMonitor = (a.rect.left >= monitor.rect.left && a.rect.top >= monitor.rect.top);
        // 检查任务栏 b 是否在当前显示器内
        bool bInMonitor = (b.rect.left >= monitor.rect.left && b.rect.top >= monitor.rect.top);

        // 如果 a 在当前显示器内而 b 不在，则 a 应该在 b 前面
        if (aInMonitor && !bInMonitor)
            return true;
        // 如果 b 在当前显示器内而 a 不在，则 b 应该在 a 前面
        if (bInMonitor && !aInMonitor)
            return false;
        // 如果 a 和 b 都在当前显示器内，则按任务栏的位置排序
        if (aInMonitor && bInMonitor)
        {
            if (a.rect.left != b.rect.left)
                return a.rect.left < b.rect.left;
            return a.rect.top < b.rect.top;
        }
    }
    // 默认情况下，a 和 b 相等
    return false;
}

void CTaskbarHelper::GetAllSecondaryDisplayTaskbar(std::vector<HWND>& secondary_taskbars, std::vector<int>* display_numbers)
{
    monitors.clear();
    taskbars.clear();
    secondary_taskbars.clear();
    if (display_numbers != nullptr)
        display_numbers->clear();

    // 获取所有显示器信息
    EnumDisplayMonitors(NULL, NULL, MonitorEnumProc, 0);

    // 获取所有任务栏句柄
    EnumWindows(EnumWindowsProc, 0);

    // 按显示器顺序对任务栏排序
    std::sort(taskbars.begin(), taskbars.end(), CompareTaskbarByMonitorOrder);

    //保存任务栏句柄
    for (const auto& taskbar : taskbars)
    {
        secondary_taskbars.push_back(taskbar.hwnd);
        if (display_numbers != nullptr)
            display_numbers->push_back(taskbar.display_number);
    }
}

int CTaskbarHelper::GetPrimaryDisplayNumber()
{
    monitors.clear();
    EnumDisplayMonitors(NULL, NULL, MonitorEnumProc, 0);
    for (const auto& monitor : monitors)
    {
        if (monitor.is_primary)
            return monitor.display_number;
    }
    return 0;
}

HWND CTaskbarHelper::GetTaskbarHwndByDisplayNumber(int display_number, bool& is_secondary_display)
{
    is_secondary_display = false;
    int primary_display_number = GetPrimaryDisplayNumber();
    if (display_number <= 0 || (primary_display_number > 0 && display_number == primary_display_number))
        return ::FindWindow(_T("Shell_TrayWnd"), nullptr);

    //在副显示器任务栏中查找与指定显示器编号匹配的任务栏
    std::vector<HWND> secondary_taskbars;
    std::vector<int> secondary_numbers;
    GetAllSecondaryDisplayTaskbar(secondary_taskbars, &secondary_numbers);
    for (size_t i = 0; i < secondary_taskbars.size(); i++)
    {
        if (secondary_numbers[i] == display_number)
        {
            is_secondary_display = true;
            return secondary_taskbars[i];
        }
    }
    //找不到指定的显示器任务栏时回退到主显示器任务栏
    return ::FindWindow(_T("Shell_TrayWnd"), nullptr);
}

void CTaskbarHelper::GetAllDisplays(std::vector<int>& display_numbers, std::vector<bool>& is_primary)
{
    monitors.clear();
    EnumDisplayMonitors(NULL, NULL, MonitorEnumProc, 0);

    struct DisplayEntry
    {
        int number;
        bool primary;
    };
    std::vector<DisplayEntry> displays;
    for (const auto& monitor : monitors)
    {
        if (monitor.display_number > 0)
            displays.push_back({ monitor.display_number, monitor.is_primary });
    }
    std::sort(displays.begin(), displays.end(), [](const DisplayEntry& a, const DisplayEntry& b) { return a.number < b.number; });

    display_numbers.clear();
    is_primary.clear();
    int last_number = -1;
    for (const auto& display : displays)
    {
        if (display.number == last_number)
            continue;
        display_numbers.push_back(display.number);
        is_primary.push_back(display.primary);
        last_number = display.number;
    }
}

int CTaskbarHelper::GetDisplayNum()
{
    monitors.clear();
    EnumDisplayMonitors(NULL, NULL, MonitorEnumProc, 0);
    return static_cast<int>(monitors.size());
}

int CTaskbarHelper::GetSecondaryTaskbarNum()
{
    taskbars.clear();
    EnumWindows(EnumWindowsProc, 0);
    return static_cast<int>(taskbars.size());
}
