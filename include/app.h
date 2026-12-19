#pragma once
#include <xtl.h>
#include <d3d9.h>
#include <string>
#include <vector>
#include "models.h"
#include "virtual_keyboard.h"

class AppState {
public:
    void Initialize();
    void MoveKeyboard(int dx, int dy);
    void SelectKeyboard();
    void Backspace();
    void ToggleSection();
    void NewConversation();
    void SendLocal();
    void ClearInput();
    void Render(LPDIRECT3DDEVICE9 device);
private:
    enum Section { CONVERSATIONS, PROJECTS };
    Section section_;
    int selectedProject_;
    std::string input_;
    std::vector<Conversation> conversations_;
    std::vector<ProjectItem> projects_;
    VirtualKeyboard keyboard_;
    void DrawRect(LPDIRECT3DDEVICE9 d, float x, float y, float w, float h, DWORD color);
};
