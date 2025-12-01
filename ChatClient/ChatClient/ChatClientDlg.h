
// ChatClientDlg.h: 헤더 파일
//

#pragma once
#include <WinSock2.h>
#pragma comment(lib, "ws2_32.lib")

#define WM_SOCKET (WM_USER + 1)


// CChatClientDlg 대화 상자
class CChatClientDlg : public CDialogEx
{
// 생성입니다.
public:
	CChatClientDlg(CWnd* pParent = nullptr);	// 표준 생성자입니다.

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_CHATCLIENT_DIALOG };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 지원입니다.


// 구현입니다.
protected:
	HICON m_hIcon;

	// 멤버 변수 추가
	SOCKET m_hSocket;
	CEdit m_editChat;
	CEdit m_editMsg;
	CEdit m_editIP;

	// 헬서 함수 선언
	void AppendTextToEdit(CString str);

	// 생성된 메시지 맵 함수
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg LRESULT OnSocket(WPARAM wParam, LPARAM lParam);
	afx_msg void OnBnClickedButtonConnect();
	afx_msg void OnBnClickedButtonSend();
	afx_msg void OnDestroy();
	DECLARE_MESSAGE_MAP()
public:
	
};
