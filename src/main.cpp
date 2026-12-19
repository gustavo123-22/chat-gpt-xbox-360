#include "app.h"
#include <xtl.h>
#include <d3d9.h>

#pragma comment(lib, "d3d9.lib")

static LPDIRECT3D9 g_d3d = NULL;
static LPDIRECT3DDEVICE9 g_dev = NULL;
static AppState g_app;

static bool Pressed(WORD now, WORD old, WORD key) {
    return (now & key) && !(old & key);
}
static void InitD3D() {
    g_d3d = Direct3DCreate9(D3D_SDK_VERSION);
    if (!g_d3d) return;
    D3DPRESENT_PARAMETERS pp;
    ZeroMemory(&pp, sizeof(pp));
    pp.BackBufferWidth = 1280;
    pp.BackBufferHeight = 720;
    pp.BackBufferFormat = D3DFMT_X8R8G8B8;
    pp.BackBufferCount = 1;
    pp.SwapEffect = D3DSWAPEFFECT_DISCARD;
    pp.Windowed = FALSE;
    pp.PresentationInterval = D3DPRESENT_INTERVAL_ONE;
    g_d3d->CreateDevice(0, D3DDEVTYPE_HAL, NULL,
        D3DCREATE_HARDWARE_VERTEXPROCESSING, &pp, &g_dev);
}
static void HandleInput() {
    static WORD previous = 0;
    XINPUT_STATE s; ZeroMemory(&s, sizeof(s));
    if (XInputGetState(0, &s) != ERROR_SUCCESS) return;
    WORD b = s.Gamepad.wButtons;
    if (Pressed(b, previous, XINPUT_GAMEPAD_DPAD_UP)) g_app.MoveKeyboard(0,-1);
    if (Pressed(b, previous, XINPUT_GAMEPAD_DPAD_DOWN)) g_app.MoveKeyboard(0,1);
    if (Pressed(b, previous, XINPUT_GAMEPAD_DPAD_LEFT)) g_app.MoveKeyboard(-1,0);
    if (Pressed(b, previous, XINPUT_GAMEPAD_DPAD_RIGHT)) g_app.MoveKeyboard(1,0);
    if (Pressed(b, previous, XINPUT_GAMEPAD_A)) g_app.SelectKeyboard();
    if (Pressed(b, previous, XINPUT_GAMEPAD_B)) g_app.Backspace();
    if (Pressed(b, previous, XINPUT_GAMEPAD_X)) g_app.ToggleSection();
    if (Pressed(b, previous, XINPUT_GAMEPAD_Y)) g_app.NewConversation();
    if (Pressed(b, previous, XINPUT_GAMEPAD_START)) g_app.SendLocal();
    if (Pressed(b, previous, XINPUT_GAMEPAD_BACK)) g_app.ClearInput();
    previous = b;
}
static void Render() {
    if (!g_dev) return;
    g_dev->Clear(0, NULL, D3DCLEAR_TARGET, D3DCOLOR_XRGB(18,20,25), 1.0f, 0);
    if (SUCCEEDED(g_dev->BeginScene())) {
        g_app.Render(g_dev);
        g_dev->EndScene();
    }
    g_dev->Present(NULL,NULL,NULL,NULL);
}
int __cdecl main() {
    InitD3D();
    g_app.Initialize();
    for (;;) {
        HandleInput();
        Render();
        Sleep(16);
    }
    return 0;
}
