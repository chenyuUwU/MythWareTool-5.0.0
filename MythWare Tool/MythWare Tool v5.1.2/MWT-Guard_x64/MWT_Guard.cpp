#include <windows.h>
#include <TlHelp32.h>
#include <fstream>
#include <string>
#include <shellapi.h>
#include <ShlObj.h>

DWORD WINAPI MWT_Guard(LPVOID lpParam)
{
	while (true)
	{
		DWORD Processid = NULL;
		std::wstring path;

		LPWSTR LocalAppData_Folder_path = NULL;
		SHGetKnownFolderPath(FOLDERID_LocalAppData, 0, NULL, &LocalAppData_Folder_path);
		std::wstring FolderName = L"\\MythWareTool";
		std::wstring Mwt_Folder_Path = LocalAppData_Folder_path + FolderName;
		CoTaskMemFree(LocalAppData_Folder_path);

		std::wstring PidFile = Mwt_Folder_Path + L"\\ProcessID.pid";
		std::wstring PathFile = Mwt_Folder_Path + L"\\exePath.path";

		std::ifstream pid;
		pid.open(PidFile);
		if (!pid.is_open())
		{
			MessageBox(NULL, L"读取pid文件失败", L"错误", MB_ICONERROR);
		}
		else
		{
			pid >> Processid;
			pid.close();
		}

		std::wifstream exepath;
		exepath.open(PathFile);
		if (!exepath.is_open())
		{
			MessageBox(NULL, L"读取路径文件失败", L"错误", MB_ICONERROR);
		}
		else
		{
			getline(exepath, path);
			exepath.close();
		}
		HANDLE openproc = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, NULL, Processid);
		DWORD exitcode;

		if (GetExitCodeProcess(openproc, &exitcode))
		{
			if (exitcode != STILL_ACTIVE)
			{
				CloseHandle(openproc);
				ShellExecute(NULL, L"open", path.c_str(), NULL, NULL, SW_SHOWNORMAL);
			}
		}
		Sleep(1000);
	}
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD reason, LPVOID)
{
	if (reason == DLL_PROCESS_ATTACH)
	{
		CreateThread(NULL, 0, MWT_Guard, NULL, 0, NULL);
	}
	return TRUE;
}