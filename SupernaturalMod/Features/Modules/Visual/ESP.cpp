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

    //CzrPlayerNameUI
    return;
    const std::vector<std::string> validKeywords = {
    "DG_"/*,
    "DG_Treasurechests01_MD",
    "DG_PlayerView_MD",
    "DG_NPCPoint_MD"*/
    };
    std::string Name = event.GameObj->GetName()->ToString();
    bool isMatch = false;
    for (const std::string& kw : validKeywords) {
        if (Name.find(kw) != std::string::npos) {
            isMatch = true;
            break;
        }
    }

    if (!isMatch) return;
    static Unity::CCamera* mainCamera = Unity::Camera::GetMain();
    if (!mainCamera) return;
    Unity::CTransform* Transform = event.GameObj->GetTransform();
    if (!Transform) return;
    Unity::Vector3 worldPos = Transform->GetPosition();

    Unity::Vector3 screenPos;
    mainCamera->WorldToScreen(worldPos, screenPos, Unity::m_eCameraEye_Center);

}
void ESP::onRenderEvent(RenderEvent& event) {
    return;
  //  std::shared_lock<std::shared_mutex> lock(gGameObjectAddrMapMutex);
    if (gGameObject.empty()) return;
    ImDrawList* drawList = ImGui::GetForegroundDrawList();
    ImVec2 screenSize = ImGui::GetMainViewport()->Size;
    if (!drawList) return;

    for (const auto& pair : gGameObject) {
        Unity::Vector3 screenPos = pair.screenPos;
        screenPos.y = screenSize.y - screenPos.y;
        if (screenPos.z < 0.1f
            || screenPos.x < 0 || screenPos.x > screenSize.x
            || screenPos.y < 0 || screenPos.y > screenSize.y) {
            continue;
        }

        drawList->AddText(
            ImVec2(screenPos.x, screenPos.y),
            IM_COL32(255, 0, 255, 255),
            pair.Name.c_str()
        );
    }

  //  lock.unlock();
  //  std::unique_lock<std::shared_mutex> writeLock(gGameObjectAddrMapMutex);
    gGameObject.clear();
}
void ESP::onEnable() {

}
void ESP::onDisable() {

}