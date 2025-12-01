
// ChatServerDlg.cpp: 구현 파일
//

#include "pch.h"
#include "framework.h"
#include "ChatServer.h"
#include "ChatServerDlg.h"
#include "afxdialogex.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// 응용 프로그램 정보에 사용되는 CAboutDlg 대화 상자입니다.

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ABOUTBOX };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

// 구현입니다.
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialogEx(IDD_ABOUTBOX)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}
BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()



// CChatServerDlg 대화 상자



CChatServerDlg::CChatServerDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_CHATSERVER_DIALOG, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CChatServerDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_LOG, m_logListBox);
	DDX_Control(pDX, IDC_EDIT_MSG, m_editMsg);
}

BEGIN_MESSAGE_MAP(CChatServerDlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_MESSAGE(WM_SOCKET, &CChatServerDlg::OnSocket)
	ON_BN_CLICKED(IDC_BUTTON_SEND, &CChatServerDlg::OnBnClickedButtonSend)
	ON_WM_DESTROY()
	
END_MESSAGE_MAP()


// CChatServerDlg 메시지 처리기

BOOL CChatServerDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// 시스템 메뉴에 "정보..." 메뉴 항목을 추가합니다.

	// IDM_ABOUTBOX는 시스템 명령 범위에 있어야 합니다.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != nullptr)
	{
		BOOL bNameValid;
		CString strAboutMenu;
		bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
		ASSERT(bNameValid);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// 이 대화 상자의 아이콘을 설정합니다.  응용 프로그램의 주 창이 대화 상자가 아닐 경우에는
	//  프레임워크가 이 작업을 자동으로 수행합니다.
	SetIcon(m_hIcon, TRUE);			// 큰 아이콘을 설정합니다.
	SetIcon(m_hIcon, FALSE);		// 작은 아이콘을 설정합니다.

	// TODO: 여기에 추가 초기화 작업을 추가합니다.
	// Winsock 초기화
	WSADATA wsaData;
	if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0)
	{
		AfxMessageBox(_T("Winsock 초기화 실패"));
		return FALSE;
	}
	// 리스닝 소켓 생성
	m_hListenSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	if (m_hListenSocket == INVALID_SOCKET)
	{
		AfxMessageBox(_T("리스닝 소켓 생성 실패"));
		return FALSE;
	}

	// 서버 주소 설정(포트 9000번 사용)
	SOCKADDR_IN serverAddr;
	memset(&serverAddr, 0, sizeof(serverAddr));
	serverAddr.sin_family = AF_INET;
	serverAddr.sin_addr.s_addr = htonl(INADDR_ANY); // 모든 IP에서 접속 허용
	serverAddr.sin_port = htons(9000);

	// 소켓에 주소 바인딩
	if (bind(m_hListenSocket, (SOCKADDR*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR)
	{
		AfxMessageBox(_T("바인딩 실패"));
		closesocket(m_hListenSocket);
		return FALSE;
	}
	// 리스닝 상태 시작
	if (listen(m_hListenSocket, 6) == SOCKET_ERROR)
	{
		AfxMessageBox(_T("리스닝 실패"));
		closesocket(m_hListenSocket);
		return FALSE;
	}

	// 비동기 이벤트 등록
	if (WSAAsyncSelect(m_hListenSocket, m_hWnd, WM_SOCKET, FD_ACCEPT) == SOCKET_ERROR)
	{
		AfxMessageBox(_T("WSAAsyncSelect 실패"));
		closesocket(m_hListenSocket);
		return FALSE;
	}
	m_logListBox.AddString(_T("서버가 9000번 포트에서 시작되었습니다."));
	m_logListBox.AddString(_T("information 이나 command를 입력하면 정보를 얻을 수 있습니다."));




	return TRUE;  // 포커스를 컨트롤에 설정하지 않으면 TRUE를 반환합니다.
}

void CChatServerDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialogEx::OnSysCommand(nID, lParam);
	}
}

// 대화 상자에 최소화 단추를 추가할 경우 아이콘을 그리려면
//  아래 코드가 필요합니다.  문서/뷰 모델을 사용하는 MFC 애플리케이션의 경우에는
//  프레임워크에서 이 작업을 자동으로 수행합니다.

void CChatServerDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // 그리기를 위한 디바이스 컨텍스트입니다.

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// 클라이언트 사각형에서 아이콘을 가운데에 맞춥니다.
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// 아이콘을 그립니다.
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
	}
}

// 사용자가 최소화된 창을 끄는 동안에 커서가 표시되도록 시스템에서
//  이 함수를 호출합니다.
HCURSOR CChatServerDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}

LRESULT CChatServerDlg::OnSocket(WPARAM wParam, LPARAM  lParam)
{
	// wParam : 이벤트가 발생한 소켓
	// lParam : 하위 16비트는 이벤트 종류, 상위 16비트는 오류 코드
	SOCKET hSocket = (SOCKET)wParam; 
	int nEvent = LOWORD(lParam);
	int nError = HIWORD(lParam);

	if (nError != 0)
	{
		m_logListBox.AddString(_T("소켓 오류 발생"));
		closesocket(hSocket);

		return 0;
	}

	switch (nEvent)
	{
		// 클라이언트 접속 요청
		case FD_ACCEPT:
		{
			SOCKADDR_IN clientAddr;
			int nAddrSize = sizeof(clientAddr);

			// 새로운 클라이언트 소켓 생성
			SOCKET hClientSocket = accept(hSocket, (SOCKADDR*)&clientAddr, &nAddrSize);
			if (hClientSocket == INVALID_SOCKET)
			{
				m_logListBox.AddString(_T("Accept 실패"));
				break;
			}

			m_logListBox.AddString(_T("새로운 클라이언트가 접속했습니다."));

			m_ClientSocketArray.Add(hClientSocket);

			// 새로 생성된 클라이언트 소켓에 대해서도 이벤트를 감지하도록 WSAAsyncSelect 설정
			WSAAsyncSelect(hClientSocket, m_hWnd, WM_SOCKET, FD_READ | FD_CLOSE);
			break;
		}

		// 데이터 수신(클라이언트 소켓에서만 발생)
		case FD_READ:
		{
			char szBuffer[1024];
			int nReceived = recv(hSocket, szBuffer, sizeof(szBuffer) - 1, 0);

			if (nReceived == SOCKET_ERROR)
			{
				break;
			}
			szBuffer[nReceived] = '\0';

			CString strReceived(szBuffer);
			strReceived.Trim();
			m_logListBox.AddString(_T("수신 : ") + strReceived);

			if (strReceived.CompareNoCase(_T("information")) == 0)
			{
				char szResponse[] = "서버입니다.";
				send(hSocket, szResponse, strlen(szResponse), 0);

				m_logListBox.AddString(_T("송신 ( to ") + strReceived + _T(") : 서버입니다."));
			}
			else if (strReceived.CompareNoCase(_T("command")) == 0)
			{
				char szResponse[] = "명령어는 준비 중입니다.";
				send(hSocket, szResponse, strlen(szResponse), 0);

				m_logListBox.AddString(_T("송신 ( to ") + strReceived + _T(") : 명령어는 준비 중입니다."));
			}
			else
			{
				// [브로드캐스트] 접속된 모든 클라이언트에게 메시지 전송
				for (int i = 0; i < m_ClientSocketArray.GetCount(); i++)
				{
					SOCKET hClient = m_ClientSocketArray.GetAt(i);
					send(hClient, szBuffer, nReceived, 0);
				}
			}
			
			break;
		}

		// 클라이언트 접속 종료
		case FD_CLOSE:
		{
			m_logListBox.AddString(_T("클라이언트 접속이 종료되었습니다"));
			closesocket(hSocket);

			// 클라이언트 배열에서 제거
			for (int i = 0; i < m_ClientSocketArray.GetCount(); i++)
			{
				if (m_ClientSocketArray.GetAt(i) == hSocket)
				{
					m_ClientSocketArray.RemoveAt(i);
					break;
				}
			}
			break;
		}
	}
	return 0;
}



void CChatServerDlg::OnDestroy()
{
	CDialogEx::OnDestroy();

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	//모든 클라이언트 소켓 닫기
	for (int i = 0; i < m_ClientSocketArray.GetCount(); i++)
	{
		closesocket(m_ClientSocketArray.GetAt(i));
	}
	m_ClientSocketArray.RemoveAll();

	// 리스닝 소켓 닫기
	if (m_hListenSocket != INVALID_SOCKET)
	{
		closesocket(m_hListenSocket);
	}
	// Winsock 종료
	WSACleanup();
}

void CChatServerDlg::OnBnClickedButtonSend()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString strMsg;
	m_editMsg.GetWindowText(strMsg);

	if (strMsg.IsEmpty())
	{
		AfxMessageBox(_T("메시지를 입력하세요."));
		return;
	}
	CString strSendMsg;
	strSendMsg.Format(_T("[서버] %s"), strMsg);

#ifdef _UNICODE
	int nLen = WideCharToMultiByte(CP_ACP, 0, strSendMsg, -1, NULL, 0, NULL, NULL);
	if (nLen == 0)
	{
		m_logListBox.AddString(_T("오류: 문자열 변환 실패"));
		return;
	}
	CStringA strSendMsgA;
	char* szSendMsg = strSendMsgA.GetBuffer(nLen);

	WideCharToMultiByte(CP_ACP, 0, strSendMsg, -1, szSendMsg, nLen, NULL, NULL);
	strSendMsgA.ReleaseBuffer();

	int nSendLen = strSendMsgA.GetLength();
	
	
#else
	CStringA strSendMsgA = strSendMsg;
	const char* szSendMsg = strSendMsgA;
	int nSendLen = strSendMsgA.GetLength();

#endif

	if (m_ClientSocketArray.GetCount() == 0)
	{
		m_logListBox.AddString(_T("전송 실패 : 접속된 클라이언트가 없습니다."));
		return;
	}
	for (int i = 0; i < m_ClientSocketArray.GetCount(); i++)
	{
		SOCKET hClient = m_ClientSocketArray.GetAt(i);
		send(hClient, szSendMsg, nSendLen, 0);
	}

	m_logListBox.AddString(_T("[서버] ") + strMsg);
	m_editMsg.SetWindowText(_T(""));

}
