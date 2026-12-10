//
// Created by pisellon on 25/01/24.
//

#ifndef FINAL_PROCESSIS_GAME_H
#define FINAL_PROCESSIS_GAME_H
#include "graphic.h"

/**********************************************************************************************************************/
/** MACRO **/

//SINCRONIZZAZIONE
#define FROG_MOV_COOLDOWN 0.2
#define FROG_SHOT_COOLDOWN 1.2

#define PLANT_MIN_PAUSE 16
#define PLANT_MAX_PAUSE 32
#define PROJ_PAUSE 0.25
#define PROJ_PAUSE_HARD 0.15
#define PLANT_MIN_RESPAWN_TIME 6
#define PLANT_MAX_RESPAWN_TIME 9

#define FLOW_MIN_PAUSE (CROC_WIDTH/4*3)
#define FLOW_MAX_PAUSE (CROC_WIDTH/2*3)
#define FLOW_FIRST_MIN_PAUSE (CROC_WIDTH/8*3)
#define FLOW_FIRST_MAX_PAUSE (CROC_WIDTH/4*3)
#define CROC_MIN_PAUSE 0.20
#define CROC_MAX_PAUSE 0.50
#define CROC_MIN_VANISH_TIME 8
#define CROC_MAX_VANISH_TIME 16

#define EVIL_CROC_RATE 0.25
#define EVIL_CROC_RATE_HARD 0.50

#define TIMER_PAUSE 0.1

//PUNTEGGI
#define TIME_BONUS_SCORE 250
#define HOLE_SCORE 500
#define PLANT_HIT_SCORE 250
#define PROJ_KILL_SCORE 100
#define EVIL_CROC_HIT_SCORE 100
#define DEATH_SCORE (-100)
#define ONE_UP_SCORE 2500

//Impostazioni di default
#define DEFAULT_CUSTOM_BINDS {'w','s','d','a',' ','p'}  //tasti customizzabili del gioco
#define DEFAULT_DIFFICULTY {PLANTS, PLANT_HP, PROJ_PAUSE, EVIL_CROC_RATE}
#define DEFAULT_VOLUME 75       //volume di base

/**********************************************************************************************************************/
/** ENUMERAZIONI E STRUTTURE **/
//enumerazione dei tipi di messaggio
typedef enum {STAY, MV_UP, MV_DOWN, MV_LEFT, MV_RIGHT, GEN_PROJ, MV_PROJ, PAUSE_GAME} Msg_type;
//struttura contenente i dati necessari a distinguere un processo
typedef struct
{
    Obj_type obj_type;
    int obj_index;
    int proj_index;
}ID;
//struttura contentente un messaggio e il mittente
typedef struct
{
    Msg_type msg_type;
    ID id;
}Msg;
//struttura del buffer di comunicazione
typedef struct
{
    int read;
    int write;
    Msg array[BUFFER_DIM];
}Buffer;
//struttura contenente gli argomenti necessari da passare ai thread
typedef struct{
    ID id;
    float speed;
    int custom_binds[CUSTOM_BINDS];
}Thread_arg;

/**********************************************************************************************************************/
/** PROTOTIPI DELLE FUNZIONI **/

void play(Settings settings);

void init_objects(Obj *frog , Obj plants[] , Flow flows[] , Hole holes[] , Timer *timer, Difficulty diff);
void init_Frog(Obj *frog);
void init_Plants(Obj plants[], Difficulty diff);
void init_Flow(Flow flows[]);
void init_Holes(Hole holes[]);
void init_Proj(Proj *proj);
void init_Croc(Croc *croc);
void free_objects(Obj *frog , Obj plants[], Flow flows[], Difficulty diff);

int plant_rand_spawn(int index, int n_plants);
int croc_rand_spawn(int index);
void generate_Proj(Proj *proj, Obj_type shooter_type, Pos shooter_pos);
void generate_Croc(Croc *croc, Dir flow_dir, int flow_y, float chronometer, float evil_rate);

void new_manche(Obj *frog , Obj plants[] , Flow flows[] , Timer *timer, Difficulty diff, int manche, float ***flows_speed);
void reset_Frog(Obj *frog);
void reset_Plants(Obj plants[], Difficulty diff);
void reset_Flows(Flow flows[], float **flow_Speed, int manche, float chronometer, float evil_rate);

int read_frog(Msg_type msg, Obj *frog, float *shoot_time, float *mov_time, float chronometer);
int read_plant(Msg_type msg, Obj *plant, int index);
void read_flow(Msg_type msg, Flow *flow, int index, float chronometer, float evil_rate);
void read_proj(Msg_type msg, Obj *obj, int index);
void read_croc(Msg_type msg, Flow *flow, int index, float chronometer,  Obj *frog, bool mv_frog);

bool collision (Pos pos1, Pos pos2, int height1, int width1, int height2, int width2);
bool obj_vs_proj (Obj *obj, Obj_type obj_type, Obj *shooter, int proj_index);
bool obj_vs_shooter (Obj *obj, Obj_type obj_type, Obj *shooter);
bool obj_proj_vs_obj_all_proj(Obj *obj1, Obj_type obj1_type, int obj1_proj_index, Obj *obj2);

bool frog_on_croc (Pos frog, Pos croc);
bool frog_in_water (Obj *frog, Flow flows[], int *in_flow_index, int *on_croc_index);
bool frog_vs_plants (Obj *frog, Obj plants[], int n_plants);
bool frog_in_hole (Obj *frog, Hole holes[]);
bool frog_proj_vs_croc (Obj *frog, int proj_index, Croc *croc);

Status frog_collisions (Obj *frog, Obj plants[], Flow flows[], Difficulty diff, Hole holes[], int *in_flow_index, int *on_croc_index);
void frog_proj_collisions (Obj *frog, int index, Obj plants[], Flow flows[], Difficulty diff, int in_flow_index, int on_croc_index, int *score);
Status plant_proj_collisions (Obj *frog, Obj *plant, int index, int *score);
void croc_collisions(Obj *frog, Flow *flows, int flow_index, int index, int proj_in_flow_index[], int proj_on_croc_index[], int *score);

void sigusr1_handler(int signo);
void write_buffer(Msg msg);
void read_buffer(Msg *msg);

void init_thread_arg(Flow flows[], Settings settings);
void create_threads(Obj *frog, Obj plants[], Flow flows[], Timer *timer, Difficulty diff);
void threads_nanosleep(float requested_pause);
void cancel_threads (Obj *frog, Obj plants[], Flow flows[], Timer *timer, Difficulty diff);
void pause_threads(Obj frog , Obj plants[] , Flow flows[] , Timer timer, Difficulty diff, int signal);

Status master(Obj *frog , Obj plants[] , Flow flows[] , Timer *timer, Settings settings, Hole holes[], int *holes_reached, int *hp_earned, int *score);
void *player_thread(void *arg);
void *enemies_thread(void *arg);
void *proj_thread(void *arg);
void *timer_thread(void *arg);

#endif //FINAL_PROCESSIS_GAME_H
