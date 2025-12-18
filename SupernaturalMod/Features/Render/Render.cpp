#include "Render.hpp"
#include <Imgui/imgui.h>
#include <Imgui/backends/imgui_impl_win32.h>
#include <Imgui/backends/imgui_impl_opengl3.h>
#include <ImGui/gl3w.h>
#include "../Utils/Utils.h"
#include "../Utils/Fonts.hpp"
#include "../FeatureManager.hpp"
#include "../Features/Events/RenderEvent.h"

#pragma comment(lib, "opengl32.lib")
#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "kernel32.lib")

extern LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
static WNDPROC oWndProcHandler = nullptr;
static HWND g_GameHWND = nullptr;

LRESULT __stdcall WndProc(const HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
	if (ImGui_ImplWin32_WndProcHandler(hWnd, uMsg, wParam, lParam)) {
		return 0;
	}
	return oWndProcHandler ? CallWindowProc(oWndProcHandler, hWnd, uMsg, wParam, lParam) : DefWindowProc(hWnd, uMsg, wParam, lParam);
}

void Render::Opengl::Render::init(HDC hdc) {
	static bool init = false;
	if (!init) {
		if (!hdc) { LOG(INFO) << "OpenGL failure: invalid HDC"; return; }
		g_GameHWND = WindowFromDC(hdc);
		if (!g_GameHWND) { LOG(INFO) << "OpenGL failure: invalid HWND"; return; }

		oWndProcHandler = (WNDPROC)SetWindowLongPtr(g_GameHWND, GWLP_WNDPROC, (LONG_PTR)WndProc);

		ImGui::CreateContext();
		ImGui_ImplWin32_Init(g_GameHWND);

		if (gl3wInit() != 0) { LOG(INFO) << "OpenGL failure: gl3w init failed"; return; }

		ImGuiIO& io = ImGui::GetIO();
		ImGui::GetIO().Fonts->Clear();
		ImGui::GetIO().Fonts->AddFontFromFileTTF("Font01.ttf", 18, nullptr, ImGui::GetIO().Fonts->GetGlyphRangesChineseFull());
			
		ImGuiStyle& style = ImGui::GetStyle();
		style.WindowRounding = 10;
		style.FrameRounding = 5;
		style.ScrollbarRounding = 5;

		ImGui_ImplOpenGL3_Init("#version 130");
		LOG(INFO) << "Using OpenGL renderer.";
		init = true;
	}

	if (ImGui::GetCurrentContext()) {
		ImGui_ImplOpenGL3_NewFrame();
		ImGui_ImplWin32_NewFrame();
		ImGui::NewFrame();

		auto holder = nes::make_holder<RenderEvent>();
		gFeatureManager->mDispatcher->trigger(holder);

		ImGui::EndFrame();
		ImGui::Render();

		ImDrawData* drawData = ImGui::GetDrawData();
		if (drawData) ImGui_ImplOpenGL3_RenderDrawData(drawData);
	}
}

void Render::Opengl::Render::disable()
{
	LOG(INFO) << "opengl disable.";
	if (ImGui::GetCurrentContext()) {
		ImGui_ImplOpenGL3_Shutdown();
		ImGui_ImplWin32_Shutdown();
		ImGui::DestroyContext();
	}
	if (oWndProcHandler && g_GameHWND) {
		SetWindowLongPtr(g_GameHWND, GWLP_WNDPROC, (LONG_PTR)oWndProcHandler);
		oWndProcHandler = NULL;
		g_GameHWND = NULL;
	}
	HDC hdc = GetDC(NULL);
	if (hdc) ReleaseDC(NULL, hdc);
}