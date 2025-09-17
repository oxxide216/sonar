#include "winx/winx.h"
#include "glui/glui.h"

#define SCROLL_SPEED 10.0

typedef struct {
  WinxKeyCode key_code;
  bool        ctrl;
  GluiWStr    command;
} KeyBinding;

static KeyBinding key_bindings[] = {
  { WinxKeyCodeN, true, GLUI_WSTR(L"new") },
  { WinxKeyCodeO, true, GLUI_WSTR(L"open") },
  { WinxKeyCodeS, true, GLUI_WSTR(L"save") },
};
