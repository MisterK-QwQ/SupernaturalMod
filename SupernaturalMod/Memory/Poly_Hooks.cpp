#include "Poly_Hooks.h"
#include <algorithm>
#include <unordered_map>
#include <d3d11.h>
#include <d3dcompiler.h>
#include <dxgi.h>
#include <intrin.h>
#include "Memory.h"
#include "../Utils/importer.h"
#include "../Utils/Utils.h"
#include "../Utils/event_dispatcher.hpp"
#include "../Features/Render/Render.hpp"
#include "../Features/FeatureManager.hpp"
#include <IL2CPP_Resolver/IL2CPP_Resolver.hpp>
#include "../Features/Events/UpdataEvent.h"
HookManager Hook;
bool Poly_Hooks::init(){
    LOGF(INFO, "Setting up Hooks...");{
        if (LI_FN(GetModuleHandleA)(_("opengl32.dll"))) {
            auto oSwapBuffers = Utils::GetModuleptr<uintptr_t>(_("opengl32.dll"), _("wglSwapBuffers"));
            LOG(DEBUG) << "oSwapBuffers :" << oSwapBuffers;

            if (oSwapBuffers == 0x0)
                LOG(INFO) << "oWGLSwapBuffers  signature not working!!!";
            else {

                Hook.CreateDetour(_("wglSwapBuffers"), oSwapBuffers, reinterpret_cast<uint64_t>(hkSwapBuffers));
            }
        }
		{//IL2CPP Hooks
            LOGF(INFO, "IL2CPP Hooks.");

            void* m_pMethod = IL2CPP::Class::Utils::GetMethodPointer("UnityEngine.Camera", "GetAllCameras");
            Hook.CreateDetour(_("GetAllCameras"), (uint64_t)m_pMethod, reinterpret_cast<uint64_t>(hkGetAllCameras));

        }
    }
    LOGF(INFO, "Hooks setup completed");
    return true;
}

BOOL _stdcall Poly_Hooks::hkSwapBuffers(HDC hDc){
    Render::Opengl::Render::init(hDc);
    return PLH::FnCast(Hook.GetOriginal(_("wglSwapBuffers")), hkSwapBuffers)(hDc);
}

void __fastcall Poly_Hooks::hkGetAllCameras(void* rdx) {
    Unity::il2cppArray<Unity::CGameObject*>* m_pGameObjects =Unity::Object::FindObjectsOfType<Unity::CGameObject>("UnityEngine.GameObject");
    if (!m_pGameObjects) {
        return PLH::FnCast(Hook.GetOriginal(_("GetAllCameras")), hkGetAllCameras)(rdx);
    }
    Game.ClearGameObjectAddrMap();
    
    for (uintptr_t u = 0U; u < m_pGameObjects->m_uMaxLength; ++u) {
        Unity::CGameObject* m_pGameObject = m_pGameObjects->At(u);

        if (!m_pGameObject || !m_pGameObject->GetName()) continue;
        std::string objName = m_pGameObject->GetName()->ToString();
        uint64_t objAddr = reinterpret_cast<uint64_t>(m_pGameObject);
        Game.gGameObjectAddrMap[objAddr] = objName;

        auto holder = nes::make_holder<UpdataEvent>(m_pGameObject);
        gFeatureManager->mDispatcher->trigger(holder);
    }

    return PLH::FnCast(Hook.GetOriginal(_("GetAllCameras")), hkGetAllCameras)(rdx);
}