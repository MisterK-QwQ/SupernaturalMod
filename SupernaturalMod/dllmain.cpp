#include "dllmain.h"
#include "Features/Events/UpdataEvent.h"

INITIALIZE_EASYLOGGINGPP
static std::streambuf* mConsoleOutBackup;
static FILE* mConsoleOut;
inline void OpenConsole() {
	if (AllocConsole()) {
		mConsoleOutBackup = std::cout.rdbuf();
		freopen_s(&mConsoleOut, "CONOUT$", "w", stdout);
		char nt[100];
		sprintf_s(nt, "日志[%s]-%lld-%d", "Console-Wind", GetTickCount64(), GetCurrentProcessId());
		SetConsoleTitleA(nt);
		Sleep(100);
		HWND find = FindWindowA(NULL, nt);
		if (find) {
			HMENU menu = GetSystemMenu(find, FALSE);
			if (menu) {
				if (RemoveMenu(menu, 0xF060, 0)) {
					sprintf_s(nt, "日志[%s]-%lld-%d-已屏蔽关闭按钮", "Console-Wind", GetTickCount64(), GetCurrentProcessId());
					SetConsoleTitleA(nt);
				}
			}
		}
	}
	std::wcout.imbue(std::locale("", LC_CTYPE));
}

inline void CloseConsole() {
	if (mConsoleOut) {
		fclose(mConsoleOut);
		mConsoleOut = nullptr;
	}
	if (mConsoleOutBackup) {
		std::cout.rdbuf(mConsoleOutBackup);
		mConsoleOutBackup = nullptr;
	}
	if (GetConsoleWindow()) {
		FreeConsole();
	}
}

DWORD WINAPI start(LPVOID lpParam){
	Game.hModule = (HMODULE)lpParam;
	OpenConsole();
	{ 
		//IL2CPP::Functions
		el::Configurations conf;
		conf.setToDefault();
		conf.set(el::Level::Info, el::ConfigurationType::Filename, "Loges.log");
		conf.set(el::Level::Warning, el::ConfigurationType::Filename, "Loges.log");
		conf.set(el::Level::Debug, el::ConfigurationType::Filename, "Loges.log");
		conf.set(el::Level::Error, el::ConfigurationType::Filename, "Loges.log");

		el::Loggers::reconfigureAllLoggers(conf);
	}
	LOG(INFO) << "Starting up...";
	
	if (!std::filesystem::exists("Font01.ttf")) {
		Utils::DownloadFile(_("https://cik07-cos.7moor-fs2.com/im/4d2c3f00-7d4c-11e5-af15-41bf63ae4ea0/76648f50f7ee975b/Font01.ttf"),
			_("Font01.ttf"));
		if (!std::filesystem::exists("PolyHook_2.dll")) {
			Utils::DownloadFile(_("https://cik07-cos.7moor-fs2.com/im/4d2c3f00-7d4c-11e5-af15-41bf63ae4ea0/0c549f2d631c7636/PolyHook_2.dll"),
				_("PolyHook_2.dll"));
		}


	}//ScriptableCullingParameters
	Game.GameModuleAddr = MemUtils::ModuleBase(_("preternatural.exe"));
	if (!Game.GameModuleAddr) Game.Exit(_("无法获取主句柄"));
	LOGF(DEBUG, "GameModuleAddr: {:x}", (uint64_t)Game.GameModuleAddr);

	uint64_t handleDll = MemUtils::ModuleBase("GameAssembly.dll");
	if (!handleDll)Game.Exit(_("无法获取GameAssembly.dll请尝试重启游戏."));
	LOGF(DEBUG, "handleDll: {:x}", (uint64_t)handleDll);

	IL2CPP::Initialize();

	gFeatureManager = std::make_shared<FeatureManager>();
	gFeatureManager->init();
	Hooks::Init();
	Hooks::Enable();

	IL2CPP::Callback::Initialize();
	IL2CPP::Callback::OnLateUpdate::Add(Hooks::UpdateFunction);

	return TRUE;
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD  ul_reason_for_call, LPVOID lpReserved)
{
	switch (ul_reason_for_call)
	{
	case DLL_PROCESS_ATTACH:
		DisableThreadLibraryCalls(hModule);
		CreateThread(NULL, NULL, (LPTHREAD_START_ROUTINE)start, hModule, NULL, NULL);
		break;
	case DLL_PROCESS_DETACH:
		gFeatureManager->shutdown();

		IL2CPP::Callback::Uninitialize();
		Hooks::Restore();
		LOGF(INFO, "Exit.");
		CloseConsole();
		break;
	}
	return TRUE;
}