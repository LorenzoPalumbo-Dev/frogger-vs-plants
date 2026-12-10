//
// Created by pisellon on 25/01/24.
//

#ifndef FINAL_PROCESSIS_MENU_H
#define FINAL_PROCESSIS_MENU_H
#include "game.h"

Buttons horizontal_menu(Buttons first_button, Buttons last_button, Buttons selected, bool exit_button, int y, WINDOW *win, int custom_binds[]);
Buttons vertical_menu(Buttons first_button, Buttons last_button, Buttons selected, bool exit_button, int x, WINDOW *win, int custom_binds[]);

void main_menu(Settings *settings);
void options_menu(Settings *settings);
void settings_menu(Settings *settings);
void guide_menu(int custom_binds[]);
void credits_menu(int custom_binds[]);
void binds_menu(int custom_binds[]);
void difficulty_menu(Settings *settings);
void volume_menu(Settings *settings);

Status pause_menu(Obj frog, Obj plants[], Flow flows[], Timer timer, Settings settings, WINDOW *win);

#endif //FINAL_PROCESSIS_MENU_H
