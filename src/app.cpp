#include "app.h"
#include <string.h>

struct Vertex { float x,y,z,rhw; DWORD color; };
#define FVF (D3DFVF_XYZRHW | D3DFVF_DIFFUSE)

void AppState::Initialize() {
    section_ = CONVERSATIONS; selectedProject_ = 0;
    keyboard_ = VirtualKeyboard();
    ProjectItem p; p.id="project-1"; p.name="Meu primeiro projeto"; projects_.push_back(p);
    NewConversation();
}
void AppState::MoveKeyboard(int dx,int dy) { keyboard_.Move(dx,dy); }
void AppState::SelectKeyboard() {
    char c = keyboard_.Select();
    if (c == '\b') Backspace();
    else if (c == '\n') SendLocal();
    else if (input_.size() < 400) input_ += c;
}
void AppState::Backspace() { if (!input_.empty()) input_.erase(input_.size()-1); }
void AppState::ToggleSection() { section_ = section_ == CONVERSATIONS ? PROJECTS : CONVERSATIONS; }
void AppState::NewConversation() {
    Conversation c; c.id="local"; c.title="Nova conversa"; conversations_.push_back(c);
    section_ = CONVERSATIONS;
}
void AppState::SendLocal() {
    if (input_.empty()) return;
    if (conversations_.empty()) NewConversation();
    Message u; u.role="user"; u.content=input_; conversations_.back().messages.push_back(u);
    Message a; a.role="assistant";
    a.content="Modo local: configure o backend para obter respostas reais.";
    conversations_.back().messages.push_back(a);
    conversations_.back().title=input_.substr(0,28);
    input_.clear();
}
void AppState::ClearInput() { input_.clear(); }

void AppState::DrawRect(LPDIRECT3DDEVICE9 d,float x,float y,float w,float h,DWORD color) {
    Vertex v[4] = {
      {x,y,0,1,color},{x+w,y,0,1,color},
      {x,y+h,0,1,color},{x+w,y+h,0,1,color}
    };
    d->SetVertexShader(NULL); d->SetPixelShader(NULL);
    d->SetFVF(FVF);
    d->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP,2,v,sizeof(Vertex));
}
void AppState::Render(LPDIRECT3DDEVICE9 d) {
    // Painéis-base 720p. Texto e ícones tipográficos serão ligados ao XFONT/XUI
    // da versão do XDK instalada; os painéis já separam sidebar, chat e teclado.
    DrawRect(d,0,0,1280,720,D3DCOLOR_XRGB(18,20,25));
    DrawRect(d,0,0,270,720,D3DCOLOR_XRGB(25,28,34));
    DrawRect(d,24,24,222,54,D3DCOLOR_XRGB(39,43,51));
    DrawRect(d,24,100,222,44,D3DCOLOR_XRGB(39,43,51));
    DrawRect(d,24,158,222,44,D3DCOLOR_XRGB(32,35,42));
    DrawRect(d,294,24,962,520,D3DCOLOR_XRGB(23,26,32));
    DrawRect(d,310,560,930,62,D3DCOLOR_XRGB(39,43,51));
    for (int i=0;i<40;i++) {
        int col=i%10,row=i/10;
        DWORD c = (i==keyboard_.Selected()) ? D3DCOLOR_XRGB(35,120,90) : D3DCOLOR_XRGB(48,53,62);
        DrawRect(d,310+col*92,635+row*19,84,15,c);
    }
}
