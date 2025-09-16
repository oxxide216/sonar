#include "winx/winx.h"
#include "winx/event.h"
#define SHL_STR_IMPLEMENTATION
#include "glui/glui.h"
#include "editor.h"

int main(void) {
  Winx winx = winx_init();
  WinxWindow window = winx_init_window(&winx, STR_LIT("Sonar"), 800, 600,
                                       WinxGraphicsModeOpenGL, NULL);
  glass_init();
  Glui glui = glui_init(&window, "fonts/JetBrainsMono-Regular.ttf");
  TextEditor editor = editor_init(&glui);

  bool is_running = true;
  while (is_running) {
    for (u32 i = 0; i < glui.events.len; ++i) {
      Action action = editor_process_event(&editor, glui.events.items + i);
      if (action == ActionQuit) {
        is_running = false;
        break;
      }
    }

    editor_render_ui(&editor, &glui);
    glui_next_frame(&glui);
    winx_draw(&window);
  }

  winx_destroy_window(&window);
  winx_cleanup(&winx);
  return 0;
}
