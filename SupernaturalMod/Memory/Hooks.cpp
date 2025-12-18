#include "Hooks.hpp"
#include <algorithm>
#include <unordered_map>
#include <d3d11.h>
#include <d3dcompiler.h>
#include <dxgi.h>
#include <intrin.h>
#include <memory>
#include "Memory.h"
#include "../Utils/importer.h"
#include "../Utils/Utils.h"
#include "../Utils/event_dispatcher.hpp"
#include "../Features/Render/Render.hpp"
#include "../Features/FeatureManager.hpp"
#include <IL2CPP_Resolver/IL2CPP_Resolver.hpp>
#include "../Features/Events/UpdataEvent.h"

Hooks g_Hooks;
void Hooks::Init(){
    MH_Initialize();
    LOGF(INFO, "Setting up Hooks..."); {
        if (LI_FN(GetModuleHandleA)(_("opengl32.dll"))) {
            auto oSwapBuffers = Utils::GetModuleptr<uintptr_t>(_("opengl32.dll"), _("wglSwapBuffers"));
            LOG(DEBUG) << "oSwapBuffers :" << oSwapBuffers;

            if (oSwapBuffers == 0x0)
                LOG(INFO) << "oWGLSwapBuffers  signature not working!!!";
            else {
                g_Hooks.wglSwapBuffers= std::make_unique<FuncHook>(oSwapBuffers, Hooks::hkSwapBuffers);
            }
        }
        {//IL2CPP Hooks
          /*  LOGF(INFO, "IL2CPP Hooks.");
            void* m_pMethod = IL2CPP::Class::Utils::GetMethodPointer("UnityEngine.Camera", "GetAllCameras");
            g_Hooks.GetAllCameras = std::make_unique<FuncHook>(m_pMethod, Hooks::hkGetAllCameras);*/
        }
    }
    LOGF(INFO, "Hooks setup completed");
}

void Hooks::Enable()
{
	LOGF(INFO,"Hooks enabled");
	MH_EnableHook(MH_ALL_HOOKS);
}

void Hooks::Restore()
{
	MH_DisableHook(MH_ALL_HOOKS);
	Sleep(10);
}
BOOL _stdcall Hooks::hkSwapBuffers(HDC hDc){
    auto func = g_Hooks.wglSwapBuffers->GetStdcall<BOOL,HDC>();
    Render::Opengl::Render::init(hDc);
    return func(hDc);
}


void Hooks::UpdateFunction(){
    Unity::il2cppArray<Unity::CGameObject*>* m_pGameObjects = Unity::Object::FindObjectsOfType<Unity::CGameObject>("UnityEngine.GameObject");
    if (!m_pGameObjects) {
        return;
    }
    //std::unordered_map<uint64_t, std::string> tempMap;
    for (uintptr_t u = 0U; u < m_pGameObjects->m_uMaxLength; ++u) {
        Unity::CGameObject* m_pGameObject = m_pGameObjects->At(u);
        if (!m_pGameObject || !m_pGameObject->GetActive()) continue;
        //std::string objName = m_pGameObject->GetName()->ToString();
        //uint64_t objAddr = reinterpret_cast<uint64_t>(m_pGameObject);
        //tempMap[objAddr] = objName;
		auto holder = nes::make_holder<UpdataEvent>(m_pGameObject);
		gFeatureManager->mDispatcher->trigger(holder);
    }
    static bool init = false;
    if (!init) {
        for (uintptr_t u = 0U; u < m_pGameObjects->m_uMaxLength; ++u) {
            Unity::CGameObject* m_pGameObject = m_pGameObjects->At(u);
            if (!m_pGameObject || !m_pGameObject->GetActive()) continue;
            auto allComponents = Unity::Helper::GetComponentClass(m_pGameObject);
            for (auto& Components : allComponents) {
                LOGF(INFO, "{}->{:x}({})->{:x} : {}.{}"
                    ,m_pGameObject->GetName()->ToString().c_str()
                    ,(uint64_t)m_pGameObject
                    , Components.name.c_str()
                    , (uint64_t)Components.component
                    , Components.namespaceName.c_str()
                    , Components.className.c_str());
            }
        }
        init = true;
    }


    //std::unique_lock<std::shared_mutex> lock(Game.gGameObjectAddrMapMutex);
    //Game.gGameObjectAddrMap.swap(tempMap);
}