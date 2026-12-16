// Entry point of the Windows GUI application (all games in one program).
#include "menu/MenuWindow.h"

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
    MenuWindow menu;
    if (!menu.open())
        return 1;
    menu.show();

    MSG msg;
    while (GetMessageA(&msg, nullptr, 0, 0) > 0)
    {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
    return static_cast<int>(msg.wParam);
}
