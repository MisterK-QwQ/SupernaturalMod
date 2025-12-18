#include "ClickGui.hpp"
#include <Imgui/imgui.h>
#include "../Memory/GameData.h"
#include "ESP.hpp"

void ClickGui::onEnable()
{
}

void ClickGui::onDisable()
{
}



void ClickGui::onRenderEvent(RenderEvent& event){
	ImGui::Begin("Supernatural Mod v1.0", nullptr,ImGuiWindowFlags_NoSavedSettings);
	float deltaTime = ImGui::GetIO().DeltaTime;
	auto drawList = ImGui::GetBackgroundDrawList();
	ImVec2 screen = ImGui::GetWindowPos();
	static std::vector<std::string> categories = ModuleCategoryNames;
	for (size_t i = 0; i < categories.size(); i++) {
		const auto& modsInCategory = gFeatureManager->mModuleManager->getModulesInCategory(i);
		for (const auto& mod : modsInCategory) {
			for (const auto& setting : mod->mSettings) {
				switch (setting->mType) {
					case SettingType::Bool: {
						BoolSetting* boolSetting = reinterpret_cast<BoolSetting*>(setting);
						ImGui::Checkbox(setting->mName.c_str(), &boolSetting->mValue);
						ImGui::SameLine();
						ImGui::TextDisabled("(?)");
						if (ImGui::IsItemHovered()) {
							ImGui::BeginTooltip();
							ImGui::PushTextWrapPos(ImGui::GetFontSize() * 35.0f);
							ImGui::TextUnformatted(setting->mDescription.c_str());
							ImGui::PopTextWrapPos();
							ImGui::EndTooltip();
						}
					}break;
					case SettingType::Number: {
						NumberSetting* numberSetting = reinterpret_cast<NumberSetting*>(setting);
						ImGui::SliderFloat(setting->mName.c_str(), &numberSetting->mValue, numberSetting->mMin, numberSetting->mMax);
						ImGui::SameLine();
						ImGui::TextDisabled("(?)");
						if (ImGui::IsItemHovered()) {
							ImGui::BeginTooltip();
							ImGui::PushTextWrapPos(ImGui::GetFontSize() * 35.0f);
							ImGui::TextUnformatted(setting->mDescription.c_str());
							ImGui::PopTextWrapPos();
							ImGui::EndTooltip();
						}
					}break;
					case SettingType::Enum: {
						/*EnumSetting* enumSetting = reinterpret_cast<EnumSetting*>(setting);
						std::vector<std::string> enumValues = enumSetting->mValues;
						int* iterator = &enumSetting->mValue;
						int numValues = static_cast<int>(enumValues.size());*/
					}break;
					case SettingType::Color: {
						ColorSetting* Colorstting = reinterpret_cast<ColorSetting*>(setting);
						ImGui::ColorEdit4(setting->mName.c_str(), Colorstting->mValue);
					
					}break;
				}
			}
		}
	}
	
	if (ImGui::Button("Exit.")) {
		Game.Exit("Exit");
	}
	ImGui::End();
}
