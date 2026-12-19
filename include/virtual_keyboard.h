#pragma once
#include <string>
class VirtualKeyboard {
public:
    VirtualKeyboard();
    void Move(int dx, int dy);
    char Select();
    int Selected() const { return selected_; }
    int Count() const { return 40; }
    const char* KeyAt(int index) const;
private:
    int selected_;
};
