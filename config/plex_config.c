// IBM Plex Mono config for ce.
//
// A copy of the built-in defaults from main.c (used when ce runs without -c),
// with the GUI font switched to IBM Plex Mono. ce skips its built-in defaults
// entirely when given a config, so every option has to be set here.
//
// Build: make config
// Run:   ./ce_gui -c config/plex_config.so file.c

#include "../ce_app.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

bool ce_init(CeApp_t* app){
     // config options
     CeConfigOptions_t* config_options = &app->config_options;
     config_options->tab_width = 5;
     config_options->horizontal_scroll_off = 10;
     config_options->vertical_scroll_off = 0;
     config_options->insert_spaces_on_tab = true;
     config_options->line_number = CE_LINE_NUMBER_NONE;
     config_options->completion_line_limit = 15;
     config_options->message_display_time_usec = 5000000; // 5 seconds
     config_options->apply_completion_key = CE_TAB;
     config_options->popup_view_height = 12;
     config_options->cycle_next_completion_key = ce_ctrl_key('n');
     config_options->cycle_prev_completion_key = ce_ctrl_key('p');
     config_options->show_line_extends_passed_view_as = '>';

     config_options->color_defs[CE_COLOR_BLACK].red = 32;
     config_options->color_defs[CE_COLOR_BLACK].green = 32;
     config_options->color_defs[CE_COLOR_BLACK].blue = 32;

     config_options->color_defs[CE_COLOR_RED].red = 137;
     config_options->color_defs[CE_COLOR_RED].green = 56;
     config_options->color_defs[CE_COLOR_RED].blue = 56;

     config_options->color_defs[CE_COLOR_GREEN].red = 69;
     config_options->color_defs[CE_COLOR_GREEN].green = 123;
     config_options->color_defs[CE_COLOR_GREEN].blue = 77;

     config_options->color_defs[CE_COLOR_YELLOW].red = 150;
     config_options->color_defs[CE_COLOR_YELLOW].green = 111;
     config_options->color_defs[CE_COLOR_YELLOW].blue = 78;

     config_options->color_defs[CE_COLOR_BLUE].red = 70;
     config_options->color_defs[CE_COLOR_BLUE].green = 107;
     config_options->color_defs[CE_COLOR_BLUE].blue = 138;

     config_options->color_defs[CE_COLOR_MAGENTA].red = 116;
     config_options->color_defs[CE_COLOR_MAGENTA].green = 90;
     config_options->color_defs[CE_COLOR_MAGENTA].blue = 160;

     config_options->color_defs[CE_COLOR_CYAN].red = 55;
     config_options->color_defs[CE_COLOR_CYAN].green = 125;
     config_options->color_defs[CE_COLOR_CYAN].blue = 108;

     config_options->color_defs[CE_COLOR_WHITE].red = 42;
     config_options->color_defs[CE_COLOR_WHITE].green = 42;
     config_options->color_defs[CE_COLOR_WHITE].blue = 42;

     config_options->color_defs[CE_COLOR_BRIGHT_BLACK].red = 36;
     config_options->color_defs[CE_COLOR_BRIGHT_BLACK].green = 36;
     config_options->color_defs[CE_COLOR_BRIGHT_BLACK].blue = 36;

     config_options->color_defs[CE_COLOR_BRIGHT_RED].red = 157;
     config_options->color_defs[CE_COLOR_BRIGHT_RED].green = 110;
     config_options->color_defs[CE_COLOR_BRIGHT_RED].blue = 127;

     config_options->color_defs[CE_COLOR_BRIGHT_GREEN].red = 110;
     config_options->color_defs[CE_COLOR_BRIGHT_GREEN].green = 137;
     config_options->color_defs[CE_COLOR_BRIGHT_GREEN].blue = 106;

     config_options->color_defs[CE_COLOR_BRIGHT_YELLOW].red = 156;
     config_options->color_defs[CE_COLOR_BRIGHT_YELLOW].green = 148;
     config_options->color_defs[CE_COLOR_BRIGHT_YELLOW].blue = 95;

     config_options->color_defs[CE_COLOR_BRIGHT_BLUE].red = 114;
     config_options->color_defs[CE_COLOR_BRIGHT_BLUE].green = 151;
     config_options->color_defs[CE_COLOR_BRIGHT_BLUE].blue = 179;

     config_options->color_defs[CE_COLOR_BRIGHT_MAGENTA].red = 147;
     config_options->color_defs[CE_COLOR_BRIGHT_MAGENTA].green = 108;
     config_options->color_defs[CE_COLOR_BRIGHT_MAGENTA].blue = 151;

     config_options->color_defs[CE_COLOR_BRIGHT_CYAN].red = 124;
     config_options->color_defs[CE_COLOR_BRIGHT_CYAN].green = 166;
     config_options->color_defs[CE_COLOR_BRIGHT_CYAN].blue = 145;

     config_options->color_defs[CE_COLOR_BRIGHT_WHITE].red = 255;
     config_options->color_defs[CE_COLOR_BRIGHT_WHITE].green = 255;
     config_options->color_defs[CE_COLOR_BRIGHT_WHITE].blue = 255;

     config_options->color_defs[CE_COLOR_FOREGROUND].red = 218;
     config_options->color_defs[CE_COLOR_FOREGROUND].green = 218;
     config_options->color_defs[CE_COLOR_FOREGROUND].blue = 218;

     config_options->color_defs[CE_COLOR_BACKGROUND].red = 25;
     config_options->color_defs[CE_COLOR_BACKGROUND].green = 25;
     config_options->color_defs[CE_COLOR_BACKGROUND].blue = 25;

     // GUI options
     config_options->gui_window_width = 1024;
     config_options->gui_window_height = 768;
     config_options->gui_font_size = 16;
     config_options->gui_font_line_separation = 1;
     // IBM Plex Mono, as installed per user by Homebrew's font-ibm-plex-mono cask.
     const char* home = getenv("HOME");
     snprintf(config_options->gui_font_path, MAX_PATH_LEN,
              "%s/Library/Fonts/IBMPlexMono-Regular.ttf", home ? home : "");
     config_options->mouse_wheel_line_scroll = 5;

     // keybinds
     CeKeyBindDef_t normal_mode_bind_defs[] = {
          {{'\\', 'q'},             "quit"},
          {{ce_ctrl_key('w'), 'h'}, "select_adjacent_layout left"},
          {{ce_ctrl_key('w'), 'l'}, "select_adjacent_layout right"},
          {{ce_ctrl_key('w'), 'k'}, "select_adjacent_layout up"},
          {{ce_ctrl_key('w'), 'j'}, "select_adjacent_layout down"},
          {{ce_ctrl_key('s')},      "save_buffer"},
          {{'\\', 'b'},             "show_buffers"},
          {{ce_ctrl_key('f')},      "load_file"},
          {{'/'},                   "search forward"},
          {{'?'},                   "search backward"},
          {{':'},                   "command"},
          {{'g', 't'},              "select_adjacent_tab right"},
          {{'g', 'T'},              "select_adjacent_tab left"},
          {{'\\', '/'},             "regex_search forward"},
          {{'\\', '?'},             "regex_search backward"},
          {{'g', 'r'},              "redraw"},
          {{'\\', 'f'},             "reload_file"},
          {{ce_ctrl_key('b')},      "switch_buffer"},
          {{ce_ctrl_key('o')},      "jump_list previous"},
          {{ce_ctrl_key('i')},      "jump_list next"},
          {{'K'},                   "man_page_on_word_under_cursor"},
          {{'Z', 'Z'},              "wq"},
     };

     ce_convert_bind_defs(&app->key_binds, normal_mode_bind_defs, sizeof(normal_mode_bind_defs) / sizeof(normal_mode_bind_defs[0]));

     // syntax
     {
          // reload_config runs ce_init again without ce_free, so drop the old table.
          free(app->syntax_defs);
          CeSyntaxDef_t* syntax_defs = malloc(CE_SYNTAX_COLOR_COUNT * sizeof(*syntax_defs));
          syntax_defs[CE_SYNTAX_COLOR_NORMAL].fg = CE_COLOR_DEFAULT;
          syntax_defs[CE_SYNTAX_COLOR_NORMAL].bg = CE_SYNTAX_USE_CURRENT_COLOR;
          syntax_defs[CE_SYNTAX_COLOR_TYPE].fg = CE_COLOR_BRIGHT_BLUE;
          syntax_defs[CE_SYNTAX_COLOR_TYPE].bg = CE_SYNTAX_USE_CURRENT_COLOR;
          syntax_defs[CE_SYNTAX_COLOR_KEYWORD].fg = CE_COLOR_BLUE;
          syntax_defs[CE_SYNTAX_COLOR_KEYWORD].bg = CE_SYNTAX_USE_CURRENT_COLOR;
          syntax_defs[CE_SYNTAX_COLOR_CONTROL].fg = CE_COLOR_YELLOW;
          syntax_defs[CE_SYNTAX_COLOR_CONTROL].bg = CE_SYNTAX_USE_CURRENT_COLOR;
          syntax_defs[CE_SYNTAX_COLOR_CAPS_VAR].fg = CE_COLOR_MAGENTA;
          syntax_defs[CE_SYNTAX_COLOR_CAPS_VAR].bg = CE_SYNTAX_USE_CURRENT_COLOR;
          syntax_defs[CE_SYNTAX_COLOR_COMMENT].fg = CE_COLOR_GREEN;
          syntax_defs[CE_SYNTAX_COLOR_COMMENT].bg = CE_SYNTAX_USE_CURRENT_COLOR;
          syntax_defs[CE_SYNTAX_COLOR_STRING].fg = CE_COLOR_RED;
          syntax_defs[CE_SYNTAX_COLOR_STRING].bg = CE_SYNTAX_USE_CURRENT_COLOR;
          syntax_defs[CE_SYNTAX_COLOR_CHAR_LITERAL].fg = CE_COLOR_RED;
          syntax_defs[CE_SYNTAX_COLOR_CHAR_LITERAL].bg = CE_SYNTAX_USE_CURRENT_COLOR;
          syntax_defs[CE_SYNTAX_COLOR_NUMBER_LITERAL].fg = CE_COLOR_MAGENTA;
          syntax_defs[CE_SYNTAX_COLOR_NUMBER_LITERAL].bg = CE_SYNTAX_USE_CURRENT_COLOR;
          syntax_defs[CE_SYNTAX_COLOR_PREPROCESSOR].fg = CE_COLOR_BRIGHT_MAGENTA;
          syntax_defs[CE_SYNTAX_COLOR_PREPROCESSOR].bg = CE_SYNTAX_USE_CURRENT_COLOR;
          syntax_defs[CE_SYNTAX_COLOR_TRAILING_WHITESPACE].fg = CE_COLOR_RED;
          syntax_defs[CE_SYNTAX_COLOR_TRAILING_WHITESPACE].bg = CE_COLOR_RED;
          syntax_defs[CE_SYNTAX_COLOR_VISUAL].fg = CE_SYNTAX_USE_CURRENT_COLOR;
          syntax_defs[CE_SYNTAX_COLOR_VISUAL].bg = CE_COLOR_WHITE;
          syntax_defs[CE_SYNTAX_COLOR_CURRENT_LINE].fg = CE_SYNTAX_USE_CURRENT_COLOR;
          syntax_defs[CE_SYNTAX_COLOR_CURRENT_LINE].bg = CE_SYNTAX_USE_CURRENT_COLOR;
          syntax_defs[CE_SYNTAX_COLOR_DIFF_ADD].fg = CE_COLOR_GREEN;
          syntax_defs[CE_SYNTAX_COLOR_DIFF_ADD].bg = CE_SYNTAX_USE_CURRENT_COLOR;
          syntax_defs[CE_SYNTAX_COLOR_DIFF_REMOVE].fg = CE_COLOR_RED;
          syntax_defs[CE_SYNTAX_COLOR_DIFF_REMOVE].bg = CE_SYNTAX_USE_CURRENT_COLOR;
          syntax_defs[CE_SYNTAX_COLOR_DIFF_HEADER].fg = CE_COLOR_MAGENTA;
          syntax_defs[CE_SYNTAX_COLOR_DIFF_HEADER].bg = CE_SYNTAX_USE_CURRENT_COLOR;
          syntax_defs[CE_SYNTAX_COLOR_DIFF_COMMENT].fg = CE_COLOR_BLUE;
          syntax_defs[CE_SYNTAX_COLOR_DIFF_COMMENT].bg = CE_SYNTAX_USE_CURRENT_COLOR;
          syntax_defs[CE_SYNTAX_COLOR_COMPLETE_SELECTED].fg = CE_COLOR_BLACK;
          syntax_defs[CE_SYNTAX_COLOR_COMPLETE_SELECTED].bg = CE_COLOR_YELLOW;
          syntax_defs[CE_SYNTAX_COLOR_COMPLETE_MATCH].fg = CE_COLOR_BRIGHT_BLUE;
          syntax_defs[CE_SYNTAX_COLOR_COMPLETE_MATCH].bg = CE_SYNTAX_USE_CURRENT_COLOR;
          syntax_defs[CE_SYNTAX_COLOR_LINE_NUMBER].fg = CE_COLOR_DEFAULT;
          syntax_defs[CE_SYNTAX_COLOR_LINE_NUMBER].bg = CE_COLOR_DEFAULT;
          syntax_defs[CE_SYNTAX_COLOR_MULTIPLE_CURSOR_INACTIVE].fg = CE_COLOR_DEFAULT;
          syntax_defs[CE_SYNTAX_COLOR_MULTIPLE_CURSOR_INACTIVE].bg = CE_COLOR_RED;
          syntax_defs[CE_SYNTAX_COLOR_MULTIPLE_CURSOR_ACTIVE].fg = CE_COLOR_DEFAULT;
          syntax_defs[CE_SYNTAX_COLOR_MULTIPLE_CURSOR_ACTIVE].bg = CE_COLOR_GREEN;
          syntax_defs[CE_SYNTAX_COLOR_LINE_EXTENDS_PASSED_VIEW].fg = CE_COLOR_YELLOW;
          syntax_defs[CE_SYNTAX_COLOR_LINE_EXTENDS_PASSED_VIEW].bg = CE_SYNTAX_USE_CURRENT_COLOR;

          app->config_options.ui_fg_color = CE_COLOR_BRIGHT_WHITE;
          app->config_options.ui_bg_color = CE_COLOR_WHITE;
          app->config_options.message_fg_color = CE_COLOR_BLUE;
          app->config_options.message_bg_color = CE_COLOR_WHITE;

          app->syntax_defs = syntax_defs;
     }

     return true;
}

bool ce_free(CeApp_t* app){
     free(app->syntax_defs);
     app->syntax_defs = NULL;
     return true;
}
