//
// Created by pisellon on 25/01/24.
//

#include "game.h"
/**
 * funzione principale , come dice il nome quella di gioco
 * @param settings impostazioni varie
 */
void play(Settings settings)
{
    //inizializzazioni di tutti gli oggetti di gioco che ci serviranno
    //rana , array di piante , fiumi , buche , timer
    Status status;
    Obj frog, plants[settings.diff.plants];
    Flow flows[FLOWS];
    Hole holes[HOLES];
    Timer timer;
    //variabili counter per le manche e il punteggio
    int manche = 0, score = 0;
    //matrice che tiene conto delle velocità in ogni manche
    float **flows_speed = alloc_matrix(manche, FLOWS);
    //variabili counter per le buche conquistate e gli hp guadagnati
    int holes_reached = 0, hp_earned = 0;

    //iniziallizazione del rand
    srand(generate_seed());
    ///inizializzo tutti gli oggetti
    init_objects(&frog, plants, flows, holes, &timer, settings.diff);

    //continua fino a quando non vinci o perdi tutte le vite
    do
    {
        //resettiamo tutto
        new_manche(&frog, plants, flows, &timer, settings.diff, manche, &flows_speed);
        //inizialliziamo tutti i thread argument
        init_thread_arg(flows, settings);
        //creaiamo tutti i thread
        create_threads(&frog, plants, flows, &timer, settings.diff);
        //il master ci restituira se abbiamo perso , vinto o dobbiamo fare una nuova manche
        status = master(&frog, plants, flows, &timer, settings, holes, &holes_reached, &hp_earned, &score);
        //cancelliamo tutti ithread
        cancel_threads(&frog, plants, flows, &timer, settings.diff);

        manche++;
        //controlli su vittoria o sconfitta
        switch (status)
        {
            case MANCHE_LOOSE:
                if(frog.hp <= DEAD)
                {
                    status = LOOSE;
                }
                system("aplay -q sound_effect/dead.wav > /dev/null 2>&1 &");
                usleep(2.5 * SEC_TO_MICRO);
                break;
            case MANCHE_WIN:
                if(holes_reached >= HOLES)
                {
                    status = WIN;
                }
                system("aplay -q sound_effect/Hole_reached.wav > /dev/null 2>&1 &");
                usleep(1.5 * SEC_TO_MICRO);
                break;
        }

    } while (status == MANCHE_LOOSE || status == MANCHE_WIN);
    //deallocazioni varie
    free_objects(&frog, plants, flows, settings.diff);
    free_matrix(flows_speed, manche);

    //sprite di partita  persa / vinta con suoni annessi
    if (status == LOOSE || status == WIN)
    {
        print_end_game(status, score, stdscr);
    }

    system("aplay -q sound_effect/main_menu.wav > /dev/null 2>&1 &");
}
/**
 * questa funzione inizializza tutti i nostri oggetti
 * @param frog rana
 * @param plants array di piante
 * @param flows array di fiumi
 * @param holes array di buche
 * @param timer timer
 * @param diff difficoltà
 */
void init_objects(Obj *frog , Obj plants[] , Flow flows[] , Hole holes[] , Timer *timer, Difficulty diff)
{
    init_Frog(frog);
    init_Plants(plants, diff);
    init_Flow(flows);
    init_Holes(holes);

    timer->chronometer = 0;
}
/**
 * inizializazzione della rana
 * @param frog rana
 */
void init_Frog(Obj *frog)
{
    //la rana partira dal centro del marciapiede inferiore
    frog->pos.x = BOARD_WIDTH/2 - FROG_WIDTH/2;
    frog->pos.y = BOTTOM_SIDEWALK_TOP_Y;
    //vita e numero di proiettili della rana
    frog->hp = FROG_HP;
    frog->n_proj = 0;
    //array dinamico dei proiettili della rana
    frog->proj = NULL;
    frog->proj = (Proj*) malloc(sizeof(Proj)*FROG_MAX_PROJ);

    if (frog->proj == NULL)
    {
        _exit(ALLOCATION_ER);
    }

    for (int i = 0; i < FROG_MAX_PROJ; ++i)
    {
        init_Proj(&frog->proj[i]);
    }
}
/**
 * inizializzazione delle piante
 * @param plants array di piante
 * @param diff a seconda della difficoltà cambia
 */
void init_Plants(Obj plants[], Difficulty diff)
{
    //per ogni pianta
    for (int i = 0; i < diff.plants; ++i)
    {
        //vengono stampate in una x casuale e una y sempre uguale , il marciapiede di sopra
        plants[i].pos.x = plant_rand_spawn(i, diff.plants);
        plants[i].pos.y = TOP_SIDEWALK_TOP_Y + FROG_HEIGHT ;
        //vite piante e n proiettili
        plants[i].hp = diff.plants_hp;
        plants[i].n_proj = 0;

        plants[i].proj = NULL;
        plants[i].proj = (Proj*) malloc(sizeof(Proj)*PLANT_MAX_PROJ);

        if (plants[i].proj == NULL)
        {
            _exit(ALLOCATION_ER);
        }

        for (int j = 0; j < PLANT_MAX_PROJ; ++j)
        {
            init_Proj(&plants[i].proj[j]);
        }
    }
}
/**
 * inizializazzione fiumi
 * @param flows array fiumi
 */
void init_Flow(Flow flows[])
{
    int y = RIVER_TOP_Y;
    //per ogni fiume
    for (int i = 0; i < FLOWS; ++i)
    {
        //y del fiume
        flows[i].y = y;
        //direzione del fiume (serve per i coccodrilli)
        flows[i].dir = rand_int(LEFT, RIGHT);
        //velocità del fiume , che verrà applicata ad ogni coccodrillo di esso
        flows[i].speed = rand_float(CROC_MIN_PAUSE, CROC_MAX_PAUSE);       //speed = croc_pause
        flows[i].n_croc = 0;

        flows[i].croc = NULL;
        flows[i].croc = (Croc*) malloc(sizeof(Croc)*FLOW_MAX_CROC);

        if (flows[i].croc == NULL)
        {
            _exit(ALLOCATION_ER);
        }

        //ogni coccodrillo del fiume i
        for (int j = 0; j < FLOW_MAX_CROC; ++j)
        {
            init_Croc(&flows[i].croc[j]);
        }

        y += FLOW_HEIGHT;
    }
}
/**
 * inizializazzione delle tane
 * @param holes
 */
void init_Holes(Hole holes[])
{
    //calcolo per le cordinate y e le cordinate x
    int space_between_holes = (BOARD_WIDTH - HOLE_WIDTH*HOLES)/(HOLES+1);
    int extra_space = BOARD_WIDTH - space_between_holes*(HOLES+1) - HOLE_WIDTH*HOLES;
    int central_space_between_holes = space_between_holes + extra_space/2;
    int x = 0;

    for (int i = 0; i < HOLES; ++i)
    {
        //se è una buca di quelle centrali aggiungiamo central space
        if ( i == HOLES/2 || i == HOLES/2 + 1 )
        {
            x +=  central_space_between_holes;
        }
        //altrimenti space bethween..
        else
        {
            x+= space_between_holes;
        }
        holes[i].pos.x = x;
        holes[i].pos.y = 0;
        holes[i].reached = false;
        x+=HOLE_WIDTH;
    }
}
/**
 * inizializazzione del singolo proiettile
 * @param proj
 */
void init_Proj(Proj *proj)
{
    proj->pos.x = 0;
    proj->pos.y = 0;
    proj->dir = NOT_A_DIR;
}
/**
 * inizializzazione del singolo coccodrillo di un fiume
 * @param croc coccodrillo
 */
void init_Croc(Croc *croc)
{
    croc->pos.x = 0;
    croc->pos.y = 0;
    croc->dir = NOT_A_DIR;
    croc->role = NOT_A_ROLE;
    croc->vanish_time = -1;
}
/**
 * deallocazione degli oggetti dinamici di gioco
 * @param frog proiettili della rana
 * @param plants proiettili delle piante
 * @param flows coccodrilli dei fiumi
 * @param diff in base alla difficoltà
 */
void free_objects(Obj *frog , Obj plants[], Flow flows[],Difficulty diff)
{
    free(frog->proj);

    for (int i = 0; i < diff.plants; ++i)
    {
        free(plants[i].proj);
    }

    for (int i = 0; i < FLOWS; ++i)
    {
        free(flows[i].croc);
    }
}
/**
 * generazione dei proiettili di rana e piante
 * @param proj proiettili qualsiasi
 * @param shooter_type chi lo ha sparato
 * @param shooter_pos posizione di chi lo ha sparato
 */
void generate_Proj(Proj *proj, Obj_type shooter_type, Pos shooter_pos)
{
    switch (shooter_type)
    {
        case FROG: //se lo ha sparato la rana la poszione iniziale sara quella della rana sparato + meta sprite - 1
            proj->pos.x = shooter_pos.x + FROG_WIDTH/2 - 1;
            proj->pos.y = shooter_pos.y;
            proj->dir = UP;
            break;

        case PLANT: //se lo ha sparato la pianta la poszione iniziale sara quella della pianta che lo ha sparato + meta sprite - 1
            proj->pos.x = shooter_pos.x + PLANT_WIDTH/2 - 1;
            //spara dalla bocca
            proj->pos.y = shooter_pos.y + PLANT_HEIGHT/2;
            proj->dir = DOWN;
            break;
        default:
            break;
    }
}
/**
 * generazione di un coccodrillo
 * @param croc coccodrillo del fiume passato
 * @param flow_dir direzione del fiume
 * @param flow_y y del fiume del coccodrillo
 * @param chronometer cronometro per il vanish time
 * @param evil_rate rateo di spawn cattivo
 */
void generate_Croc(Croc *croc, Dir flow_dir, int flow_y, float chronometer,  float evil_rate)
{
    // percetuale di essere cattivo
    float rate = (float) rand_int(0,100)/100;
    //posizione del coccodrillo
    croc->pos.y = flow_y;
    switch (flow_dir)
    {

        case LEFT:
            //se va a sinistra significa che parte da destra e la sua x sara da BOARD_WIDTH
            croc->pos.x = BOARD_WIDTH;
            croc->dir = LEFT;
            break;
        case RIGHT:
            //se va a destra significa che parte da sinistra e la sua x  partira da fuori la board (in quanto noi abbiamo la sua x
            //da in alto a sinistra quindi per far uscire prima la testa dobbiamo partire da fuori)
            croc->pos.x = 0 - CROC_WIDTH;
            croc->dir = RIGHT;
            break;
        default:
            break;
    }
    //se il rate che abbiamo trovato è <= a quello che abbiamo passato allora il coccodrillo sarà cattivo
    //e se è cattivo gli assegnamo anche il suo tempo di scomparsa
    if(rate <= evil_rate)
    {
        croc->role = EVIL;
        //ad esempio cron = 3 + vanishtime random = 7 = a 10 il coccodrillo sparisce
        croc->vanish_time = chronometer + rand_float(CROC_MIN_VANISH_TIME, CROC_MAX_VANISH_TIME);
    }
    else
    //altrimenti buono
    {
        croc->role = GOOD;
    }
}
/**
 * calcolo della posizione random in cui dovrà spawnare le piante
 * @param index indice indicante quale pianta
 * @param n_plants numero di piante
 * @return restituiamo in quale posizione deve spawnare la pianta INDEX
 */
int plant_rand_spawn(int index, int n_plants)
{
    //prendo lo spazio che occuperà una pianta (esempio spawna da 0 a 50)
    int space_per_plant = BOARD_WIDTH/n_plants;
    //trovo lo spazio in eccesso fra di esse
    int extra_space = BOARD_WIDTH - space_per_plant*(n_plants);
    //le piante centrali avranno gli spazi in più che mi avanzano
    int central_plant_space = space_per_plant + extra_space;
    //questa pianta può spawnare da start_x fino a end_x
    int start_x = 0, end_x = start_x + space_per_plant - PLANT_WIDTH;

    for (int i = 0; i < index; ++i)
    {
        //se una pianta di quelle centrali potrebbe avere un piccolo spazio in più
        if(i == n_plants/2)
        {
            start_x += central_plant_space;
            end_x += central_plant_space;
        }
        else
        {
            start_x += space_per_plant;
            end_x += space_per_plant;
        }
    }

    //calcolo rand dello spazio da start_x a end_x
    int n = rand_int(start_x+PIXEL_WIDTH, end_x-PIXEL_WIDTH);

    //se è posizionato male nel pixel controllo se è pari il numero uscito
    if(n%PIXEL_WIDTH != 0)
    {
        //nel caso il pixel non sia pari allora controllo se aumentando ho ancora spazio in cui può stare
        if(n+1 < end_x)
        {
            //se ne ha aumento
            n++;
        }
        else
        {
            //altrimenti decremento
            n--;
        }
    }
    return n;
}
/**
 * funzione che nel nostro caso serve
 * per lo spawn dei coccodrilli iniziali
 * in generale è simile a quello delle piante e
 * serve per generare oggetti in modo casuale a partire
 * da una start_x a una end_x
 * @param index indice del coccodrillo
 * @return posizione X che avrà il coccodrillo
 */
int croc_rand_spawn(int index)
{
    //prendo lo spazio che occuperà un coccodrillo (esempio spawna da 0 a 50)
    int space_per_croc = BOARD_WIDTH / FLOW_START_CROC;
    //trovo lo spazio in eccesso fra di loro(se c'è)
    int extra_space = BOARD_WIDTH - space_per_croc * (FLOW_START_CROC);
    //i coccodrillo centrali avranno gli spazi in più che ci potrebbero avanzare
    int central_croc_space = space_per_croc + extra_space/2;
    //questo coccodrillo può spawnare da start_x fino a end_x
    int start_x = 0, end_x = start_x + space_per_croc - CROC_WIDTH;

    for (int i = 0; i < index; ++i)
    {
        //se un coccodrillo di quelli centrali potrebbe avere un piccolo spazio in più
        if(i == FLOW_START_CROC/2 || i == FLOW_START_CROC/2-1)
        {
            start_x += central_croc_space;
            end_x += central_croc_space;
        }
        else
        {
            start_x += space_per_croc;
            end_x += space_per_croc;
        }
    }

    int n = rand_int(start_x+PIXEL_WIDTH, end_x-PIXEL_WIDTH);
    //se è posizionato male nel pixel controllo se è pari il numero uscito
    if(n%PIXEL_WIDTH != 0)
    {
        //nel caso il pixel non sia pari allora controllo se aumentando ho ancora spazio in cui può stare
        if(n+1 < end_x)
        {
            //se ne ha aumento
            n++;
        }
        else
        {
            n--;
        }
    }
    return n;
}
/**
 * inizio di una nuova manche
 * @param frog rana
 * @param plants array di piante
 * @param flows array di fiumi
 * @param timer timer
 * @param diff difficoltà scelta
 * @param manche numero di manche
 * @param flows_speed matrice [manche][fiume]
 */
void new_manche(Obj *frog , Obj plants[] , Flow flows[] , Timer *timer, Difficulty diff, int manche, float ***flows_speed)
{
    //cronometro rinizia da capo
    timer->chronometer = 0;

    reset_Frog(frog);
    reset_Plants(plants, diff);
    //aggiugiamo un altra manche
    *flows_speed = add_row_to_matrix(*flows_speed, manche, FLOWS);
    reset_Flows(flows, *flows_speed, manche, timer->chronometer, diff.evil_croc_rate);
}
/**
 * rinizializzazione della rana
 * @param frog rana
 */
void reset_Frog(Obj *frog)
{
    frog->pos.x = BOARD_WIDTH/2 - FROG_WIDTH/2;
    frog->pos.y = BOTTOM_SIDEWALK_TOP_Y;

    frog->n_proj = 0;

    for (int i = 0; i < FROG_MAX_PROJ; ++i)
    {
        init_Proj(&frog->proj[i]);
    }
}
/**
 * rinizializzazione delle piante
 * @param plants array di piante
 * @param diff in base alla difficoltà
 */
void reset_Plants(Obj plants[], Difficulty diff)
{
    for (int i = 0; i < diff.plants; ++i)
    {
        plants[i].pos.x = plant_rand_spawn(i, diff.plants);

        plants[i].hp = diff.plants_hp;
        plants[i].n_proj = 0;

        for (int j = 0; j < PLANT_MAX_PROJ; ++j)
        {
            init_Proj(&plants[i].proj[j]);
        }
    }
}
/**
 * rinizializzazione dei fiumi
 * @param flows array dei fiumi
 * @param flow_Speed velocità di ogniuno di essi
 * @param manche numero della manche corrente
 * @param chronometer cronometro
 * @param evil_rate possibilità di spawn cattivi
 */
void reset_Flows(Flow flows[], float **flow_Speed, int manche, float chronometer, float evil_rate)
{
    //ci serve per capire se la velocità appena calcolata è diversa
    //da quelle delle manche vecchie
    bool flag = false;
    //per ogni fiume
    for (int i = 0; i < FLOWS; ++i)
    {
        //controllo se la velocità trovata in questo fiume e diversa da tutte le manche passate
        do
        {
            flag = false;

            //generazione numero casuale compreso tra CROC_MIN_PAUSE e CROC_MAX_PAUSE (0.20 e 0.50)
            flows[i].speed = rand_float(CROC_MIN_PAUSE, CROC_MAX_PAUSE);

            for (int j = 0; j < manche; ++j)
            {
                if(flows[i].speed == flow_Speed[j][i])
                {
                    flag = true;
                }

            }
        } while(flag);
        //assegnamo la nuova speed
        flow_Speed[manche][i] =  flows[i].speed;

        //rinizializiamo tutto dei coccodrilli
        flows[i].n_croc = FLOW_START_CROC;
        for (int j = 0; j < FLOW_MAX_CROC; ++j)
        {
            init_Croc(&flows[i].croc[j]);
            if(j < FLOW_START_CROC)
            {
                generate_Croc(&flows[i].croc[j], flows[i].dir, flows[i].y, chronometer, evil_rate);
                //calcoliamo anche la x randomica
                flows[i].croc[j].pos.x = croc_rand_spawn(j);
            }
        }
    }
}
/**
 * funzione per una collisione qualsiasi fra due oggetti
 * @param pos1 posizione oggetto1
 * @param pos2  posizione oggetto2
 * @param height1 altezza oggetto1
 * @param width1 larghezza oggetto1
 * @param height2 altezza oggetto2
 * @param width2 larghezza oggetto2
 * @return collisione è avvenuta = true altrimenti = false
 */
bool collision (Pos pos1, Pos pos2, int height1, int width1, int height2, int width2)
{
    //collisione verticale o orizzontale
    bool ver_flag = false, or_flag = false;

    for (int i = pos1.y; i < pos1.y + height1; ++i)
    {
        //controllo se una qualsiasi y dell'oggeto 1 è compresa all'interno di una qualsiasi y
        //dell'oggetto 2 nel caso collisione true
        if(pos2.y <= i && i < pos2.y + height2)
        {
            ver_flag = true;
            break;
        }
    }

    for (int i = pos1.x; i < pos1.x + width1 ; ++i)
    {
        //controllo se una qualsiasi X dell'oggeto 1 è compresa all'interno di una qualsiasi X
        //dell'oggetto 2 nel caso collisione true
        if(pos2.x <= i && i < pos2.x + width2  )
        {
            or_flag = true;
            break;
        }
    }

    //se entrambe sono vere allora c'è stata una collisione
    if (or_flag && ver_flag)
    {
        return true;
    }
    else
    {
        return false;
    }
}
/**
 * collisione fra un oggetto ed un proiettile
 * @param obj oggetto che stiamo controllando
 * @param obj_type typo di oggetto che controlliamo
 * @param shooter chi ha sparato
 * @param proj_index indice del proiettile di chi ha sparato
 * @return true se ha colpito qualcosa
 */
bool obj_vs_proj (Obj *obj, Obj_type obj_type, Obj *shooter, int proj_index)
{
    int obj_width, obj_height;
    //in base al tipo di oggetto passato assegnamo una diversa larghezza ed altezza
    switch (obj_type)
    {
        case FROG:
            obj_width = FROG_WIDTH;
            obj_height = FROG_HEIGHT;
            break;
        case PLANT:
            obj_width = PLANT_WIDTH;
            obj_height = PLANT_HEIGHT;
            break;
        default:
            break;
    }

    //controlliamo se l'ggetto collide in qualche modo con il proiettile
    if(collision(obj->pos, shooter->proj[proj_index].pos, obj_height, obj_width, PROJ_HEIGHT, PROJ_WIDTH))
    {
        //se collide cancelliamo il thread del proiettile
        pthread_cancel(shooter->proj[proj_index].pid);
        pthread_join(shooter->proj[proj_index].pid, NULL);
        //abbasssiamo i proiettili dell'oggetto che l'ha sparato
        shooter->n_proj--;
        //e lo rinizializziamo
        init_Proj(&shooter->proj[proj_index]);
        return true;
    }
    else
    {
        return false;
    }
}
/**
 * collisione fra un oggetto e tutti i proiettili di un altro oggetto
 * @param obj oggetto che stiamo controllando
 * @param obj_type tipo di oggetto
 * @param shooter secondo oggetto
 * @return se uno dei tanti proiettili ha colpito l'oggetto1 allora true
 */
bool obj_vs_shooter (Obj *obj, Obj_type obj_type, Obj *shooter)
{
    int shooter_proj;
    //in base al tipo di oggetto passato assegnamo un diverso numero massimo di proiettili
    switch (obj_type)
    {
        case FROG:
            shooter_proj = PLANT_MAX_PROJ;
            break;
        case PLANT:
            shooter_proj = FROG_MAX_PROJ;
            break;
        default:
            break;
    }

    //controllo per ogni proiettile dell'oggetto shooter se si scontra contro l'oggetto1
    for (int i = 0; i < shooter_proj; ++i)
    {
        if(obj_vs_proj (obj, obj_type, shooter, i))
        {
            return true;
        }
    }
    return false;
}
/**
 * collisione fra un proiettile dell'oggetto1 con tutti
 * i proiettili di un oggetto2
 *
 * @param obj1 oggetto1
 * @param obj1_type che tipo è l'oggetto 1
 * @param obj1_proj_index indice del proiettile dell0oggetto1
 * @param obj2 oggetto 2
 * @return
 */
bool obj_proj_vs_obj_all_proj(Obj *obj1, Obj_type obj1_type, int obj1_proj_index, Obj *obj2)
{
    int obj2_proj;

    //in base al tipo di oggetto passato assegnamo un diverso numero massimo di proiettili
    switch (obj1_type)
    {
        case FROG:
            obj2_proj= PLANT_MAX_PROJ;
            break;
        case PLANT:
            obj2_proj = FROG_MAX_PROJ;
            break;
        default:
            break;
    }

    //controllo per ogni proiettile dell'oggetto2
    for (int i = 0; i < obj2_proj ; ++i)
    {
        //controllo ogni volta la collisione fra il primo e tutti gli altri del secondo
        if(collision(obj1->proj[obj1_proj_index].pos,obj2->proj[i].pos,PROJ_HEIGHT, PROJ_WIDTH, PROJ_HEIGHT, PROJ_WIDTH))
        {
            //nel caso ci sia collisione diminuisco ad entrambi i proiettili e cancello i loro threads
            pthread_cancel(obj2->proj[i].pid);
            pthread_join(obj2->proj[i].pid, NULL);

            pthread_cancel(obj1->proj[obj1_proj_index].pid);
            pthread_join(obj1->proj[obj1_proj_index].pid, NULL);

            obj2->n_proj--;
            obj1->n_proj--;

            //gli rinizializzo
            init_Proj(&obj2->proj[i]);
            init_Proj(&obj1->proj[obj1_proj_index]);

            return true;
        }
    }
    return false;
}
/**
 * controllo se la rana è sopra un conccodrillo
 * @param frog posizione della rana
 * @param croc posizione del singolo coccodrillo
 * @return
 */
bool frog_on_croc (Pos frog, Pos croc)
{
    bool ver_flag = false, or_flag = true;

    //se sono nella stessa y....
    if(frog.y == croc.y)
    {
        ver_flag = true;
    }

    //e le x totali della rana sono all'interno delle x totali del coccodrillo
    for (int i = frog.x; i < frog.x + FROG_WIDTH ; ++i)
    {
        //controllo se sei fuori dal coccodrillo
        if( i < croc.x || i > croc.x + CROC_WIDTH - 1 )
        {
            or_flag = false;
            break;
        }
    }

    //se sono veri entrambi sono sopra quel singolo coccodrillo
    if (or_flag && ver_flag)
    {
        return true;
    }
    else
    {
        return false;
    }
}
/**
 * controllo per verificare se la rana è caduta in acqua
 * @param frog rana
 * @param flows array di fiumi
 * @param in_flow_index fiume in cui sono
 * @param on_croc_index in qualche coccodrillo di quel fiume sono
 * @return true se sono in acqua
 */
bool frog_in_water (Obj *frog, Flow flows[], int *in_flow_index, int *on_croc_index)
{
    *in_flow_index = -1;
    *on_croc_index = -1;

    //guardo ogni fiume
    for (int i = 0; i < FLOWS; ++i)
    {
        //se le y corrispondono sono nel fiume i
        if(frog->pos.y == flows[i].y)
        {
            *in_flow_index = i;
            //controllo per ogni coccodrillo se la rana è almeno in uno dei coccodrilli
            for (int j = 0; j < FLOW_MAX_CROC; ++j)
            {
                //se sono in un coccodrillo metto l'indice del coccodrillo in cui sono
                if(frog_on_croc(frog->pos,flows[i].croc[j].pos))
                {
                    *on_croc_index = j;
                }
            }
        }
    }
    //se sono in un fiume e non sono in un coccodrillo allora sono caduto
    if(*in_flow_index != -1 && *on_croc_index == -1)
    {
        //returno che sono caduto
        return true;
    }
    else
    {
        return false;
    }
}
/**
 * collisione fra la rana e le piante
 * e anche fra la rana e i proiettili di una delle piante
 * @param frog rana
 * @param plants array di piante
 * @param n_plants numero di piante
 * @return true se la rana collide con una delle 3/5 piante nel nostro caso o con i proiettili delle piante
 */
bool frog_vs_plants (Obj *frog, Obj plants[], int n_plants)
{
    for (int i = 0; i < n_plants; ++i)
    {
        //controllo se la pianta che sto guardando è viva...
        if(plants[i].hp > DEAD)
        {
            //.. nel caso sia viva controllo se collidono usando collision e nel caso returno true
            if( collision(frog->pos,plants[i].pos,FROG_HEIGHT,FROG_WIDTH,PLANT_HEIGHT,PLANT_WIDTH))
            {
                return true;
            }
        }

        //controllo anche se la rana è stata colpita da un proiettili della pianta
        if( obj_vs_shooter(frog, FROG, &plants[i]) )
        {
            return true;
        }
    }
    return false;
}
/**
 * collisione fra la rana e la tana (sono entrato dentro la tana?)
 * @param frog rana
 * @param holes array delle tane
 * @return true se sono entrato
 */
bool frog_in_hole (Obj *frog, Hole holes[])
{
    //controllo per ogni tana
    for (int i = 0; i < HOLES; ++i)
    {
        //se la x della rana e la y della rana sono uguali alla x e y della tana allora sono dentro una di esse
        if( frog->pos.x == holes[i].pos.x && frog->pos.y == holes[i].pos.y)
        {
            holes[i].reached = true;
            return true;
        }
    }
    return false;
}
/**
 * collisione fra un proiettile della rana ed un coccodrillo
 * @param frog rana
 * @param proj_index indice del proiettile della rana
 * @param croc singolo coccodrillo
 * @return true se c'è una collisione
 */
bool frog_proj_vs_croc (Obj *frog, int proj_index, Croc *croc)
{
    //cotrollo se la x e la y del proiettile sono compresu dentro il coccodrillo
    if(collision(frog->proj[proj_index].pos,croc->pos,PROJ_HEIGHT,PROJ_WIDTH,CROC_HEIGHT,CROC_WIDTH))
    {
        //se sono compresi allora cancello il proiettile
        pthread_cancel(frog->proj[proj_index].pid);
        pthread_join(frog->proj[proj_index].pid, NULL);
        //lo rinizializzo
        init_Proj(&frog->proj[proj_index]);
        (frog->n_proj)--;
        //controllo anche se il coccodrillo è cattivo e nel caso devo farlo diventare buono
        if(croc->role == EVIL)
        {
            croc->role = GOOD;
        }
        return true;
    }
    return false;
}
/**
 * controllo generale se la rana collide con qualcosa
 * @param frog rana
 * @param plants array piante
 * @param flows array dei fiumi
 * @param diff difficoltà
 * @param holes array tane
 * @param in_flow_index fiume in cui sono
 * @param on_croc_index coccodrillo in cui sono
 * @return status win o loose
 */
Status frog_collisions (Obj *frog, Obj plants[], Flow flows[], Difficulty diff, Hole holes[], int *in_flow_index, int *on_croc_index){
    if(frog->pos.y == GARDEN_TOP_Y)
    {
        //se non sono entrato perfettamente nella tanna allora devo perdere 1 vita quindi
        //controllo la collisione con una tana
        if (frog_in_hole(frog, holes))
        {
            return MANCHE_WIN;
        }
        else
        {
            return MANCHE_LOOSE;
        }
    }
    //se cado in acqua devo perdere una vita, uso frog in water per capire se è successo
    if (frog_in_water(frog, flows, in_flow_index, on_croc_index))
    {
        return MANCHE_LOOSE;
    }
    //se ho colpito una pianta oppure un proiettile dalla pianta devo perdere una vita controllo con frog_vs_plants
    if (frog_vs_plants(frog, plants, diff.plants))
    {
        return MANCHE_LOOSE;
    }
    //altrimenti posso continuare a giocare
    return NOT_A_STATUS;
}
/**
 * controlla tutte le collisioni di un proiettile della rana
 * @param frog rana
 * @param index indice del proiettile della rana
 * @param plants array di piante
 * @param flows array dei fiumi
 * @param diff difficoltà
 * @param in_flow_index in che fiume sono
 * @param on_croc_index in che coccodrillo sono
 * @param score punteggio attuale
 */
void frog_proj_collisions (Obj *frog, int index, Obj plants[], Flow flows[], Difficulty diff, int in_flow_index, int on_croc_index, int *score)
{
    Croc_Role temp;
    //in ogni fiume..
    for (int i = 0; i < FLOWS; ++i)
    {
        //..controllo ogni coccodrillo...
        for (int j = 0; j < FLOW_MAX_CROC; ++j)
        {
            //con il seguente controllo evito che il proiettile collida con il coccodrillo su cui si trovava la rana
            //quando è stato sparato, controllo dunque se i è diverso dall'indice del fiume di quel coccodrillo
            //o in caso contrario se j è diverso dall'indice di quel coccodrillo
            if( i != in_flow_index || (i == in_flow_index && j != on_croc_index) )
            {
                //se il coccodrillo ha un ruolo..
                if (flows[i].croc[j].role != NOT_A_ROLE)
                {
                    //controllo che ruolo ha e nel caso o lo facci diventare buono e distruggo il proiettile oppure
                    //distruggo il proiettile e basta
                    temp = flows[i].croc[j].role;
                    if(frog_proj_vs_croc(frog, index, &flows[i].croc[j]))
                    {
                        if(temp == EVIL)
                        {
                            //se era cattivo aumento il punteggio
                            *score += EVIL_CROC_HIT_SCORE;
                        }

                        return;
                    }
                }
            }
        }

    }

    //controllo per ogni pianta...
    for (int i = 0; i < diff.plants; ++i)
    {
        //se ho colpito uno dei suoi proiettili
        if(obj_proj_vs_obj_all_proj(frog, FROG, index, &plants[i]))
        {
            //aumento lo score
            *score += PROJ_KILL_SCORE;
            return;
        }
        //e controllo anche se ho colpito una pianta
        if (obj_vs_proj(&plants[i], PLANT, frog, index))
        {
            //diminuisco la vita della pianta
            plants[i].hp--;
            //aumento il punteggio
            *score += PLANT_HIT_SCORE;
            return;
        }
    }
}
/**
 * controllo se uno dei proiettili della pianta ha colpito qualcosa
 * @param frog rana
 * @param plant pianta singola
 * @param index indice del proiettile della pianta
 * @param score punteggio attuale
 * @return lose se ha colpito la rana
 */
Status plant_proj_collisions (Obj *frog, Obj *plant, int index, int *score)
{
    //controllo se il proiettile ha colpito uno dei proiettili della rana
    if (obj_proj_vs_obj_all_proj(plant, PLANT, index, frog))
    {
        //nel caso aumento lo score
        *score += PROJ_KILL_SCORE;
        return NOT_A_STATUS;
    }
    //controllo se questo proiettile ha colpito la rana
    if (obj_vs_proj(frog, FROG, plant, index))
    {
        return MANCHE_LOOSE;
    }
    return NOT_A_STATUS;
}
/**
 * controllo di un coccodrillo contro tutti
 * i proiettili di una rana
 * @param frog
 * @param flows
 * @param flow_index
 * @param index
 * @param proj_in_flow_index
 * @param proj_on_croc_index
 * @param score
 */
void croc_collisions(Obj *frog, Flow *flows, int flow_index, int index, int proj_in_flow_index[], int proj_on_croc_index[], int *score)
{
    Croc_Role old_role;
    //controllo per ogni proiettile della rna
    for (int i = 0; i < FROG_MAX_PROJ; ++i)
    {
        //se ha una direzione quindi è stato sparato
        if (frog->proj[i].dir != NOT_A_DIR)
        {
            //se il proiettile non è nel fiume in cui è stato sparato e se il proiettile non è nel coccodrillo
            //in cui è stato sparato.....
            if( flow_index != proj_in_flow_index[i] || index != proj_on_croc_index[i] )
            {
                //controllo il ruolo del coccodrillo
                old_role = flows[flow_index].croc[index].role;
                //controllo fra 1 coccodrillo e tutti i proiettili
                if(frog_proj_vs_croc(frog, i, &flows[flow_index].croc[index]))
                {
                    if(old_role == EVIL)
                    {
                        //aumento il punteggio
                        *score += EVIL_CROC_HIT_SCORE;
                    }
                }
            }
        }
    }
}