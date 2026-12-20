#pragma once
#include <vector>
class CTaskbarHelper
{
public:
    //获取所有副显示器上的任务栏，并确保按显示器的顺序
    //display_numbers: 可选，返回每个任务栏所在显示器的Windows编号（\\.\DISPLAYn中的n）
    static void GetAllSecondaryDisplayTaskbar(std::vector<HWND>& secondary_taskbars, std::vector<int>* display_numbers = nullptr);

    //获取所有活动显示器及其Windows编号（按编号从小到大排序）
    static void GetAllDisplays(std::vector<int>& display_numbers, std::vector<bool>& is_primary);

    //获取当前主显示器的Windows编号（获取失败时返回0）
    static int GetPrimaryDisplayNumber();

    //根据显示器编号查找对应的任务栏窗口句柄（display_number为0时表示主显示器；找不到时回退到主显示器任务栏）
    //is_secondary_display：返回找到的是否为副显示器的任务栏
    static HWND GetTaskbarHwndByDisplayNumber(int display_number, bool& is_secondary_display);

    //获取显示器数量
    static int GetDisplayNum();

    //获取副显示器任务栏的数量
    static int GetSecondaryTaskbarNum();
};

