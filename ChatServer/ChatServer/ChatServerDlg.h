
// ChatServerDlg.h: 헤더 파일
//

#pragma once
#include <WinSock2.h>
#pragma comment(lib, "ws2_32.lib")
#define WM_SOCKET (WM_USER + 1)



// CChatServerDlg 대화 상자
class CChatServerDlg : public CDialogEx
{
// 생성입니다.
public:
	CChatServerDlg(CWnd* pParent = nullptr);	// 표준 생성자입니다.
	

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_CHATSERVER_DIALOG };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 지원입니다.


// 구현입니다.
protected:
	HICON m_hIcon;

	// 리스닝 소켓(클라이언트의 접속을 기다리는 소켓)
	SOCKET m_hListenSocket;
	// 접속된 클라이언트 소켓들을 관리할 배열
	CArray<SOCKET> m_ClientSocketArray;
	// 로그를 출력할 리스트 박스
	CListBox m_logListBox;
	CEdit m_editMsg;

	// 생성된 메시지 맵 함수
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg LRESULT OnSocket(WPARAM wParam, LPARAM lParam);
	afx_msg void OnDestroy();
	DECLARE_MESSAGE_MAP()
public:
	
	afx_msg void OnBnClickedButtonSend();
};
