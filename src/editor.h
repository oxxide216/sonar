#ifndef EDITOR_H
#define EDITOR_H

#include "glui/glui.h"

typedef struct {
  GluiTextEditor *glui_editor;
  GluiTextEditor *glui_command_input;
  bool            is_in_command_mode;
  GluiWStr        command_prompt;
  GluiWStr        context;
  char           *current_file_path;
  bool            is_ctrl_pressed;
  bool            is_uninitialized;
} TextEditor;

typedef enum {
  ActionNone = 0,
  ActionQuit,
} Action;

TextEditor editor_init(Glui *glui, char *file_path);
Action     editor_process_event(TextEditor *editor, WinxEvent *event);
void       editor_render_ui(TextEditor *editor, Glui *glui);

#endif // EDITOR_H
