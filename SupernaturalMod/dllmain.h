#pragma once
#include <string>

#include "Memory/importer.h"
#include "Utils/Json.hpp"
#include "Utils/xorstr.h"
#include "Utils/easylogging++.h"
#include "MinHook.h"
#include "Memory/Hooks.hpp"
//#include "Memory/Poly_Hooks.h"
#include "../Utils/Utils.h"
#include "Memory/GameData.h"
#include "Memory/Memory.h"
#include "../Features/FeatureManager.hpp"
#include <IL2CPP_Resolver/IL2CPP_Resolver.hpp>

//#ifdef _DEBUG
////#pragma comment(lib,"lib\\debug\\PolyHook_2.lib") 
//#pragma comment(lib,"lib\\debug\\Zydis.lib")
//#pragma comment(lib,"lib\\debug\\asmjit.lib")
//#pragma comment(lib,"lib\\debug\\asmtk.lib")
//#else
////#pragma comment(lib,"lib\\PolyHook_2.lib")
//#pragma comment(lib,"lib\\Zydis.lib")
//#pragma comment(lib,"lib\\asmjit.lib")
//#pragma comment(lib,"lib\\asmtk.lib")
//#endif

#pragma comment(lib,"lib\\MinHook.x64.lib")
