#pragma once
#include "Event.hpp"
#include <IL2CPP_Resolver/IL2CPP_Resolver.hpp>
class UpdataEvent : public CancelableEvent {
public:
	Unity::CGameObject* GameObj;
	explicit UpdataEvent(Unity::CGameObject* Obj) :GameObj(Obj){}

};