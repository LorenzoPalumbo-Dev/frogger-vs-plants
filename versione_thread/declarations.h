//
// Created by pisellon on 25/01/24.
//

#ifndef FINAL_PROCESSIS_DECLARATIONS_H
#define FINAL_PROCESSIS_DECLARATIONS_H

/**********************************************************************************************************************/
/**LIBRERIE **/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <ncurses.h>
#include <string.h>
#include <stdbool.h>
#include <sys/wait.h>
#include <signal.h>
#include <time.h>
#include <math.h>
#include <pthread.h>
#include <semaphore.h>

/**********************************************************************************************************************/
/** MACRO **/

#define PLANTS 3
#define PLANTS_HARD 5

#define FLOWS 8 //fiumi totali
#define HOLES 5 //tane totali
#define FROG_MAX_PROJ 3 //max proiettili attivi della rana
#define PLANT_MAX_PROJ 3  //max proiettili attivi delle piante

#define FLOW_MAX_CROC 5 //massimo numero di coccodrilli per corsia
#define FLOW_START_CROC 4 // numero di coccodrilli iniziali

#define FROG_HP 5
#define PLANT_HP 1
#define PLANT_HP_HARD 2
#define DEAD 0

#define MANCHE_TIME 75      //max timer

#define CROC_WARNING_TIME 4         //tempo di avviso precedente alla scomparsa dei coccodrilli
#define TIMER_WARNING_TIME 10       //sta per scadere il timer

#define SEC_TO_MICRO ( pow(10,6) )
#define SEC_TO_NANO ( pow(10,9) )
#define MAX_FILENAME_LENGTH 256

//THREAD
#define BUFFER_DIM 75
#define STOP 0
#define CONT 1

//TASTI
#define BINDS_NAME_WIDTH 5 //lunghezza massima delle stringhe corrispondenti ai tasti
#define CUSTOM_BINDS 6 // numero di tasti customizzabili
#define TAB 9
#define ENTER 10
#define ESC 27
#define SPACE_BAR 32
#define TILDE 126

/**********************************************************************************************************************/
/** ENUMERAZIONI E STRUTTURE **/
//enumerazione dei possibili errori
enum Error {ERROR = -1, SEM_ER, THREAD_ER, FILE_ER, ALLOCATION_ER};
//enumerazione dei tasti dei menù
typedef enum {RESUME, QUIT, PLAY, OPTIONS, SETTINGS, GUIDE, CREDITS, BINDS, DIFFICULTY, VOLUME, NORMAL, HARD, EXIT, NOT_A_BUTTON} Buttons;
//enumerazionde delle pagine della guida
typedef enum {FROG_G, PLANTS_G, CROCODILES_G, CREDITS_G} Guide_pages;
//enumerazione dei tasti customizzabili
typedef enum {W_B, S_B, D_B, A_B, SPACE_B, PAUSE_B} Binds_pages;
//enumerazione degli stati di gioco
typedef enum {LOOSE, WIN, MANCHE_LOOSE, MANCHE_WIN, CLOSE, NOT_A_STATUS} Status;
//enumerazioni riguardanti gli oggetti di gioco
typedef enum {FROG, FROG_PROJ, PLANT, PLANT_PROJ, FLOW, CROC, TIMER} Obj_type;
typedef enum {NOT_A_DIR, UP, DOWN, LEFT, RIGHT} Dir;
typedef enum {NOT_A_ROLE, GOOD, EVIL} Croc_Role;
//posizione di un oggetto, ne indica la coordinata in alto a sinistra
typedef struct
{
    int y;
    int x;
}Pos;
//strutture degli oggetti di gioco
typedef struct
{
    Pos pos;
    Dir dir;
    pthread_t pid;
}Proj;

typedef struct
{
    Pos pos;
    int hp;
    int n_proj;
    Proj *proj; //utilizzato per allocare l'array di proiettili
    pthread_t pid;
}Obj;

typedef struct
{
    Pos pos;
    Dir dir;
    Croc_Role role;
    pthread_t pid;
    float vanish_time; //tempo di scomparsa dei coccodrilli malvagi
}Croc;

typedef struct
{
    int y; //coordinata della prima riga del flusso
    Dir dir;
    float speed;
    int n_croc;
    Croc *croc; //utilizzato per allocare l'array di coccodrilli
    pthread_t pid;
}Flow;

typedef struct
{
    Pos pos;
    bool reached;
}Hole;

typedef struct
{
    float chronometer;
    pthread_t pid;
}Timer;
//struttura contenente le variabili che si modificano al modificarsi della difficoltà
typedef struct
{
    int plants;
    int plants_hp;
    float proj_speed;
    float evil_croc_rate;
}Difficulty;
//struttura contenente le variabili modificabili dall'utente nelle impostazioni
typedef struct
{
    int custom_binds[CUSTOM_BINDS];
    Difficulty  diff;
    int volume;
}Settings;
/**********************************************************************************************************************/
/** PROTOTIPI DELLE FUNZIONI **/

int custom_input(int custom_binds[]);
bool free_bind(int bind, int custom_binds[], Binds_pages bind_page);
void bind_to_string(int bind, char string[BINDS_NAME_WIDTH+1]);

void set_screen ();
void full_screen();

long long get_nsec_time();
long long generate_seed();
long long generate_thread_seed();

int integer_digits (int n);
int rand_int (int min, int max);
float rand_float (float min, float max);

float** alloc_matrix(int row, int col);
float** add_row_to_matrix(float** matrix, int raw, int col);
void free_matrix(float** matrix, int row);

#endif //FINAL_PROCESSIS_DECLARATIONS_H
