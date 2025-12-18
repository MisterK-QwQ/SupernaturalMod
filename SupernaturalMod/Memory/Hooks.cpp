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
    //std::function<void()> task;
    //while (Game.g_mainThreadQueue.try_dequeue(task)) {
    //    task();
    //}

    auto holder = nes::make_holder<UpdataEvent>();
    gFeatureManager->mDispatcher->trigger(holder);
    for (auto& mod : gFeatureManager->mModuleManager->getModules()) {
        if (mod->mEnabled) {
            mod->onEnable();
        }
        else {
            mod->onDisable();
        }
    }
}