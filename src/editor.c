#include "editor.h"
#include "glass/math.h"
#include "shl_log.h"
#include "io.h"
#include "config.h"

#define MAIN_TEXT_SIZE  36.0
#define CMD_TEXT_SIZE   32.0
#define CMD_LINE_SIZE   84.0
#define CMD_PROMPT_SIZE 50.0
#define MAIN_BG_COLOR   vec4(0.1, 0.1, 0.1, 0.8)
#define MAIN_FG_COLOR   vec4(0.5, 0.5, 0.7, 0.8)

#define DEFAULT_COMMAND_PROMPT GLUI_WSTR(L"Command: ")

TextEditor editor_init(Glui *glui, char *file_path) {
  TextEditor editor = {0};
  editor.command_prompt = DEFAULT_COMMAND_PROMPT;
  editor.current_file_path = file_path;
  editor.is_uninitialized = true;

  glui_get_style(glui, "root")->bg_color = (Vec4) {0};
  glui_get_style(glui, "main")->bg_color = MAIN_BG_COLOR;
  glui_get_style(glui, "editor")->bg_color = (Vec4) {0};
  glui_get_style(glui, "editor")->fg_color = MAIN_FG_COLOR;

  return editor;
}

static void editor_new(TextEditor *editor) {
  editor->glui_editor->lines.len = 0;
  DA_APPEND(editor->glui_editor->lines, (GluiTextEditorLine) {0});

  editor->glui_editor->row = 0;
  editor->glui_editor->col = 0;

  editor->current_file_path = NULL;
}

static void editor_open(TextEditor *editor, GluiWStr file_path) {
  StringBuilder file_path_sb = {0};
  for (u32 i = 0; i < file_path.len * sizeof(GluiWChar); ++i)
    if (((char *) file_path.ptr)[i])
      sb_push_char(&file_path_sb, ((char *) file_path.ptr)[i]);
  sb_push_char(&file_path_sb, '\0');

  editor->current_file_path = file_path_sb.buffer;

  Str text = read_file(editor->current_file_path);
  if (text.len == (u32) -1)
    return;

  editor->glui_editor->lines.len = 0;
  DA_APPEND(editor->glui_editor->lines, (GluiTextEditorLine) {0});
  GluiTextEditorLine *line = editor->glui_editor->lines.items;

  for (u32 i = 0; i < text.len; ++i) {
    if (text.ptr[i] == '\n') {
      DA_APPEND(editor->glui_editor->lines, (GluiTextEditorLine) {0});
      line = editor->glui_editor->lines.items +
             editor->glui_editor->lines.len - 1;
      continue;
    }

    DA_APPEND(*line, (GluiWChar) text.ptr[i]);
  }
}

static void editor_save(TextEditor *editor) {
  if (!editor->current_file_path)
    return;

  StringBuilder sb = {0};

  for (u32 i = 0; i < editor->glui_editor->lines.len; ++i) {
    GluiTextEditorLine *line = editor->glui_editor->lines.items + i;

    if (i > 0)
      sb_push_char(&sb, '\n');

    for (u32 j = 0; j < line->len * sizeof(u32); ++j)
      if (((char *) line->items)[j])
        sb_push_char(&sb, ((char *) line->items)[j]);
  }

  write_file(editor->current_file_path, sb_to_str(sb));

  free(sb.buffer);
}

static void editor_execute_command(TextEditor *editor, GluiWStr command) {
  if (editor->context.len == 0 && glui_wstr_eq(command, GLUI_WSTR(L"new"))) {
    editor_new(editor);
  } else if (editor->context.len == 0 && glui_wstr_eq(command, GLUI_WSTR(L"open"))) {
    editor->context = GLUI_WSTR(L"open");
    editor->command_prompt = GLUI_WSTR(L"File:");
    editor->is_in_command_mode = true;
  } else if (editor->context.len == 0 && glui_wstr_eq(command, GLUI_WSTR(L"save"))) {
    editor_save(editor);
  } else if (glui_wstr_eq(editor->context, GLUI_WSTR(L"open"))) {
    editor_open(editor, command);
    editor->context.len = 0;
    editor->command_prompt = DEFAULT_COMMAND_PROMPT;
  }
}

Action editor_process_event(TextEditor *editor, WinxEvent *event) {
   if (event->kind == WinxEventKindQuit) {
    return ActionQuit;
  } else if (event->kind == WinxEventKindResize) {
    glass_resize(event->as.resize.width, event->as.resize.height);
  } else if (event->kind == WinxEventKindKeyPress ||
             event->kind == WinxEventKindKeyHold) {
    WinxKeyCode key_code = event->as.key.key_code;

    if (key_code == WinxKeyCodeLeftControl) {
      editor->is_ctrl_pressed = true;
    } else if (key_code == WinxKeyCodeTab && editor->is_ctrl_pressed) {
      event->was_processed = true;

      editor->is_in_command_mode = !editor->is_in_command_mode;

      if (editor->glui_command_input) {
        editor->glui_command_input->lines.len = 0;
        DA_APPEND(editor->glui_command_input->lines, (GluiTextEditorLine) {0});

        editor->glui_command_input->row = 0;
        editor->glui_command_input->col = 0;
      }
    } else if (key_code == WinxKeyCodeEnter && editor->is_in_command_mode) {
      if (editor->glui_command_input) {
        event->was_processed = true;

        editor->is_in_command_mode = false;

        GluiWStr command = {
          editor->glui_command_input->lines.items[0].items,
          editor->glui_command_input->lines.items[0].len,
        };

        editor_execute_command(editor, command);

        editor->glui_command_input->lines.len = 0;
        DA_APPEND(editor->glui_command_input->lines, (GluiTextEditorLine) {0});

        editor->glui_command_input->row = 0;
        editor->glui_command_input->col = 0;
      }
    } else {
      for (u32 i = 0; i < ARRAY_LEN(key_bindings); ++i) {
        KeyBinding *key_binding = key_bindings + i;
        if (event->as.key.key_code == key_binding->key_code &&
            editor->is_ctrl_pressed == key_binding->ctrl) {
          event->was_processed = true;
          editor_execute_command(editor, key_binding->command);
          break;
        }
      }
    }
  } else if (event->kind == WinxEventKindKeyRelease) {
    if (event->as.key.key_code == WinxKeyCodeLeftControl)
      editor->is_ctrl_pressed = false;
  }

  return ActionNone;
}

void editor_render_ui(TextEditor *editor, Glui *glui) {
  glui_begin_list(glui, GluiListKindVertical, vec2(5.0, 5.0), "main");

  editor->glui_editor = glui_text_editor(glui, MAIN_TEXT_SIZE,
                                         vec2(0.0, SCROLL_SPEED), "editor");
  editor->glui_editor->is_locked = editor->is_in_command_mode;

  if (editor->is_in_command_mode) {
    glui_fixed_width(glui, CMD_LINE_SIZE);
    glui_begin_list(glui, GluiListKindHorizontal, vec2(0.0, 0.0), "main");

    glui_fixed_width(glui, CMD_PROMPT_SIZE);
    glui_text(glui, editor->command_prompt, false, "editor");
    editor->glui_command_input = glui_text_editor(glui, CMD_TEXT_SIZE,
                                                  vec2(0.0, 0.0), "editor");
    editor->glui_command_input->is_locked = !editor->is_in_command_mode;

    glui_end_list(glui);
  }

  glui_end_list(glui);

  if (editor->is_uninitialized) {
    editor->is_uninitialized = false;

    Str text = read_file(editor->current_file_path);
    if (text.len == (u32) -1)
      return;

    editor->glui_editor->lines.len = 0;
    DA_APPEND(editor->glui_editor->lines, (GluiTextEditorLine) {0});
    GluiTextEditorLine *line = editor->glui_editor->lines.items;

    for (u32 i = 0; i < text.len; ++i) {
      if (text.ptr[i] == '\n') {
        DA_APPEND(editor->glui_editor->lines, (GluiTextEditorLine) {0});
        line = editor->glui_editor->lines.items +
               editor->glui_editor->lines.len - 1;
        continue;
      }

      DA_APPEND(*line, (GluiWChar) text.ptr[i]);
    }
  }
}
