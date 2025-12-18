#pragma once

namespace Unity
{
    class CLight : public CGameObject
    {
    public:
        void SetRange(float v) {
            void* setRange = IL2CPP::ResolveCall("set_range");
            reinterpret_cast<void(UNITY_CALLING_CONVENTION)(void*, float)>(setRange)(this, v);
        }
        void SetIntensity(float v) {
            void* setRange = IL2CPP::ResolveCall("set_intensity");
            reinterpret_cast<void(UNITY_CALLING_CONVENTION)(void*, float)>(setRange)(this, v);
        }
    };
}
