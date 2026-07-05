#include "include.h"
#include "Menu.h"
#include "imgui/font.h"
#include "Console.h"
#include "starcool_hook/minhook/include/MinHook.h"
#include "STARCOOLSTUDIO/srcpy.h"
#include "STARCOOLSTUDIO/sync_entities.h"
#include "STARCOOLSTUDIO/sync_with_py.h"
#include "STARCOOLSTUDIO/Logger.h"

bool init = false;

extern LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

Present oPresent;
typedef HRESULT(__stdcall* ResizeBuffers)(IDXGISwapChain* pSwapChain, UINT BufferCount, UINT Width, UINT Height, DXGI_FORMAT NewFormat, UINT SwapChainFlags);
ResizeBuffers oResizeBuffers = NULL;

HWND window = NULL;
WNDPROC oWndProc = NULL;
ID3D11Device* pDevice = NULL;
ID3D11DeviceContext* pContext = NULL;
ID3D11RenderTargetView* mainRenderTargetView = NULL;

HRESULT __stdcall hkResizeBuffers(IDXGISwapChain* pSwapChain, UINT BufferCount, UINT Width, UINT Height, DXGI_FORMAT NewFormat, UINT SwapChainFlags)
{
	if (mainRenderTargetView) {
		if (pContext) pContext->OMSetRenderTargets(0, 0, 0);
		mainRenderTargetView->Release();
		mainRenderTargetView = NULL;
	}

	return oResizeBuffers(pSwapChain, BufferCount, Width, Height, NewFormat, SwapChainFlags);
}


typedef void* (__fastcall* tIMissMyWife)(const char* v0, int v1, void* v2, void* v3, void* v4);
tIMissMyWife oIMissMyWife = nullptr;

static int iLoaded = 0, iLoadAt = 2;

void* __fastcall hkIMissMyWife(const char* v0, int v1, void* v2, void* v3, void* v4) {
    static bool loaded = false;
    if (v1 == 257) {
        iLoaded++;
        if (iLoaded >= iLoadAt && !loaded) {
            loaded = true;
            oIMissMyWife(srcpy, 257, v2, v2, NULL);
        }
    }
    return oIMissMyWife(v0, v1, v2, v3, v4);
}

#define HOOKI(addr, hook, orig) if (MH_CreateHook((LPVOID)addr, &hook, reinterpret_cast<LPVOID*>(&orig)) == MH_OK) MH_EnableHook((LPVOID)addr);
// ------------------------------------------------

void InitImGui()
{
	ImGui::CreateContext();
	ImGuiIO& io = ImGui::GetIO();
	io.ConfigFlags = ImGuiConfigFlags_NoMouseCursorChange;

	io.Fonts->AddFontFromMemoryTTF(&inter, sizeof inter, 16 * dpi_scale, NULL, io.Fonts->GetGlyphRangesCyrillic());
	chinesefont = io.Fonts->AddFontFromFileTTF("c:/windows/fonts/simhei.ttf", 15.0f, NULL, io.Fonts->GetGlyphRangesChineseSimplifiedCommon());
	tab_text1 = io.Fonts->AddFontFromMemoryTTF(&inter, sizeof inter, 12 * dpi_scale, NULL, io.Fonts->GetGlyphRangesCyrillic());
	tab_text2 = io.Fonts->AddFontFromMemoryTTF(&inter, sizeof inter, 24 * dpi_scale, NULL, io.Fonts->GetGlyphRangesCyrillic());
	tab_text3 = io.Fonts->AddFontFromMemoryTTF(&inter, sizeof inter, 40 * dpi_scale, NULL, io.Fonts->GetGlyphRangesCyrillic());
	ico = io.Fonts->AddFontFromMemoryTTF(&icon, sizeof icon, 25 * dpi_scale, NULL, io.Fonts->GetGlyphRangesCyrillic());
	ico_2 = io.Fonts->AddFontFromMemoryTTF(&Menuicon, sizeof Menuicon, 20 * dpi_scale, NULL, io.Fonts->GetGlyphRangesCyrillic());
	ico_subtab = io.Fonts->AddFontFromMemoryTTF(&icon, sizeof icon, 35 * dpi_scale, NULL, io.Fonts->GetGlyphRangesCyrillic());
	ico_logo = io.Fonts->AddFontFromMemoryTTF(&icon, sizeof icon, 31 * dpi_scale, NULL, io.Fonts->GetGlyphRangesCyrillic());
	tab_textA = io.Fonts->AddFontFromMemoryTTF(&inter, sizeof inter, 19 * dpi_scale, NULL, io.Fonts->GetGlyphRangesCyrillic());
	ico_minimize = io.Fonts->AddFontFromMemoryTTF(&icon, sizeof icon, 27 * dpi_scale, NULL, io.Fonts->GetGlyphRangesCyrillic());

	ImGui_ImplWin32_Init(window);
	ImGui_ImplDX11_Init(pDevice, pContext);
}

LRESULT __stdcall WndProc(const HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
	// Hanya proses input jika menu tampil dan jendela adalah jendela aktif (mencegah freeze saat Alt-Tab)
	if (Menu::ShowMenu && GetForegroundWindow() == window) {
		if (ImGui_ImplWin32_WndProcHandler(hWnd, uMsg, wParam, lParam))
			return true;
	}

	return CallWindowProc(oWndProc, hWnd, uMsg, wParam, lParam);
}

HRESULT __stdcall hkPresent(IDXGISwapChain* pSwapChain, UINT SyncInterval, UINT Flags)
{
	if (Flags & DXGI_PRESENT_TEST)
		return oPresent(pSwapChain, SyncInterval, Flags);

	if (!mainRenderTargetView)
	{
		ID3D11Device* pTmpDevice = NULL;
		if (SUCCEEDED(pSwapChain->GetDevice(__uuidof(ID3D11Device), (void**)&pTmpDevice)))
		{
			pDevice = pTmpDevice;
			if (pContext) { pContext->Release(); pContext = NULL; }
			pDevice->GetImmediateContext(&pContext);

			DXGI_SWAP_CHAIN_DESC sd;
			pSwapChain->GetDesc(&sd);
			window = sd.OutputWindow;

			ID3D11Texture2D* pBackBuffer;
			if (SUCCEEDED(pSwapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), (LPVOID*)&pBackBuffer))) {
				pDevice->CreateRenderTargetView(pBackBuffer, NULL, &mainRenderTargetView);
				pBackBuffer->Release();
			}

			if (!oWndProc && window)
				oWndProc = (WNDPROC)SetWindowLongPtr(window, GWLP_WNDPROC, (LONG_PTR)WndProc);

			if (!init) {
				InitImGui();
				init = true;
			}

			pTmpDevice->Release();
		}
		else return oPresent(pSwapChain, SyncInterval, Flags);
	}

	// Re-check window handle if resolution/mode changed
	static HWND last_window = NULL;
	if (window != last_window) {
		last_window = window;
		// Update Win32 implementation with new window if necessary
		// ImGui_ImplWin32_Init(window); // Usually we don't need to re-init unless window really changed
	}


	if (window && IsIconic(window))
		return oPresent(pSwapChain, SyncInterval, Flags);

	if (GetAsyncKeyState(VK_INSERT) & 1)
		Menu::ShowMenu = !Menu::ShowMenu;

	ImGui_ImplDX11_NewFrame();
	ImGui_ImplWin32_NewFrame();
	ImGui::NewFrame();

	Menu::draw_esp();

	if (Menu::ShowMenu)
	{
		Menu::start();
	}

	ImGui::Render();

	
	if (mainRenderTargetView && pContext) {
		ID3D11RenderTargetView* oldRTV = NULL;
		ID3D11DepthStencilView* oldDSV = NULL;
		pContext->OMGetRenderTargets(1, &oldRTV, &oldDSV);

		pContext->OMSetRenderTargets(1, &mainRenderTargetView, NULL);
		ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());

		pContext->OMSetRenderTargets(1, &oldRTV, oldDSV);
		if (oldRTV) oldRTV->Release();
		if (oldDSV) oldDSV->Release();
	}

	return oPresent(pSwapChain, SyncInterval, Flags);
}

void create_directory_recursive(std::string path) {
	try {
		std::filesystem::create_directories(path);
	}
	catch (...) {}
}

DWORD WINAPI MainThread(LPVOID lpReserved)
{
    // Console::InitConsole();

	if (MH_Initialize() != MH_OK) {
		return FALSE;
	}

	uintptr_t libGame = (uintptr_t)GetModuleHandleA("BloodStrike.exe");
	if (libGame) {
		uintptr_t hookAddress = libGame + 0x2A68930;
		HOOKI(hookAddress, hkIMissMyWife, oIMissMyWife);
	}

	start_entity_reader();

	bool init_hook = false;
	do
	{
		create_directory_recursive("C:/" PACKAGE_NAME "/imgui");
		if (starcool::init(starcool::RenderType::D3D11) == starcool::Status::Success)
		{
			starcool::bind(8, (void**)&oPresent, hkPresent);
			starcool::bind(13, (void**)&oResizeBuffers, hkResizeBuffers);
			sync_with_py();
			init_hook = true;
		}
	} while (!init_hook);

	return TRUE;
}

BOOL APIENTRY DllMain( HMODULE hModule,
                       DWORD  dwReason,
                       LPVOID lpReserved
                     )
{
	switch (dwReason)
	{
	case DLL_PROCESS_ATTACH:
		DisableThreadLibraryCalls(hModule);
		CreateThread(nullptr, 0, MainThread, hModule, 0, nullptr);
		break;
	case DLL_PROCESS_DETACH:
		starcool::shutdown();
        Console::DestroyConsole();
		break;
	}
	return TRUE;
}
