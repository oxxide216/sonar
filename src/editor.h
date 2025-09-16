#ifndef EDITOR_H
#define EDITOR_H

#include "glui/glui.h"

typedef struct {
  GluiTextEditor *glui_editor;
  GluiTextEditor *glui_command_input;
  bool            is_in_command_mode;
  GluiWStr        command_prompt;
  GluiWStr        context;
  bool            is_ctrl_pressed;
  char           *current_file_path;;
} TextEditor;

typedef enum {
  ActionNone = 0,
  ActionQuit,
} Action;

TextEditor editor_init(Glui *glui);
Action     editor_process_event(TextEditor *editor, WinxEvent *event);
void       editor_render_ui(TextEditor *editor, Glui *glui);

#endif // EDITOR_H
