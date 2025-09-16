#include "winx/winx.h"
#include "glui/glui.h"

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
