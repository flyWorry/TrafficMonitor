// SelectDisplaysDlg.cpp : 实现文件
//

#include "stdafx.h"
#include "TrafficMonitor.h"
#include "SelectDisplaysDlg.h"
#include "afxdialogex.h"
#include "TaskbarHelper.h"

// CSelectDisplaysDlg 对话框

IMPLEMENT_DYNAMIC(CSelectDisplaysDlg, CBaseDialog)

CSelectDisplaysDlg::CSelectDisplaysDlg(const std::set<int>& selected_displays, CWnd* pParent /*=nullptr*/)
    : m_displays(selected_displays), CBaseDialog(IDD_SELECT_DISPLAYS_DIALOG, pParent)
{
}

CSelectDisplaysDlg::~CSelectDisplaysDlg()
{
}

void CSelectDisplaysDlg::DoDataExchange(CDataExchange* pDX)
{
    CBaseDialog::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_LIST1, m_list_ctrl);
}

CString CSelectDisplaysDlg::GetDialogName() const
{
    return _T("SelectDisplaysDlg");
}

BEGIN_MESSAGE_MAP(CSelectDisplaysDlg, CBaseDialog)
    ON_CLBN_CHKCHANGE(IDC_LIST1, &CSelectDisplaysDlg::OnCheckChanged)
END_MESSAGE_MAP()


// CSelectDisplaysDlg 消息处理程序

BOOL CSelectDisplaysDlg::OnInitDialog()
{
    CBaseDialog::OnInitDialog();

    // TODO: 在此添加额外的初始化
    m_list_ctrl.SetItemHeight(0, theApp.DPI(20));

    m_display_numbers.clear();
    std::vector<int> display_numbers;
    std::vector<bool> display_is_primary;
    CTaskbarHelper::GetAllDisplays(display_numbers, display_is_primary);

    //第0项为“全部显示器”
    m_display_numbers.push_back(-1);
    int index = m_list_ctrl.AddString(CCommon::LoadText(IDS_ALL_DISPLAYS));
    m_list_ctrl.SetCheck(index, m_displays.count(-1) != 0);

    //接着是主显示器（0表示当前主显示器）
    m_display_numbers.push_back(0);
    index = m_list_ctrl.AddString(CCommon::LoadText(IDS_PRIMARY_DISPLAY));
    m_list_ctrl.SetCheck(index, (m_displays.count(0) != 0 || m_displays.count(-1) != 0));

    //添加所有活动显示器（按Windows中的显示器编号排序）
    for (size_t i = 0; i < display_numbers.size(); i++)
    {
        m_display_numbers.push_back(display_numbers[i]);
        CString display_str = CCommon::LoadTextFormat(IDS_DISPLAY, { display_numbers[i] });
        index = m_list_ctrl.AddString(display_str);
        m_list_ctrl.SetCheck(index, (m_displays.count(display_numbers[i]) != 0 || m_displays.count(-1) != 0));
    }

    //如果当前已勾选所有具体显示器（包括旧配置），同时勾选“全部显示器”
    UpdateAllDisplaysCheck();

    return TRUE;  // return TRUE unless you set the focus to a control
                  // 异常: OCX 属性页应返回 FALSE
}

void CSelectDisplaysDlg::UpdateAllDisplaysCheck()
{
    if (m_display_numbers.size() <= 1)
        return;
    bool all_checked = true;
    for (size_t i = 1; i < m_display_numbers.size(); i++)
    {
        if (m_list_ctrl.GetCheck(static_cast<int>(i)) == 0)
        {
            all_checked = false;
            break;
        }
    }
    bool old_updating = m_updating_check;
    m_updating_check = true;
    m_list_ctrl.SetCheck(0, all_checked ? TRUE : FALSE);
    m_updating_check = old_updating;
}

void CSelectDisplaysDlg::OnCheckChanged()
{
    if (m_updating_check)
        return;
    int cur_index = m_list_ctrl.GetCurSel();
    if (cur_index < 0 || cur_index >= static_cast<int>(m_display_numbers.size()))
        return;

    m_updating_check = true;
    if (m_display_numbers[cur_index] == -1)
    {
        //点击“全部显示器”时，同时勾选或取消所有具体显示器
        bool checked = (m_list_ctrl.GetCheck(cur_index) != 0);
        for (int i = 0; i < static_cast<int>(m_display_numbers.size()); i++)
            m_list_ctrl.SetCheck(i, checked ? TRUE : FALSE);
    }
    else
    {
        //勾选状态变化后，同步“全部显示器”的勾选状态
        bool all_checked = true;
        for (int i = 1; i < static_cast<int>(m_display_numbers.size()); i++)
        {
            if (m_list_ctrl.GetCheck(i) == 0)
            {
                all_checked = false;
                break;
            }
        }
        m_list_ctrl.SetCheck(0, all_checked ? TRUE : FALSE);
    }
    m_updating_check = false;
}


void CSelectDisplaysDlg::OnOK()
{
    // TODO: 在此添加专用代码和/或调用基类
    bool all_displays_checked = !m_display_numbers.empty() && m_list_ctrl.GetCheck(0) != 0;
    if (all_displays_checked)
    {
        //保存为-1，表示跟随当前连接的所有显示器（以后接入新显示器也会自动显示）
        m_displays.clear();
        m_displays.insert(-1);
        CBaseDialog::OnOK();
        return;
    }

    std::set<int> displays;
    for (int i = 1; i < static_cast<int>(m_display_numbers.size()); i++)
    {
        if (m_list_ctrl.GetCheck(i) != 0)
            displays.insert(m_display_numbers[i]);
    }

    if (displays.empty())
    {
        MessageBox(CCommon::LoadText(IDS_SELECT_AT_LEASE_ONE_WARNING), NULL, MB_ICONWARNING | MB_OK);
        return;
    }

    m_displays = displays;
    CBaseDialog::OnOK();
}
