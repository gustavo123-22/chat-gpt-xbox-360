#include "virtual_keyboard.h"
static const char* KEYS[40] = {
 "1","2","3","4","5","6","7","8","9","0",
 "Q","W","E","R","T","Y","U","I","O","P",
 "A","S","D","F","G","H","J","K","L","-",
 "Z","X","C","V","B","N","M","SPACE","DEL","SEND"
};
VirtualKeyboard::VirtualKeyboard() : selected_(0) {}
void VirtualKeyboard::Move(int dx, int dy) {
    int col = selected_ % 10, row = selected_ / 10;
    col = (col + dx + 10) % 10; row = (row + dy + 4) % 4;
    selected_ = row * 10 + col;
}
const char* VirtualKeyboard::KeyAt(int i) const {
    return (i >= 0 && i < 40) ? KEYS[i] : "";
}
char VirtualKeyboard::Select() {
    const char* k = KeyAt(selected_);
    if (k[0] == 'S' && k[1] == 'P') return ' ';
    if (k[0] == 'D') return '\b';
    if (k[0] == 'S' && k[1] == 'E') return '\n';
    return k[0];
}
