#pragma once
#include "../Setting.hpp"
#include "../Module.hpp"
#include "../../FeatureManager.hpp"
#include "../../Events/UpdataEvent.h"

class ESP : public ModuleBase<ESP> {
public:
	struct Espbuf {
		Unity::Vector3& Pos;
		Unity::Vector3& screenPos;
		std::string Name;
	};
	std::vector<Espbuf> gGameObject;

	ColorSetting TreasurechestsColor = ColorSetting("Treasurechests", "color",0,1,0,1);
	ColorSetting NPCColor = ColorSetting("NPC", "color",1,0,0,1);
	ColorSetting PlayerViewColor = ColorSetting("PlayerView", "color",0,1,0,1);
	
	ESP(): ModuleBase("ESP", "Render boxes around players and entities", ModuleCategory::Visual, 0, false) {
		gFeatureManager->mDispatcher->listen<RenderEvent, &ESP::onRenderEvent, nes::event_priority::LAST>(this);
		gFeatureManager->mDispatcher->listen<UpdataEvent, &ESP::UpData, nes::event_priority::LAST>(this);

		addSetting(&TreasurechestsColor);
		addSetting(&NPCColor);
		addSetting(&PlayerViewColor);

	}
	void UpData(UpdataEvent& event);
	void onRenderEvent(class RenderEvent& event);
	void onEnable() override;
	void onDisable() override;
};

