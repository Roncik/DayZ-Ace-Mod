#pragma once
#include "auth.hpp"
#include "skStr.h"

__forceinline void ChangeTitle()
{
	srand(time(0)); //Helps the rand() function out so it won't produce the same number every time.

	std::string title = ""; //Declare our title string
	for (int i = 0; i <= rand() % 40 + 6; i++)
	{
		title += (char)(rand() % 92);
	}
	SetConsoleTitleA(title.c_str()); //Set our console title to our string, use .c_str() to turn it into a LPCSTR.
}

__forceinline std::string randomstring()
{
	srand(time(0)); //Helps the rand() function out so it won't produce the same number every time.

	std::string title = ""; //Declare our title string
	for (int i = 0; i <= rand() % 40 + 6; i++)
	{
		title += (char)(rand() % 92);
	}
	return title;
}

std::string tm_to_readable_time(tm ctx);
static std::time_t string_to_timet(std::string timestamp);
static std::tm timet_to_tm(time_t timestamp);

using namespace KeyAuth;

std::string name = (std::string)skCrypt("dayz");
std::string ownerid = (std::string)skCrypt("HuOIhiYRSD");
std::string secret = (std::string)skCrypt("1e2f9b1b9a42569c628dbed4af5967351b2c818fa07d287696c745247676baad");
std::string version = (std::string)skCrypt("2.0");
std::string url = "https://keyauth.win/api/1.2/";
std::string key = "";
std::string key2 = "";

api KeyAuthApp(name, ownerid, secret, version, url);




std::string tm_to_readable_time(tm ctx) {
	char buffer[80];

	strftime(buffer, sizeof(buffer), "%a %m/%d/%y %H:%M:%S %Z", &ctx);

	return std::string(buffer);
}

static std::time_t string_to_timet(std::string timestamp) {
	auto cv = strtol(timestamp.c_str(), NULL, 10); // long

	return (time_t)cv;
}

static std::tm timet_to_tm(time_t timestamp) {
	std::tm context;

	localtime_s(&context, &timestamp);

	return context;
}

bool validation()
{
	AllocConsole();

	freopen(skCrypt("CON"), skCrypt("w"), stdout);
	freopen(skCrypt("CON"), skCrypt("r"), stdin);
	freopen(skCrypt("CON"), skCrypt("w"), stderr);
	std::string consoletitle = randomstring();
	SetConsoleTitleA((char*)consoletitle.c_str());
	while (!val.consolewindow)
		val.consolewindow = FindWindow(NULL, (char*)consoletitle.c_str());

	KeyAuthApp.init();
	Sleep(500);

	if (KeyAuthApp.data.message == (std::string)skCrypt("Version outdated"))
	{
		int msg = MessageBoxA(NULL, skCrypt("Loader is outdated!"), skCrypt("Loader outdated"), MB_OK);
		exit(1);
	}

	if (key2 == "")
	{
		std::cout << skCrypt("Please Enter Your Key: ");
		std::cin >> key2;
	}
	KeyAuthApp.license(key2);
	//KeyAuthApp.data.success = true;
	if (!KeyAuthApp.data.success)
	{
		key = key2;
		std::cout << skCrypt("\nInvalid key or hardware changed!");
		Sleep(1500);
		exit(0);
	}
	key = key2;


	std::string timemsg = tm_to_readable_time(timet_to_tm(string_to_timet(KeyAuthApp.data.expiry)));
	/*std::cout << skCrypt("\nLogin Success");
	std::cout << skCrypt("\nSubscription expires: ") << tm_to_readable_time(timet_to_tm(string_to_timet(KeyAuthApp.data.expiry)));
	std::cout << skCrypt("\nThis window will close in ");*/
	system("cls");
	system("Color 02");
	std::cout << skCrypt("Login Success");
	std::cout << skCrypt("\nSubscription expires: ") << timemsg;
	std::cout << skCrypt("\nThis window will close in ");
	for (int t = 5; t > 0; t--)
	{
		std::cout << to_string(t);
		Sleep(250);
		std::cout << ".";
		Sleep(250);
		std::cout << ".";
		Sleep(250);
		std::cout << ".";
		Sleep(250);
	}
	FreeConsole();
	//Sleep(5000);
	PostMessage(val.consolewindow, WM_CLOSE, 0, 0);
	ChangeTitle();

	return true;
}

struct namestruct
{
	char name[100];
};

inline bool GetPboNameStringOwnProcess_readpmmem(uintptr_t address, std::string& out)
{
	namestruct namech;
	ReadProcessMemory(GetCurrentProcess(), (LPCVOID)address, &namech, sizeof(namestruct), NULL);
	std::string string;
	for (int i = 0; i <= 99; i++)
	{
		if (namech.name[i] != '\0')
		{
			string += namech.name[i];
		}
		else
			break;
	}
	out = string;
	return true;
}

__forceinline std::string get_string(int index) {
	std::string value = "";

	switch (index) {
	case 0: value = skCrypt("x64dbg"); break;
	case 1: value = skCrypt("IDA: Quick start"); break;
	case 2: value = skCrypt("IDA -"); break;
	case 3: value = skCrypt("Scylla"); break;
	case 4: value = skCrypt("Cheat Engine"); break;
	case 5: value = skCrypt("Process Hacker"); break;
	case 6: value = skCrypt("dnSpy"); break;
	case 7: value = skCrypt("ghidra"); break;
	case 8: value = skCrypt("KsDumper"); break;
	case 9: value = skCrypt("dumper"); break;
	case 10: value = skCrypt("debugger"); break;
	case 11: value = skCrypt("HxD"); break;
	case 12: value = skCrypt("ReClass"); break;
	case 13: value = skCrypt("OllyDbg"); break;
	case 14: value = skCrypt("WdcWindow"); break;
	case 15: value = skCrypt("WinListerMain"); break;
	case 16: value = skCrypt("WinLister"); break;
	case 17: value = skCrypt("PROCHACKER"); break;
	case 18: value = skCrypt("dnspy"); break;
	case 19: value = skCrypt("Spy++"); break;
	case 20: value = skCrypt("PROCEXPLORER"); break;
	case 21: value = skCrypt("PROCMON_WINDOW_CLASS"); break;
	case 22: value = skCrypt("ODbg"); break;
	case 99: value = skCrypt("C:\\Windows\\System32\\drivers\\lsass.exe"); break;
	case 100: value = skCrypt("C:\\Windows\\System32\\drivers\\minjgw.exe"); break;
	case 143: value = skCrypt("win32u.dll"); break;
	case 144: value = skCrypt("ntdll"); break;
	case 145: value = skCrypt("NtQueryCompositionSurfaceStatistics"); break;
	case 146: value = skCrypt("1e2f9b1b9a42569c628dbed4af5967351b2c818fa07d287696c745247676baad"); break;
	case 147: value = skCrypt("HuOIhiYRSD"); break;
	case 148: value = skCrypt("https://keyauth.win/api/1.2/"); break;
	case 149: value = skCrypt("ntdll.dll"); break;
	case 150: value = skCrypt("NtRaiseHardError"); break;
	case 151: value = skCrypt("DbgUiRemoteBreakin"); break;
	case 152: value = skCrypt("kernel32.dll"); break;
	case 153: value = skCrypt("TerminateProcess"); break;
	case 154: value = skCrypt("DbgBreakPoint"); break;
	case 155: value = skCrypt("Session is not validated"); break;
	case 158: value = skCrypt("start https://acesoftwares.mysellix.io"); break;
	case 159: value = skCrypt("start https://discord.gg/issftw"); break;
	case 160: value = skCrypt("RtlGetVersion"); break;
	case 161:value = skCrypt("Version outdated"); break;
	case 162:value = skCrypt("Loader is outdated!Closing this window will redirect you to the newest loader"); break;
	case 163:value = skCrypt("Loader outdated"); break;
	case 164: value = skCrypt("start https://mega.nz/folder/e3BQDYJR#BVpQvgBJDw34t_rWkWTplA"); break;
	case 165: value = skCrypt("aces.exe"); break;
	case 166: value = skCrypt("DagorWClass"); break;
	}

	return value;
}

__forceinline void verifykeyauth_readpmmemory()
{
	std::string check;

	uintptr_t addy = (uintptr_t)&KeyAuthApp.secret;
	ReadProcessMemory(GetCurrentProcess(), (LPCVOID)(addy), &addy, sizeof(addy), NULL);
	GetPboNameStringOwnProcess_readpmmem(addy, check);
	if (check.find(get_string(146)) == std::string::npos)
	{
#ifdef DEBUG_MESSAGES 
		MessageBoxA(NULL, "Exit 4", "Exit 4", MB_OK);
#endif

		exit(12);
	}


	addy = (uintptr_t)&KeyAuthApp.ownerid;
	GetPboNameStringOwnProcess_readpmmem(addy, check);
	if (check.find(get_string(147)) == std::string::npos)
	{
#ifdef DEBUG_MESSAGES 
		MessageBoxA(NULL, "Exit 5", "Exit 5", MB_OK);
#endif

		exit(11);
	}

	addy = (uintptr_t)&KeyAuthApp.url;
	ReadProcessMemory(GetCurrentProcess(), (LPCVOID)(addy), &addy, sizeof(addy), NULL);
	GetPboNameStringOwnProcess_readpmmem(addy, check);
	if (check.find(get_string(148)) == std::string::npos)
	{
#ifdef DEBUG_MESSAGES 
		MessageBoxA(NULL, "Exit 6", "Exit 6", MB_OK);
#endif

		abort();
		exit(0x1000);
	}
}
