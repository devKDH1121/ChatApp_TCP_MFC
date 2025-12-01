
// ChatClientDlg.cpp: 구현 파일
//

#include "pch.h"
#include "framework.h"
#include "ChatClient.h"
#include "ChatClientDlg.h"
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


// CChatClientDlg 대화 상자



CChatClientDlg::CChatClientDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_CHATCLIENT_DIALOG, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CChatClientDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EDIT_CHAT, m_editChat);
	DDX_Control(pDX, IDC_EDIT_MSG, m_editMsg);
	DDX_Control(pDX, IDC_EDIT_IP, m_editIP);
}

BEGIN_MESSAGE_MAP(CChatClientDlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_MESSAGE(WM_SOCKET, &CChatClientDlg::OnSocket)
	ON_BN_CLICKED(IDC_BUTTON_CONNECT, &CChatClientDlg::OnBnClickedButtonConnect)
	ON_BN_CLICKED(IDC_BUTTON_SEND, &CChatClientDlg::OnBnClickedButtonSend)
	ON_WM_DESTROY()
	
END_MESSAGE_MAP()


// CChatClientDlg 메시지 처리기

BOOL CChatClientDlg::OnInitDialog()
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
	m_hSocket = INVALID_SOCKET;

	// 기본 IP 설정
	m_editIP.SetWindowText(_T("127.0.0.1"));

	return TRUE;  // 포커스를 컨트롤에 설정하지 않으면 TRUE를 반환합니다.
}

void CChatClientDlg::OnSysCommand(UINT nID, LPARAM lParam)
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

void CChatClientDlg::OnPaint()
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
HCURSOR CChatClientDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}

void CChatClientDlg::AppendTextToEdit(CString str)
{
	int nLength = m_editChat.GetWindowTextLength();
	m_editChat.SetSel(nLength, nLength); // 커서를 맨 뒤로
	m_editChat.ReplaceSel(str + _T("\r\n")); // 텍스트 추가 및 줄바꿈
}

void CChatClientDlg::OnBnClickedButtonConnect()
{
	if (m_hSocket != INVALID_SOCKET)
	{
		AppendTextToEdit(_T("이미 연결되어 있습니다"));
		return;
	}
	m_hSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	if (m_hSocket == INVALID_SOCKET)
	{
		AfxMessageBox(_T("소켓 생성 실패"));
		return;
	}

	if (WSAAsyncSelect(m_hSocket, m_hWnd, WM_SOCKET, FD_CONNECT | FD_READ | FD_CLOSE) == SOCKET_ERROR)
	{
		AfxMessageBox(_T("WSAAstncSelect 실패"));
		closesocket(m_hSocket);
		m_hSocket = INVALID_SOCKET;
		return;
	}

	CString strIP;
	m_editIP.GetWindowText(strIP);

	USES_CONVERSION;
	char* szServerIP = T2A(strIP);

	SOCKADDR_IN serverAddr;
	memset(&serverAddr, 0, sizeof(serverAddr));
	serverAddr.sin_family = AF_INET;
	serverAddr.sin_addr.s_addr = inet_addr(szServerIP);
	serverAddr.sin_port = htons(9000);

	if (connect(m_hSocket, (SOCKADDR*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR)
	{
		int nError = WSAGetLastError();
		if (nError != WSAEWOULDBLOCK)
		{
			AfxMessageBox(_T("접속 실패"));
			closesocket(m_hSocket);
			m_hSocket = INVALID_SOCKET;
			return;
		}
	}
	AppendTextToEdit(_T("서버에 접속을 시도합니다..."));
}

// 전송
void CChatClientDlg::OnBnClickedButtonSend()
{
	if (m_hSocket == INVALID_SOCKET)
	{
		AppendTextToEdit(_T("서버에 연결되어 있지 않습니다."));
		return;
	}

	CString strMsg;
	m_editMsg.GetWindowText(strMsg);
	if (strMsg.IsEmpty())
	{
		AfxMessageBox(_T("메시지를 입력하세요."));
		return;
	}

	USES_CONVERSION;
	char* szMsg = T2A(strMsg);

	send(m_hSocket, szMsg, strlen(szMsg), 0);

	m_editMsg.SetWindowText(_T("")); // 입력창 비우기

}

// 소켓 이벤트 처리 코드
LRESULT CChatClientDlg::OnSocket(WPARAM wParam, LPARAM lParam)
{
	SOCKET hSocket = (SOCKET)wParam;
	int nEvent = LOWORD(lParam);
	int nError = HIWORD(lParam);

	switch (nEvent)
	{
	case FD_CONNECT: // 접속 결과
		if (nError == 0)
		{
			AppendTextToEdit(_T("서버에 성공적으로 접속했습니다."));
			AppendTextToEdit(_T("command / information 명령어를 사용할 수 있습니다."));
		}
			
		
		else
		{
			AppendTextToEdit(_T("서버 접속에 실패했습니다."));
			closesocket(m_hSocket);
			m_hSocket = INVALID_SOCKET;
		}
		break;

	case FD_READ: // 데이터 수신
	{
		char szBuffer[1024];
		int nReceived = recv(hSocket, szBuffer, sizeof(szBuffer) - 1, 0);
		if (nReceived > 0)
		{
			szBuffer[nReceived] = '\0';
			CString strReceived(szBuffer);
			AppendTextToEdit(strReceived); // 채팅창에 표시
			
		}
		break;
	}

	case FD_CLOSE: // 서버와 연결 종료
		AppendTextToEdit(_T("서버와 연결이 끊어졌습니다."));
		closesocket(m_hSocket);
		m_hSocket = INVALID_SOCKET;
		break;
	}
	return 0;
}

// 윈도우 종료 시 정리 코드
void CChatClientDlg::OnDestroy()
{
	CDialogEx::OnDestroy();
	if (m_hSocket != INVALID_SOCKET)
	{
		closesocket(m_hSocket);
	}

	WSACleanup();
}

