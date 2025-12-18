#pragma once
#include "../SDK/Player.h"
#include <shared_mutex>
//#include <concurrentqueue/concurrentqueue.h>

class GameData
{
public:
	
//	moodycamel::ConcurrentQueue<std::function<void()>> g_mainThreadQueue;

	HMODULE hModule;
	void* gameObject;
	void* CObject;
	void* CRigidbody;
	void* transform;
	uint64_t GameModuleAddr = 0x0;
	void Exit(std::string e) {
		LOGF(ERROR, "Error occurred: {}", e.c_str());
		FreeLibraryAndExitThread(hModule, 0);
	}

	/*std::unordered_map<uint64_t, std::string> gGameObjectAddrMap;
	std::shared_mutex gGameObjectAddrMapMutex;


	uint64_t GetGameObjectAddrByName(const std::string& name) {
		for (auto g : gGameObjectAddrMap) {
			if (g.second == name) {
				return g.first;
			}
		}
		return 0u;
	}
	void AddGameObject(uint64_t addr, const std::string& name) {
		std::unique_lock<std::shared_mutex> lock(gGameObjectAddrMapMutex);
		gGameObjectAddrMap[addr] = name;
	}

	void ClearGameObjectAddrMap() {
		std::unique_lock<std::shared_mutex> lock(gGameObjectAddrMapMutex);
		gGameObjectAddrMap.clear();
	}*/

};


extern GameData Game;