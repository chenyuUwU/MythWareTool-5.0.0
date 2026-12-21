#include <QtWidgets>
#include "MythWareTool.h"
#include <Tlhelp32.h>
#include <fstream>
#include "WinHelperLib.h"
#include <ShlObj.h>
#include <shlwapi.h>
#pragma comment(lib,"shlwapi.lib")

HINSTANCE Global_HINSTANCE = NULL;
Global_ProcessControl ProcessControl = NULL;
Global_InjectDLL InjectDLL = NULL;
Global_GetProcessInfo GetProcessInfo = NULL;
Global_UninstallDLL UninstallDLL = NULL;

std::wstring Global_MwtFolderPath;
std::wstring Global_ConfigFilePath;
std::wstring Global_PidFile;
std::wstring Global_PathFile;

int main(int argc, char *argv[])
{
	
	QApplication mwt(argc, argv);

	MythWareTool window;
	window.setWindowTitle("MythWare Tool");
	window.setWindowIcon(QIcon(":icon\\jiyu_icon.png"));
	window.setWindowFlags(Qt::FramelessWindowHint);
	window.setAttribute(Qt::WA_TranslucentBackground);
	window.setFixedSize(322, 425);
	window.setObjectName("mwtwindow");
	window.setStyleSheet(R"(QWidget#mwtwindow {background-color: #1e1e1e; border-radius:15px;})");

	TitleBar* titlebar = new TitleBar(&window,322);

	HANDLE Check_MwtActivity = CreateMutex(NULL, FALSE, MWT_UID);
	if (GetLastError() == ERROR_ALREADY_EXISTS)
	{
		CloseHandle(Check_MwtActivity);
		MythWareTool msg;
		msg.mwtmsgbox("已有一个MythWareTool进程正在运行, 点击\"确定\"退出此进程", "警告", BTN_OK, ICON_WARNING);
		exit(0);
	}

	LPWSTR User_LocalAppData_Folder = NULL;
	SHGetKnownFolderPath(FOLDERID_LocalAppData, 0, NULL, &User_LocalAppData_Folder);
	std::wstring FolderName = L"\\MythWareTool";
	Global_MwtFolderPath = User_LocalAppData_Folder + FolderName;
	CoTaskMemFree(User_LocalAppData_Folder);
	CreateDirectory(Global_MwtFolderPath.c_str(), NULL);

	Global_ConfigFilePath = Global_MwtFolderPath + L"\\mwtconfig.ini";
	Global_PidFile = Global_MwtFolderPath + L"\\ProcessID.pid";
	Global_PathFile = Global_MwtFolderPath + L"\\exePath.path";

	Global_HINSTANCE = LoadLibrary(L"WinHelperLib_x64.dll");
	if (Global_HINSTANCE == NULL)
	{
		MythWareTool msg;
		msg.mwtmsgbox("由于\"WinHelperLib_x64.dll\"不存在，所以程序无法正常运行。重新安装可能解决此问题 ", "致命错误", BTN_OK, ICON_ERROR);
		exit(0);
	}
	ProcessControl = (Global_ProcessControl)GetProcAddress(Global_HINSTANCE, "ProcessControl");
	InjectDLL = (Global_InjectDLL)GetProcAddress(Global_HINSTANCE, "InjectDLL");
	GetProcessInfo = (Global_GetProcessInfo)GetProcAddress(Global_HINSTANCE, "GetProcessInfo");
	UninstallDLL = (Global_UninstallDLL)GetProcAddress(Global_HINSTANCE, "UninstallDLL");

	std::ifstream check_ini;
	check_ini.open(Global_ConfigFilePath);

	if (!check_ini.is_open())
	{
		QSettings ini(QString::fromStdWString(Global_ConfigFilePath), QSettings::IniFormat);
		ini.setValue("StudentMainpath/path", "C:\\Program Files (x86)\\Mythware\\极域电子教室软件 v4.0 2015 豪华版");
		ini.setValue("MythWareToolSettings/InjectDllEnable", "0");
	}
	check_ini.close();

	bool check_process = false;
	HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
	PROCESSENTRY32 processentry32;
	processentry32.dwSize = sizeof(PROCESSENTRY32);
	BOOL P32ret = Process32First(snap, &processentry32);
	while (P32ret)
	{
		if (wcscmp(processentry32.szExeFile, L"StudentMain.exe") == 0)
		{
			check_process = true;
		}
		P32ret = Process32Next(snap, &processentry32);
	}
	CloseHandle(snap);

	DWORD Processid = GetCurrentProcessId();
	std::ofstream pid;
	pid.open(Global_PidFile);
	pid << Processid;
	pid.close();

	wchar_t exePath[MAX_PATH];
	GetModuleFileName(NULL, exePath, MAX_PATH);
	std::wofstream path;
	path.open(Global_PathFile);
	path << exePath;
	path.close();

	QFile::copy("MwtInjectDLL_x64.dll", Global_MwtFolderPath + "\\MwtInjectDLL_x64.dll");

	MythWareTool msg;
	if (!check_process)
	{
		msg.mwtmsgbox("学生端主程序进程不存在 这可能导致部分功能无法使用", "警告", BTN_OK, ICON_WARNING);
	}

	window.show();
	return  mwt.exec();
}

TitleBar::TitleBar(QWidget* parent, int w, const char title[]) : QWidget(parent)
{
	QLabel* titleBar = new QLabel;
	titleBar->setText(QString(title));
	titleBar->setParent(this);
	titleBar->setFixedSize(w, 25);
	titleBar->setStyleSheet(TITLEBAR_STYLE);

	QLabel* icon = new QLabel;
	icon->setParent(this);
	icon->setPixmap(QPixmap(":/icon/jiyu_icon.png"));
	icon->setFixedSize(20, 20);
	icon->setScaledContents(true);
	icon->move(15, 3);

	QPushButton* minimize = new QPushButton;
	minimize->setParent(this);
	minimize->setIcon(QIcon(":/icon/minimize.png"));
	minimize->setFixedSize(15, 15);
	minimize->setIconSize(QSize(33, 33));
	minimize->setStyleSheet("border:none");
	minimize->move(w-30, 5);

	connect(minimize, &QPushButton::clicked, [this] {window()->showMinimized(); });
}

void TitleBar::mousePressEvent(QMouseEvent* event)
{
	if (event->button() == Qt::LeftButton)
	{
		m_dragPosition = event->globalPosition().toPoint() - window()->frameGeometry().topLeft();
		event->accept();
	}
}

void TitleBar::mouseMoveEvent(QMouseEvent* event)
{
	if (event->buttons() & Qt::LeftButton)
	{
		window()->move(event->globalPosition().toPoint() - m_dragPosition);
		event->accept();
	}
}

void TitleBar::mouseReleaseEvent(QMouseEvent* event)
{
	if (event->button() == Qt::LeftButton)
	{
		event->accept();
	}
}