#include "ESP.hpp"
#include "../Memory/GameData.h"
#include <unordered_set>
#include <IL2CPP_Resolver/IL2CPP_Resolver.hpp>
#include <iostream>
#include <unordered_set>
#include <string>
#include <iostream>
#include <unordered_set>
#include <string>
#include <Imgui/imgui.h>


void ESP::UpData(UpdataEvent& event){

}
void ESP::onRenderEvent(RenderEvent& event) {
     Unity::il2cppArray<Unity::CGameObject*>* m_pGameObjects = Unity::Object::FindObjectsOfType<Unity::CGameObject>("UnityEngine.GameObject");
	 if (!m_pGameObjects) return;
     static Unity::CCamera* mainCamera = Unity::Camera::GetMain();
     if (!mainCamera) return;
     ImDrawList* drawList = ImGui::GetForegroundDrawList();
     ImVec2 screenSize = ImGui::GetMainViewport()->Size;

     for (int u = 0u; u < m_pGameObjects->m_uMaxLength; u++) {
		 auto m_pGameObject = m_pGameObjects->At(u);
		 std::string Name = m_pGameObject->GetName()->ToString();
         if (Name.find("DG_") == std::string::npos) continue;
         
         Unity::CTransform* Transform = m_pGameObject->GetTransform();
         if (!Transform) return;
         Unity::Vector3 worldPos = Transform->GetPosition();
         Unity::Vector3 screenPos;
         mainCamera->WorldToScreen(worldPos, screenPos, Unity::m_eCameraEye_Center);
         screenPos.y = screenSize.y - screenPos.y;
         if (screenPos.z < 0.1f
             || screenPos.x < 0 || screenPos.x > screenSize.x
             || screenPos.y < 0 || screenPos.y > screenSize.y) {
             continue;
         }
         drawList->AddText(
             ImVec2(screenPos.x, screenPos.y),
             IM_COL32(255, 0, 255, 255),
             Name.c_str());
     }
}
void ESP::onEnable() {

}
void ESP::onDisable() {

}