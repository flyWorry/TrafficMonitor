#pragma once
#include "BaseDialog.h"
#include <set>
#include <vector>

// CSelectDisplaysDlg 对话框
// 用于勾选任务栏窗口要同时显示的显示器
class CSelectDisplaysDlg : public CBaseDialog
{
    DECLARE_DYNAMIC(CSelectDisplaysDlg)

public:
    CSelectDisplaysDlg(const std::set<int>& selected_displays, CWnd* pParent = nullptr);
    virtual ~CSelectDisplaysDlg();

    const std::set<int>& GetData() const { return m_displays; }

// 对话框数据
#ifdef AFX_DESIGN_TIME
    enum { IDD = IDD_SELECT_DISPLAYS_DIALOG };
#endif

private:
    CCheckListBox m_list_ctrl;
    std::vector<int> m_display_numbers;     //列表项对应的显示器编号：-1表示全部显示器，0表示主显示器，大于0为显示器编号
    std::set<int> m_displays;               //当前勾选的显示器编号（-1表示全部显示器）
    bool m_updating_check{ false };         //正在由代码同步勾选状态，避免递归处理通知

    void UpdateAllDisplaysCheck();

protected:
    virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持
    virtual CString GetDialogName() const override;

    DECLARE_MESSAGE_MAP()

public:
    virtual BOOL OnInitDialog();
    virtual void OnOK();
    afx_msg void OnCheckChanged();
};
