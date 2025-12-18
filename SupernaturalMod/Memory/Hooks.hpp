#pragma once
#include <include/MinHook.h>
#include <Utils/Utils.h>
#include "GameData.h"


class VMTHook;
class FuncHook;

class Hooks
{
public:
	static void Init();
	static void Restore();
	static void Enable();

	static void UpdateFunction();
private:
	static BOOL _stdcall hkSwapBuffers(HDC hDc);

	static void __fastcall hkGetAllCameras(void* rdx);

	std::unique_ptr<FuncHook> wglSwapBuffers;
	std::unique_ptr<FuncHook> GetAllCameras;
};
extern Hooks g_Hooks;

class FuncHook {
public:
	void* funcPtr;
	void* funcReal;

	FuncHook(void* func, void* hooked) {
		funcPtr = func;

		MH_STATUS ret = MH_CreateHook(func, hooked, &funcReal);
		if (ret == MH_OK && (__int64)func > 10) {
		}
		else
			LOGF(INFO,"MH_CreateHook = {}", (int)ret);
	};

	FuncHook(uintptr_t func, void* hooked) {
		funcPtr = reinterpret_cast<void*>(func);

		MH_STATUS ret = MH_CreateHook(funcPtr, hooked, &funcReal);
		if (ret == MH_OK && (__int64)funcPtr > 10) {
		}
		else
			LOGF(INFO, "MH_CreateHook = {}",(int)ret);
	};

	void enableHook(bool enable = true) {
		if (funcPtr != nullptr) {
			int ret = enable ? MH_EnableHook(funcPtr) : MH_DisableHook(funcPtr);
			if (ret != MH_OK)
				LOGF(INFO, "MH_EnableHook = %i", (int)ret);
		}
		else
			LOGF(INFO, "enableHook() called with nullptr func!");
	}

	~FuncHook() {
		Restore();
	}

	void Restore() {
		if (funcPtr != nullptr)
			MH_DisableHook(funcPtr);
	}


	template <typename TRet, typename... TArgs>
	inline auto* GetStdcall() {
		using Fn = TRet(_stdcall*)(TArgs...);
		return reinterpret_cast<Fn>(funcReal);
	};

	template <typename TRet, typename... TArgs>
	inline auto* GetFastcall() {
		using Fn = TRet(__fastcall*)(TArgs...);
		return reinterpret_cast<Fn>(funcReal);
	};
};