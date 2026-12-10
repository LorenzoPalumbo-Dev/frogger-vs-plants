//
// Created by pisellon on 25/01/24.
//

#ifndef FINAL_PROCESSIS_GRAPHIC_H
#define FINAL_PROCESSIS_GRAPHIC_H

#include "declarations.h"

/**********************************************************************************************************************/
/** MACRO **/

//SPRITES
#define PIXEL_WIDTH 2

#define FROG_HEIGHT 4
#define FROG_WIDTH 8

#define PLANT_HEIGHT 5
#define PLANT_WIDTH 8

#define CROC_HEIGHT FROG_HEIGHT
#define CROC_WIDTH (FROG_WIDTH*3)

#define PROJ_HEIGHT 1
#define PROJ_WIDTH 2

#define HOLE_HEIGHT FROG_HEIGHT
#define HOLE_WIDTH FROG_WIDTH

//BOARD
//altezza del giardino, sufficiente a contenere una tana
#define GARDEN_HEIGHT (HOLE_HEIGHT)
//altezza dell'argine superiore, sufficiente a contenere la rana e una pianta
#define TOP_SIDEWALK_HEIGHT (FROG_HEIGHT + PLANT_HEIGHT)
//altezza di un flusso, sufficiente a contenere un  coccodrillo
#define FLOW_HEIGHT (CROC_HEIGHT)
//altezza del fiume, sufficiente a contenere 8 flussi
#define RIVER_HEIGHT (FLOW_HEIGHT*FLOWS)
//altezza dell'argine inferiore, sufficiente a contenere la rana
#define BOTTOM_SIDEWALK_HEIGHT (FROG_HEIGHT)
//altezza dell'area di gioco , sufficiente a contenere il giardino, l'argine superiore, il fiume e l'argine inferiore
#define BOARD_HEIGHT (GARDEN_HEIGHT + TOP_SIDEWALK_HEIGHT + RIVER_HEIGHT + BOTTOM_SIDEWALK_HEIGHT)
//larghezza dell'area di gioco, pari al più grande multiplo del doppio della larghezza di un pixel minore di COLS, in modo da poter gestire appropriatamente la grafica
#define BOARD_WIDTH (((int)COLS/(PIXEL_WIDTH*2))*(PIXEL_WIDTH*2))

//coordinata della prima riga del giardino
#define GARDEN_TOP_Y 0
//coordinata della prima riga dell'argine superiore, pari a quella del giardino più la sua altezza
#define TOP_SIDEWALK_TOP_Y (GARDEN_TOP_Y + GARDEN_HEIGHT)
//coordinata della prima riga del fiume, pari a quella dell'argine superiore più la sua altezza
#define RIVER_TOP_Y (TOP_SIDEWALK_TOP_Y + TOP_SIDEWALK_HEIGHT)
//coordinata della prima riga dell'argine inferiore, pari a quella del fiume più la sua altezza
#define BOTTOM_SIDEWALK_TOP_Y (RIVER_TOP_Y + RIVER_HEIGHT)

//USER INTERFACE
//altezza dell'interfaccia utente, pari a LINES meno l'altezza dell'area di gioco
#define UI_HEIGHT (LINES-BOARD_HEIGHT)
//larghezza dell'interfaccia utente, pari alla larghezza dell'area di gioco
#define UI_WIDTH BOARD_WIDTH
//larghezza della barra del tempo
#define PROGRESS_BAR_WIDTH 40
//macro per gestire gli sprite delle vite possedute e perse
#define LIFE 0
#define LOST_LIFE 1

//Spazi vari per gestire le stampe
#define SMALL_SPACE 3
#define SPACE 10

//PERCORSI DEI FILE
#define TITLE_FILE "./sprite/title"
#define BUTTONS_FILE "./sprite/buttons"
#define SELECTED_BUTTONS_FILE "./sprite/selected buttons"
#define GUIDE_FILE "./sprite/guide"
#define ENDGAME_FILE "./sprite/endgame"
#define NUMBERS_FILE "./sprite/numbers"
#define WORDS_FILE "./sprite/words"
#define LIFE_FILE "./sprite/life"
#define BINDS_FILE "./sprite/binds"
#define BINDS_BACKUP "./sprite/binds_backup"

//COLORS RGB
#define YELLOW_RGB 996,945,0
#define ORANGE_RGB 996,492,0
#define RED_RGB 925,109,140
#define BORDEAUX_RGB 597,0,187
#define BROWN_RGB 609,351,234
#define LIGHT_GREEN_RGB 656,898,113
#define GREEN_RGB 132,691,296
#define DARK_GREEN_RGB 117,359,109
#define CROC_GREEN_RGB 472,562,25
#define FROG_PROJ_COLOR_RGB 636,285,640
#define PINK_RGB 996,636,691
#define WHITE_RGB 996,996,996
#define BLACK_RGB 0,0,0
#define GARDEN_GREEN_RGB 449,902,382
#define SIDEWALK_PURPLE_RGB 734,511,945
#define RIVER_BLUE_RGB 128,722,980
#define TERM_RGB 195,62,136
#define MENU_GREEN_RGB 0,996,0

//COLORS
enum Colors {YELLOW = 1, ORANGE, RED, BORDEAUX, BROWN, LIGHT_GREEN, GREEN, DARK_GREEN, CROC_GREEN, FROG_PROJ_COLOR,
    PINK, WHITE, BLACK, GARDEN_GREEN, SIDEWALK_PURPLE, RIVER_BLUE, TERM, MENU_GREEN};

//COLOR PAIRS
enum Color_Pairs {GARDEN = MENU_GREEN+1, SIDEWALK, RIVER, MENU_GREEN_BORDERS, MENU_GREEN_FILLER, MENU_RED_BORDERS,
    MENU_RED_FILLER};

//struttura contenente le infromazioni di uno sprite proveniente da un file
typedef struct
{
    int height;
    int width;
    long int start_pos;
}Sprite;
//struttura contenete le informazioni di tutti gli sprite contenuti in un file
typedef struct
{
    char file_name[MAX_FILENAME_LENGTH];
    int sprites_counter;
    Sprite *sprites; //utilizzato per allocare un array di sprites
}Sprites_file_info;

/**********************************************************************************************************************/
/** PROTOTIPI DELLE FUNZIONI **/

void set_color ();

void set_sprites_files(int custom_binds[]);
void get_sprites_file_info(char file_name[], Sprites_file_info *info);
void free_sprites_files(int custom_binds[]);
void find_binds_pos();
void print_binds(int custom_binds[], bool reset);

void print_char (char c, int x, int y, int color_pair, bool reverse_flag, WINDOW *win);
void print_sprite_char(int x, int y, int color_pair, WINDOW *win);
void print_sprite(int height, int width, int sprite[height][width], Pos pos, bool mirror,WINDOW *win);
void print_board(Obj frog, Obj plants[], Flow flows[], Hole holes[], float chronometer, Difficulty diff, WINDOW *win);
void print_sprite_from_file(Sprites_file_info info, int index, int x, int y, int color_pair, WINDOW *win);

void updateProgressBar(int time_left, int totalTime, int barWidth, int x, int y, int color1, int color2, WINDOW*win);
void print_time(int time_left, WINDOW *win);
void print_score(int score, WINDOW *win);
void print_LifePoints(int hp, WINDOW *win);
void print_ui(int chronometer, int score, int hp, WINDOW *win);

void print_end_game(Status status, int score, WINDOW *win);

void print_number(int n, int x, int y, int color_pair, WINDOW *win);
void print_horizontal_menu(Buttons first_button, Buttons last_button, Buttons selected, int y, int color, WINDOW *win);
void print_vertical_menu(Buttons first_button, Buttons last_button, Buttons selected, int x, int color, WINDOW *win);
void print_exit_button(Buttons selected, WINDOW *win);

void clear_horizontal_menu(Buttons first_button, Buttons last_button, int y, int color, WINDOW *win);
void clear_vertical_menu(Buttons first_button, Buttons last_button, int x, int color, WINDOW *win);
void clear_a_bit(int start_y, int start_x, int row, int col, WINDOW *win);

#endif //FINAL_PROCESSIS_GRAPHIC_H
