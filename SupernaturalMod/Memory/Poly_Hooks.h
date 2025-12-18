#pragma once
#include "HookManager.h"
#include "GameData.h"

extern HookManager Hook;

class Poly_Hooks
{
public:
    static bool init();

 private:        
     static BOOL _stdcall hkSwapBuffers(HDC hDc);
     static void __fastcall hkGetAllCameras(void* rdx);
};  