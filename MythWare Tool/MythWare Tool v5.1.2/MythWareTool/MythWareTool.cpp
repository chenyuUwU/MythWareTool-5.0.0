#include "MythWareTool.h"
#include <QtWidgets>
#include <QSettings>
#include <QFile>
#include <QDebug.h>
#include <Tlhelp32.h>
#include "WinHelperLib.h"
#include <shlwapi.h>
#include <string>
#include <ShlObj.h>
#include <KnownFolders.h>
#include <objbase.h>
#include <qtimer.h>
#include <vector>
#include <ShlObj.h>
#pragma comment(lib,"shlwapi.lib")

MythWareTool::MythWareTool(QWidget *parent)
	: QWidget(parent)
{
	QStackedWidget *sta = new QStackedWidget;
	sta->setFixedSize(322, 425);
	sta->setParent(this);
	sta->setObjectName("StackedWidget");
	sta->setStyleSheet(R"(QWidget#StackedWidget {background-color: #1e1e1e; border-radius:15px;})");

	QWidget *page1 = new QWidget;
	QWidget *page2 = new QWidget;
	QWidget *page3 = new QWidget;
	QWidget *settings = new QWidget;

	page1->setParent(sta);
	page2->setParent(sta);
	page3->setParent(sta);
	settings->setParent(sta);

	QPushButton *process_stop = new QPushButton; //挂起进程按钮
	process_stop->setParent(page1);
	process_stop->setFixedSize(120, 50);
	process_stop->move(145, 150);
	process_stop->setText("挂起进程");
	process_stop->setStyleSheet(SUSPEND_RELEASE_BUTTON_STYLE);

	QPushButton *process_resume = new QPushButton; //恢复进程按钮
	process_resume->setParent(page1);
	process_resume->setFixedSize(120, 50);
	process_resume->move(145, 230);
	process_resume->setText("恢复进程");
	process_resume->setStyleSheet(SUSPEND_RELEASE_BUTTON_STYLE);

	sta->addWidget(page1);
	sta->addWidget(page2);
	sta->addWidget(page3);
	sta->addWidget(settings);

	QFrame *vline = new QFrame;
	vline->setParent(this);
	vline->setFrameShape(QFrame::VLine);
	vline->setGeometry(75, 0, 10, 500);
	vline->setFrameShadow(QFrame::Sunken);

	QFrame *hline = new QFrame;
	hline->setParent(page1);
	hline->setFrameShape(QFrame::HLine);
	hline->setGeometry(80, 350, 300, 10);
	hline->setFrameShadow(QFrame::Sunken);

	QPushButton *goto_page1 = new QPushButton; //切换至第一页
	goto_page1->setIcon(QIcon(":icon\\1.png"));
	goto_page1->setFixedSize(55, 55);
	goto_page1->setIconSize(QSize(55, 55));
	goto_page1->setStyleSheet("border:none");
	goto_page1->move(10, 100);
	goto_page1->setParent(this);

	QPushButton *goto_page2 = new QPushButton; //切换至第二页
	goto_page2->setIcon(QIcon(":icon\\2.png"));
	goto_page2->setIconSize(QSize(55, 55));
	goto_page2->setStyleSheet("border:none");
	goto_page2->setFixedSize(55, 55);
	goto_page2->move(10, 180);
	goto_page2->setParent(this);

	QPushButton *goto_page3 = new QPushButton; //切换至第三页
	goto_page3->setIcon(QIcon(":icon\\3.png"));
	goto_page3->setIconSize(QSize(55, 55));
	goto_page3->setStyleSheet("border:none");
	goto_page3->setFixedSize(55, 55);
	goto_page3->move(10, 260);
	goto_page3->setParent(this);

	QPushButton *goto_settings = new QPushButton; //设置按钮
	goto_settings->setIcon(QIcon(":/icon/setting.png"));
	goto_settings->setIconSize(QSize(40, 40));
	goto_settings->setParent(page1);
	goto_settings->setStyleSheet("border:none");
	goto_settings->setFixedSize(55, 55);
	goto_settings->move(270, 300);

	QLabel *re_path = new QLabel;
	re_path->setText("重设学生端路径");
	re_path->setParent(settings);
	re_path->move(100, 100);
	re_path->setFont(QFont("微软雅黑", 15, QFont::Bold));
	re_path->setStyleSheet("color:white");

	QPushButton *input_path = new QPushButton;
	input_path->setParent(settings);
	input_path->setText("确定");
	input_path->setFixedSize(80, 35);
	input_path->move(220, 180);
	input_path->setStyleSheet(INPUT_PATH_BUTTON_STYLE);

	QPushButton *open_ini_profile = new QPushButton;
	open_ini_profile->setParent(settings);
	open_ini_profile->setText("打开mwtconfig.ini配置文件");
	open_ini_profile->setFixedSize(200, 25);
	open_ini_profile->move(100, 240);
	open_ini_profile->setStyleSheet(OPEN_INIPROFILE_BUTTON_STYLE);

	QLineEdit *path = new QLineEdit;
	path->setParent(settings);
	path->setPlaceholderText("例：C:\\Mythware\\极域电子教室");
	path->setFixedWidth(200);
	path->move(100, 150);

	QPushButton *quit = new QPushButton; //关闭按钮
	quit->setIcon(QIcon(":icon\\quit.png"));
	quit->setIconSize(QSize(50, 50));
	quit->setStyleSheet("border:none");
	quit->setFixedSize(60, 60);
	quit->move(10, 360);
	quit->setParent(this);

	QPushButton *killprocess = new QPushButton; //结束进程按钮
	killprocess->setParent(page1);
	killprocess->setFixedSize(80, 35);
	killprocess->move(150, 386);
	killprocess->setText("结束");
	killprocess->setStyleSheet(TERMATE_RESTART_BUTTON_STYLE);

	QPushButton *re_process = new QPushButton; //恢复进程按钮
	re_process->setParent(page1);
	re_process->setFixedSize(80, 35);
	re_process->move(240, 386);
	re_process->setText("恢复");
	re_process->setStyleSheet(TERMATE_RESTART_BUTTON_STYLE);

	QPushButton *unlocked = new QPushButton; //第二页的解锁屏幕广播最小化按钮
	unlocked->setParent(page2);
	unlocked->setFixedSize(100, 50);
	unlocked->move(150, 140);
	unlocked->setText("解锁");
	unlocked->setStyleSheet(INJECTDLL_UNLOCKED_BUTTON_STYLE);

	QLabel *text = new QLabel; //提示信息：挂起进程
	text->setText("挂起进程");
	text->move(160, 100);
	text->setParent(page1);
	text->setFont(QFont("微软雅黑", 16, QFont::Bold));
	text->setStyleSheet("color:white");

	QLabel *text2 = new QLabel;
	text2->setParent(page1);
	text2->move(120, 363);
	text2->setText("如果挂起进程没有反应请尝试:"); //提示信息：尝试使用结束进程的方法关掉极域电子教室
	text2->setFont(QFont("微软雅黑", 10));
	text2->setStyleSheet("color:white");

	QLabel *text3 = new QLabel;
	text3->setParent(page1);
	text3->move(90, 393);
	text3->setText("结束进程");
	text3->setFont(QFont("微软雅黑", 10, QFont::Bold));
	text3->setStyleSheet("color:white");

	QLabel *text4 = new QLabel;
	text4->setParent(page2);
	text4->setText("请在屏幕广播前解锁");
	text4->setFont(QFont("微软雅黑", 10, QFont::Bold));
	text4->setStyleSheet("color:red");
	text4->move(140, 110);

	QLabel *text5 = new QLabel;
	text5->setParent(page2);
	text5->setText("解锁屏幕广播最小化");
	text5->setFont(QFont("微软雅黑", 13, QFont::Bold));
	text5->move(123, 80);
	text5->setStyleSheet("color:white");

	QLabel *injectdll_text1 = new QLabel;
	injectdll_text1->setParent(page2);
	injectdll_text1->setText("注入DLL保护进程");
	injectdll_text1->setFont(QFont("微软雅黑", 13, QFont::Bold));
	injectdll_text1->move(130, 240);
	injectdll_text1->setStyleSheet("color:white");

	QLabel *injectdll_text2 = new QLabel;
	injectdll_text2->setParent(page2);
	injectdll_text2->setText("防止MythWareTool进程被意外终止");
	injectdll_text2->setFont(QFont("微软雅黑", 10,QFont::Bold));
	injectdll_text2->move(95, 270);
	injectdll_text2->setStyleSheet("color:red");

	QPushButton *injectdll = new QPushButton;
	injectdll->setParent(page2);
	injectdll->setFixedSize(100, 50);
	injectdll->move(150, 300);
	injectdll->setText("注入");
	injectdll->setStyleSheet(SUSPEND_RELEASE_BUTTON_STYLE);

	QLabel *info_page_icon = new QLabel;
	info_page_icon->setParent(page3);
	info_page_icon->setPixmap(QPixmap(":/icon/jiyu_icon.png"));
	info_page_icon->setScaledContents(true);
	info_page_icon->setFixedSize(150, 150);
	info_page_icon->move(130, 50);

	QLabel *info_page_text = new QLabel;
	info_page_text->setParent(page3);
	info_page_text->setText(MWT_VERSION);

	info_page_text->move(110, 220);
	info_page_text->setFont(QFont("微软雅黑", 13, QFont::Bold));
	info_page_text->setStyleSheet("color:white");

	QLabel *info_page_text2 = new QLabel;
	info_page_text2->setParent(page3);
	info_page_text2->setText("made by chenyuUwU");
	info_page_text2->setFont(QFont("微软雅黑", 11));
	info_page_text2->move(123, 250);
	info_page_text2->setStyleSheet("color:white");

	QPushButton *goto_github = new QPushButton;
	goto_github->setParent(page3);
	goto_github->setText("查看源码");
	goto_github->move(250, 395);
	goto_github->setFont(QFont("微软雅黑", 10));
	goto_github->setStyleSheet("border:none;color:white");

	connect(quit, &QPushButton::clicked, this, &MythWareTool::quit_clicked);
	connect(goto_page1, &QPushButton::clicked, [sta] {sta->setCurrentIndex(0); });
	connect(goto_page2, &QPushButton::clicked, [sta] {sta->setCurrentIndex(1); });
	connect(goto_page3, &QPushButton::clicked, [sta] {sta->setCurrentIndex(2); });
	connect(goto_settings, &QPushButton::clicked, [sta] {sta->setCurrentIndex(3); });
	connect(goto_github, &QPushButton::clicked, this, &MythWareTool::goto_github_pushbutton_clicked);
	connect(process_stop, &QPushButton::clicked, this, &MythWareTool::process_stop_clicked);
	connect(process_resume, &QPushButton::clicked, this, &MythWareTool::process_resume_clicked);
	connect(killprocess, &QPushButton::clicked, this, &MythWareTool::killprocess_clicked);
	connect(re_process, &QPushButton::clicked, this, &MythWareTool::re_process_clicked);
	connect(unlocked, &QPushButton::clicked, this, &MythWareTool::unlocked_clicked);
	connect(input_path, &QPushButton::clicked, [path] {QString path_in = path->text();
	QSettings ini(QString::fromStdWString(Global_ConfigFilePath), QSettings::IniFormat);
	ini.setValue("StudentMainpath/path", path_in); });
	connect(open_ini_profile, &QPushButton::clicked, this, &MythWareTool::open_ini_profile_clicked);
	connect(injectdll, &QPushButton::clicked, this, &MythWareTool::injectDLL_clicked);
}

MythWareTool::~MythWareTool()
{}

void MythWareTool::quit_clicked()
{
	this->close();
	int msgbox;
	msgbox = mwtmsgbox("确定要退出吗?", "退出", BTN_YESNO, ICON_QUESTION);
	if (msgbox == 1)
	{
		DWORD processid = NULL;
		GetProcessInfo(L"explorer.exe", NULL, NULL, &processid);
		UninstallDLL(L"MWT-Guard_x64.dll", processid);
		QSettings ini(QString::fromStdWString(Global_ConfigFilePath), QSettings::IniFormat);
		ini.setValue("MythWareToolSettings/InjectDllEnable", "0");
		QEventLoop loop;
		QTimer::singleShot(1000,&loop,&QEventLoop::quit);
		loop.exec();
		exit(0);
	}
	if (msgbox == 2)
	{
		this->show();
	}
}

void MythWareTool::goto_github_pushbutton_clicked()
{
	ShellExecute(NULL, L"open", L"https://github.com/chenyuUwU/MythWareTool-5.0.0", NULL, NULL, SW_SHOWNORMAL);
}

void MythWareTool::process_stop_clicked()
{
	DWORD return_check = NULL;
	ProcessControl(L"StudentMain.exe", WHL_RESUME_PROCESS);
	return_check = ProcessControl(L"StudentMain.exe", WHL_SUSPEND_PROCESS); //挂起进程
	if (return_check!=WHL_SUCCESS)
	{
		mwtmsgbox("挂起进程时遇到问题 进程可能没有被挂起", "错误", BTN_OK, ICON_ERROR);
	}
}

void MythWareTool::process_resume_clicked()
{
	DWORD return_check = NULL;
	return_check = ProcessControl(L"StudentMain.exe", WHL_RESUME_PROCESS); //恢复进程
	if (return_check!=WHL_SUCCESS)
	{
		mwtmsgbox("无法恢复被挂起的进程 该进程可能不存在", "错误", BTN_OK, ICON_ERROR);
	}
}

void MythWareTool::killprocess_clicked()
{
	DWORD return_check = NULL;
	return_check = ProcessControl(L"StudentMain.exe", WHL_TERMINATE_PROCESS);
	if (return_check!= WHL_SUCCESS)
	{
		mwtmsgbox("无法结束进程", "错误", BTN_OK, ICON_ERROR);
	}	
}

void MythWareTool::re_process_clicked()
{
	DWORD Check_Activity = GetProcessInfo(L"StudentMain.exe", NULL, NULL, NULL);
	if (Check_Activity != WHL_SUCCESS)
	{
		QSettings ini(QString::fromStdWString(Global_ConfigFilePath), QSettings::IniFormat);
		QString path = ini.value("StudentMainpath/path").toString();

		if (!QProcess::startDetached(path + "\\StudentMain.exe"))
		{
			mwtmsgbox("应用程序无法启动 原因: 路径无效 请重设学生端路径", "错误", BTN_OK, ICON_ERROR);
		}
	}
	else
	{
		mwtmsgbox("已有一个\"StudentMain.exe\"进程正在运行, 无法重复启动", "警告", BTN_OK, ICON_WARNING);
	}
}

void MythWareTool::unlocked_clicked() //解锁屏幕广播最小化
{
	std::wstring ExePath = Global_MwtFolderPath + L"\\MWT-InjectDLL_x86.exe";

	QFile::copy("MWT-InjectDLL_x86.exe", Global_MwtFolderPath + "\\MWT-InjectDLL_x86.exe");
	QFile::copy("HSS_x86.dll", Global_MwtFolderPath + "\\HSS_x86.dll");

	SHELLEXECUTEINFO shellexecute = {0};
	shellexecute.cbSize = sizeof(shellexecute);
	shellexecute.fMask = SEE_MASK_NOCLOSEPROCESS;
	shellexecute.lpVerb = L"open";
	shellexecute.lpFile = ExePath.c_str();
	shellexecute.nShow= SW_HIDE;
	BOOL Check_Exec = ShellExecuteEx(&shellexecute);

	if (Check_Exec)
	{
		
		WaitForSingleObject(shellexecute.hProcess, -1);
		DWORD exitcode = 0;
		GetExitCodeProcess(shellexecute.hProcess, &exitcode);
		std::vector<std::string> errcode = { "PROCESS_NOT_FOUND","INJECTDLL_SUCCESS","CREATE_SNAPSHOT_FAILED","GET_PROC_HANDLE_FAILED","CREATE_ADDRESS_FAILED","WRITE_PROC_MEM_FAILED" };
		if (exitcode != INJECTDLL_SUCCESS)
		{
			if (exitcode >= 0 && exitcode <= 5)
			{
				std::string err = "注入DLL时发生问题, ErrorCode: ";
				std::string msg = err + errcode.at(exitcode);
				mwtmsgbox(msg.c_str(), "错误", BTN_OK, ICON_ERROR);
			}
			else
			{
				mwtmsgbox("注入DLL时发生问题, 未知的错误", "未知错误", BTN_OK, ICON_ERROR);
			}
		}
		else
		{
			mwtmsgbox("注入器成功执行", "提示", BTN_OK, ICON_MESSAGE);
		}
	}
	else
	{
		mwtmsgbox("注入器不存在", "错误", BTN_OK, ICON_ERROR);
	}

	CloseHandle(shellexecute.hProcess);
}

void MythWareTool::open_ini_profile_clicked()
{
	ShellExecute(NULL, L"open", Global_ConfigFilePath.c_str(), NULL, NULL, SW_SHOW);
}

int MythWareTool::MythWareToolMessageBox(const char msg_text[], const char title[], int btn, int icon_type)
{
	QDialog *msg = new QDialog;
	//msg->setFixedSize(300, 150);
	//msg->setWindowTitle(QString(title));
	msg->setWindowIcon(QIcon(":/icon/jiyu_icon.png"));
	msg->setWindowFlags(Qt::FramelessWindowHint);
	msg->setAttribute(Qt::WA_TranslucentBackground);
	msg->setObjectName("mwtmessagebox");
	msg->setStyleSheet(R"(QWidget#mwtmessagebox {background-color: #1e1e1e; border-radius:15px;})");

	QPushButton *btn_yes = new QPushButton;
	QPushButton *btn_no = new QPushButton;
	QPushButton *btn_ok = new QPushButton;

	btn_yes->setStyleSheet(MESSAGEBOX_BUTTON_STYLE);
	btn_no->setStyleSheet(MESSAGEBOX_BTN_NO_BUTTON_STYLE);
	btn_ok->setStyleSheet(MESSAGEBOX_BUTTON_STYLE);

	QFrame* background = new QFrame;
	background->setParent(msg);
	background->setStyleSheet("background-color:#1e1e1e");

	QFrame *line = new QFrame;
	line->setParent(msg);
	line->setFrameShape(QFrame::NoFrame);
	line->setFrameShadow(QFrame::Plain);
	line->setStyleSheet("background-color:#303030; border-bottom-left-radius:15px; border-bottom-right-radius:15px;");

	int returned;

	if (btn == BTN_YESNO)
	{
		btn_yes->setParent(msg);
		btn_yes->setFixedSize(80, 30);
		//btn_yes->move(120, 105);
		btn_yes->setText("是");
		btn_no->setParent(msg);
		btn_no->setFixedSize(80, 30);
		//btn_no->move(220, 105);
		btn_no->setText("否");
		connect(btn_yes, &QPushButton::clicked, [msg,&returned] {returned = 1; msg->close(); });
		connect(btn_no, &QPushButton::clicked, [msg, &returned] {returned = 2; msg->close(); });
	}
	if (btn == BTN_OK)
	{
		btn_ok->setParent(msg);
		btn_ok->setFixedSize(80, 30);
		//btn_ok->move(220, 100);
		btn_ok->setText("确定");
		connect(btn_ok, &QPushButton::clicked, [msg, &returned] {returned = 3; msg->close(); });
	}

	if (icon_type == ICON_QUESTION)
	{
		QLabel *icon = new QLabel;
		icon->setParent(msg);
		icon->setPixmap(QPixmap(":/icon/question.png"));
		icon->setFixedSize(35, 35);
		icon->setScaledContents(true);
		icon->move(30, 58);
	}

	if (icon_type == ICON_ERROR)
	{
		QLabel *icon = new QLabel;
		icon->setParent(msg);
		icon->setPixmap(QPixmap(":/icon/error.png"));
		icon->setFixedSize(35, 35);
		icon->move(30, 58);
		icon->setScaledContents(true);
	}

	if (icon_type == ICON_WARNING)
	{
		QLabel *icon = new QLabel;
		icon->setParent(msg);
		icon->setPixmap(QPixmap(":/icon/warning.png"));
		icon->setFixedSize(35, 35);
		icon->move(30, 58);
		icon->setScaledContents(true);
	}

	if (icon_type == ICON_MESSAGE)
	{
		QLabel* icon = new QLabel;
		icon->setParent(msg);
		icon->setPixmap(QPixmap(":/icon/message.png"));
		icon->setFixedSize(35, 35);
		icon->move(30, 58);
		icon->setScaledContents(true);
	}

	QLabel *text = new QLabel;
	text->setText(QString(msg_text));
	text->setParent(msg);
	text->move(80, 65);
	text->setFont(QFont("微软雅黑", 10));
	text->setStyleSheet("color:white");

	QFontMetrics fm(text->font());
	int textw = fm.boundingRect(text->text()).width();

	if (textw <= 60)
	{
		textw += 50;
	}

	TitleBar* titlebar = new TitleBar(msg, textw + 150, title);
	msg->setFixedSize(textw + 150, 175);
	background->setGeometry(0, 20, textw + 150, 100);
	line->setGeometry(0, 120, textw + 150, 55);
	btn_ok->move(textw + 60, 130);
	btn_yes->move(textw - 25, 130);
	btn_no->move(textw + 70, 130);

	msg->exec();

	delete msg;
	return returned;
}

void MythWareTool::injectDLL_clicked()
{
	QSettings ini(QString::fromStdWString(Global_ConfigFilePath), QSettings::IniFormat);
	ini.setValue("MythWareToolSettings/InjectDllEnable", "1");
	QFile::copy("MWT-Guard_x64.dll", Global_MwtFolderPath + "\\MWT-Guard_x64.dll");

	mwtmsgbox("此功能目前为Demo版,可能会出现一些不可描述的bug", "实验性功能", BTN_OK, ICON_WARNING);

	DWORD processid = NULL;
	GetProcessInfo(L"explorer.exe", NULL, NULL, &processid);
	std::wstring dllpath = Global_MwtFolderPath + L"\\MWT-Guard_x64.dll";
	InjectDLL(dllpath.c_str(), processid);
}