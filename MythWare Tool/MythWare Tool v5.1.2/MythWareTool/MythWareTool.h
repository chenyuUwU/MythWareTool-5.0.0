#pragma once

#include <QWidget>
#include <windows.h>

class MythWareTool  : public QWidget
{
	Q_OBJECT

public:
	MythWareTool(QWidget *parent=nullptr);
	~MythWareTool();

public slots:
	void quit_clicked();
	void goto_github_pushbutton_clicked();
	void process_stop_clicked();
	void process_resume_clicked();
	void killprocess_clicked();
	void re_process_clicked();
	void unlocked_clicked();
	void open_ini_profile_clicked();
	int MythWareToolMessageBox(const char msg_text[], const char title[], int btn, int icon_type);
	void injectDLL_clicked();
};

#ifndef _MWT_MSG_BOX
#define _MWT_MSG_BOX
#define mwtmsgbox MythWareToolMessageBox

#define BTN_YESNO       1
#define BTN_OK          2

#define ICON_QUESTION   3
#define ICON_ERROR      4
#define ICON_NULL       5
#define ICON_WARNING    6
#define ICON_MESSAGE    7
#endif

#ifndef _MWT_VER
#define _MWT_VER

#define MWT_VERSION "MythWare Tool v5.1.2"
#endif

#ifndef _LOAD_DLL
#define _LOAD_DLL

extern HINSTANCE Global_HINSTANCE;
typedef DWORD(*Global_ProcessControl)(LPCWSTR exename, DWORD controlmode);
typedef BOOL(*Global_InjectDLL)(LPCWSTR DLLdir, DWORD pid);
typedef DWORD(*Global_GetProcessInfo)(LPCWSTR exename, DWORD ShowProcInfo, LPCWSTR FullPath, LPDWORD lpPidOut);
typedef DWORD(*Global_UninstallDLL)(LPCWSTR dllname, DWORD pid);
extern Global_ProcessControl ProcessControl;
extern Global_InjectDLL InjectDLL;
extern Global_GetProcessInfo GetProcessInfo;
extern Global_UninstallDLL UninstallDLL;
#endif

#ifndef _INJECT_DLL
#define _INJECT_DLL

#define PROCESS_NOT_FOUND				0
#define INJECTDLL_SUCCESS				1

#define CREATE_SNAPSHOT_FAILED			2
#define GET_PROC_HANDLE_FAILED			3
#define CREATE_ADDRESS_FAILED			4
#define WRITE_PROC_MEM_FAILED			5
#endif

#ifndef _MWT_STYLE
#define _MWT_STYLE

#define SUSPEND_RELEASE_BUTTON_STYLE R"(QPushButton{background-color:#0092FF; border-radius:25px; color:white;} QPushButton:hover{background-color:#01BDFF;} QPushButton:pressed{background-color:#006BBA;})"
#define TERMATE_RESTART_BUTTON_STYLE R"(QPushButton{background-color:#0092FF; border-radius:15px; color:white;} QPushButton:hover{background-color:#01BDFF;} QPushButton:pressed{background-color:#006BBA;})"
#define MESSAGEBOX_BUTTON_STYLE R"(QPushButton{background-color:#0092FF; border-radius:15px; color:white;} QPushButton:hover{background-color:#01BDFF;} QPushButton:pressed{background-color:#006BBA;})"
#define MESSAGEBOX_BTN_NO_BUTTON_STYLE R"(QPushButton{background-color:#3767A1; border-radius:15px; color:white;} QPushButton:hover{background-color:#56A2FF;} QPushButton:pressed{background-color:#25466E;})"
#define INPUT_PATH_BUTTON_STYLE R"(QPushButton{background-color:#0092FF; border-radius:17px; color:white;} QPushButton:hover{background-color:#01BDFF;} QPushButton:pressed{background-color:#006BBA;})"
#define OPEN_INIPROFILE_BUTTON_STYLE R"(QPushButton{background-color:#0092FF; border-radius:12px; color:white;} QPushButton:hover{background-color:#01BDFF;} QPushButton:pressed{background-color:#006BBA;})"
#define TITLEBAR_STYLE R"(QLabel {background-color:#292929; color:white; border-top-left-radius:15px;border-top-right-radius:15px; padding-left:40px;})"
#define INJECTDLL_UNLOCKED_BUTTON_STYLE SUSPEND_RELEASE_BUTTON_STYLE
#endif

#ifndef _MWTFOLDERPATH
#define _MWTFOLDERPATH

extern std::wstring Global_MwtFolderPath;
extern std::wstring Global_ConfigFilePath;
extern std::wstring Global_PidFile;
extern std::wstring Global_PathFile;
#endif

#ifndef _MWT_UID
#define _MWT_UID

#define MWT_UID L"A7F3C9E2-5B41-4D88-9E6F-2C1A8B7D3F50"
#endif

#ifndef _TITLEBAR
#define _TITLEBAR

class TitleBar : public QWidget
{
	Q_OBJECT

public:
	explicit TitleBar(QWidget* parent = nullptr,int w = 322, const char title[]="MythWareTool");

protected:
	void mousePressEvent(QMouseEvent* event) override;
	void mouseMoveEvent(QMouseEvent* event) override;
	void mouseReleaseEvent(QMouseEvent* event) override;

private:
	QPoint m_dragPosition;
};

#endif