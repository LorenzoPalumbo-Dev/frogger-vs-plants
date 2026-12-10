//
// Created by pisellon on 25/01/24.
//

#include "menu.h"
/**
 * creazione di tutti i processi
 * @param frog rana
 * @param plants array piante
 * @param flows array fiumi
 * @param timer cronometro
 * @param settings impostazioni attuali
 * @param pipe_fds array della pipe
 */
void create_processes(Obj *frog, Obj plants[], Flow flows[], Timer *timer, Settings settings, int pipe_fds[2])
{
    //creazione della pipe
    if (pipe(pipe_fds) == ERROR)
    {
        _exit(PIPE_ER);
    }
    //creiamo il processo della rana
    frog->pid = fork();
    if(frog->pid == ERROR)
    {
        _exit(FORK_ER);
    }
    else if (frog->pid == CHILD)
    {
        close(pipe_fds[READ]);
        player_process(settings.custom_binds, pipe_fds[WRITE]);

        _exit(ERROR);
    }
    //creiamo i processi delle piante
    for (int i = 0; i < settings.diff.plants; ++i)
    {
        plants[i].pid = fork();
        if(plants[i].pid == ERROR)
        {
            _exit(FORK_ER);
        }
        else if (plants[i].pid == CHILD)
        {
            close(pipe_fds[READ]);
            enemies_process(pipe_fds[WRITE], PLANT, i, settings.diff.proj_speed);

            _exit(ERROR);
        }
    }
    //creiamo i processi dei flussi
    for (int i = 0; i < FLOWS; ++i)
    {
        flows[i].pid = fork();
        if(flows[i].pid == ERROR)
        {
            _exit(FORK_ER);
        }
        else if (flows[i].pid == CHILD)
        {
            close(pipe_fds[READ]);
            enemies_process(pipe_fds[WRITE], FLOW, i, flows[i].speed);

            _exit(ERROR);
        }
    }
    //creiamo i processi dei proiettili della rana e li blocchiamo
    for (int i = 0; i < FROG_MAX_PROJ; ++i)
    {
        frog->proj[i].pid = fork();
        if(frog->proj[i].pid == ERROR)
        {
            _exit(FORK_ER);
        }
        else if (frog->proj[i].pid == CHILD)
        {
            close(pipe_fds[READ]);
            proj_process(pipe_fds[WRITE], FROG_PROJ, 0, i, PROJ_PAUSE_HARD);

            _exit(ERROR);
        }
        else{
            kill(frog->proj[i].pid, SIGSTOP);
        }
    }
    //creiamo i processi dei proiettili della pianta e li blocchiamo
    for (int i = 0; i < settings.diff.plants; ++i)
    {
        for (int j = 0; j < PLANT_MAX_PROJ; ++j)
        {
            plants[i].proj[j].pid = fork();
            if(plants[i].proj[j].pid == ERROR)
            {
                _exit(FORK_ER);
            }
            else if (plants[i].proj[j].pid == CHILD)
            {
                close(pipe_fds[READ]);
                proj_process(pipe_fds[WRITE], PLANT_PROJ, i, j, settings.diff.proj_speed);

                _exit(ERROR);
            }
            else
            {
                kill(plants[i].proj[j].pid, SIGSTOP);
            }
        }
    }
    //creiamo i processi dei coccodrilli e li blocchiamo
    for (int i = 0; i < FLOWS; ++i) {
        for (int j = 0; j < FLOW_MAX_CROC; ++j)
        {
            flows[i].croc[j].pid = fork();
            if( flows[i].croc[j].pid == ERROR)
            {
                _exit(FORK_ER);
            }
            else if ( flows[i].croc[j].pid == CHILD)
            {
                close(pipe_fds[READ]);
                proj_process(pipe_fds[WRITE], CROC, i, j, flows[i].speed);

                _exit(ERROR);
            }
            else if ( j >= FLOW_START_CROC)
            {
                kill(flows[i].croc[j].pid, SIGSTOP);
            }
        }
    }

    //creiamo il processo del timer
    timer->pid = fork();
    if(timer->pid  == ERROR)
    {
        _exit(FORK_ER);
    }
    else if (timer->pid  == CHILD)
    {
        close(pipe_fds[READ]);
        timer_process(pipe_fds[WRITE]);

        _exit(ERROR);
    }
}
/**
 * funzione che ci cosente di mettere in sleep un processo tenendo conto di eventuali interruzioni
 * @param requested_pause
 */
void processes_nanosleep(float requested_pause) {
    struct timespec remaining_pause, pause;
    //trasformiamo la parte intera della pausa in secondi
    pause.tv_sec = (time_t) requested_pause;
    //trasformiamo la parte decimale della pausa in nano secondi
    pause.tv_nsec = (long)((requested_pause - (time_t) requested_pause) * SEC_TO_NANO);
    //continua fino a quando la pausa rimanente è maggiore di 0
    while (pause.tv_sec > 0 || pause.tv_nsec > 0)
    {
        remaining_pause.tv_sec = 0;
        remaining_pause.tv_nsec = 0;
        //funzione che fa la sleep e inoltre se la sleep è stata interrotta restituisce il valore rimanente di quella sleep
        nanosleep(&pause, &remaining_pause);
        //aggiorno la pausa con il valore della pausa rimanente corrente che sarà maggiore di 0 in caso la nanosleep
        //sia stata interrotta prima del suo completamento
        pause.tv_sec = remaining_pause.tv_sec;
        pause.tv_nsec = remaining_pause.tv_nsec;
    }
}
/**
 * cancelliamo tutti i processi creati
 * @param frog rana
 * @param plants piante
 * @param flows flussi
 * @param timer cronometro
 * @param diff difficoltà
 */
void kill_processes(Obj frog , Obj plants[] , Flow flows[] , Timer timer, Difficulty diff)
{
    //cancelliamo il processo della rana
    kill(frog.pid, SIGKILL);
    wait(NULL);
    //cancelliamo i processi dei proiettili della rana
    for (int i = 0; i < FROG_MAX_PROJ; ++i)
    {
        kill(frog.proj[i].pid, SIGKILL);
        wait(NULL);
    }
    //cancelliamo i processi delle piante
    for (int i = 0; i < diff.plants; ++i)
    {
        kill(plants[i].pid,SIGKILL);
        wait(NULL);
        //cancelliamo i processi dei proiettili della pianta
        for (int j = 0; j < PLANT_MAX_PROJ; ++j)
        {
            kill(plants[i].proj[j].pid,SIGKILL);
            wait(NULL);
        }
    }
    //cancelliamo i processi dei fiumi
    for (int i = 0; i < FLOWS; ++i)
    {
        kill(flows[i].pid,SIGKILL);
        wait(NULL);
        //cancelliamo i processi dei coccodrilli del fiume
        for (int j = 0; j < FLOW_MAX_CROC; ++j)
        {
            kill(flows[i].croc[j].pid,SIGKILL);
            wait(NULL);
        }
    }
    //cancelliamo il processo del timer
    kill(timer.pid, SIGKILL);
    wait(NULL);
}
/**
 * funzione che serve a mettere in pausa i processi
 * @param frog rana
 * @param plants array piante
 * @param flows array flussi
 * @param timer cronometro
 * @param diff difficoltà
 * @param signal signal per bloccare / sbloccare
 */
void pause_processes(Obj frog , Obj plants[] , Flow flows[] , Timer timer, Difficulty diff, int signal)
{
    //trasmettiamo a tutti processi attivi il segnale richiesto (SIGSTOP o SIGCONT) per bloccarli o sbloccarli
    kill(frog.pid, signal);

    for (int i = 0; i < FROG_MAX_PROJ; ++i)
    {
        if(frog.proj[i].dir != NOT_A_DIR)
            kill(frog.proj[i].pid, signal);
    }

    for (int i = 0; i < diff.plants; ++i)
    {
        if(plants[i].hp > DEAD)
            kill(plants[i].pid,signal);

        for (int j = 0; j < PLANT_MAX_PROJ; ++j)
        {
            if(plants[i].proj[j].dir != NOT_A_DIR)
                kill(plants[i].proj[j].pid,signal);
        }
    }

    for (int i = 0; i < FLOWS; ++i)
    {
        kill(flows[i].pid,signal);

        for (int j = 0; j < FLOW_MAX_CROC; ++j)
        {
            if(flows[i].croc[j].role != NOT_A_ROLE)
                kill(flows[i].croc[j].pid,signal);
        }
    }

    kill(timer.pid, signal);
}
/**
 *  funzione principarle del nostro progetto, riceve e interpreta i messaggi dei produttori
 * spostamento di tutti gli oggetti,collisioni,pause e molto altro
 * @param frog rana
 * @param plants array delle piante
 * @param flows array dei fiumi
 * @param timer cronometro
 * @param settings  impostazioni
 * @param holes tane
 * @param holes_reached tane raggiunte
 * @param hp_earned vite guadagnate
 * @param score punteggio
 * @param pipe_in
 * @return status vittoria della manche , chiusura del gioco, perdita della manche
 */
Status master(Obj *frog , Obj plants[] , Flow flows[] , Timer *timer, Settings settings, Hole holes[], int *holes_reached, int *hp_earned, int *score, int pipe_in) {
    Status status = NOT_A_STATUS;
    Msg msg;

    //creazione della finestra principale di gioco
    WINDOW *board_win = subwin( stdscr, LINES,BOARD_WIDTH, 0, 0);
    refresh();

    //indice del fiume in cui c'è la rana
    int frog_in_flow_index = -1;
    //indice del coccodrillo in cui è la rana
    int frog_on_croc_index = -1;
    //indice del fiume in cui è stato sparato il proiettile
    int proj_in_flow_index[FROG_MAX_PROJ] = {-1, -1, -1};
    //indice del coccodrillo in cui è la rana ha sparato il proiettile
    int proj_on_croc_index[FROG_MAX_PROJ] = {-1, -1, -1};

    //istante in cui la pianta muore
    float plants_death_time[settings.diff.plants];
    //tempo di respawn della pianta
    float plants_respawn_time[settings.diff.plants];
    //inizializzazione degli array
    for (int i = 0; i < settings.diff.plants; ++i) {
        plants_death_time[i] = -1;
        plants_respawn_time[i] = -1;
    }
    //instante dell'ultimo sparo della rana
    float shoot_time = -1;
    //istante dell'ultimo movimento con suono della rana
    float mov_time = -1;

    int obj_index, proj_index;

    //blocchiamo la musica del menu principale
    system("pkill -f sound_effect/main_menu.wav");
    //riproduciamo la musica di gioco
    system("aplay -q sound_effect/Frogger_ingame.wav > /dev/null 2>&1 &");
    clear();
    refresh();
    //pulizia e stampa dell'area di gioco e dell'interfaccia utente
    print_board(*frog, plants, flows, holes, timer->chronometer, settings.diff,board_win);
    print_ui(timer->chronometer, *score, frog->hp,board_win);
    wrefresh(board_win);

    while (1) {
        status = NOT_A_STATUS;

        //lettura del messaggio dalla pipe
        read(pipe_in, &msg, sizeof(Msg));
        //assegnamo gli indici dell'oggetto mittente del messaggio
        obj_index = msg.id.obj_index;
        proj_index = msg.id.proj_index;

        //a seconda del tipo dell'oggetto mittente, eseguiamo le operazioni opportune
        switch (msg.id.obj_type) {
            case FROG:
                //in caso di messaggio dalla rana (utente)
                switch (msg.msg_type) {
                    //se il messaggio è una richiesta di pause
                    case PAUSE_GAME:
                        //chiamiamo la funzione di pausa
                        status = pause_menu(*frog, plants, flows, *timer, settings,board_win);
                        //e se il gioco è stato chiuso, blocchiamo la musica di gioco e restituiamo CLOSE
                        if(status == CLOSE)
                        {
                            system("pkill -f sound_effect/Frogger_ingame.wav");
                            delwin(board_win);
                            return status;
                        }
                        break;
                    default:
                        //altrimenti usiamo la funzione read frog per eseguire l'azione scelta
                        proj_index = read_frog(msg.msg_type, frog, &shoot_time, &mov_time, timer->chronometer);
                        //se ha sparato un proiettile....
                        if (proj_index != -1) {
                            //gli assegnamo l'indice del fiume in cui si trovava la rana quando ha sparato
                            proj_in_flow_index[proj_index] = frog_in_flow_index;
                            //gli assegnamo l'indice del coccodrillo in cui si torvava la rana quando ha sparato
                            proj_on_croc_index[proj_index] = frog_on_croc_index;
                        }
                        break;
                }
                break;
            case PLANT: //leggiamo il mesaggio della pianta
                read_plant(msg.msg_type, &plants[obj_index]);
                break;
            case FLOW: //leggiamo il messagio del flusso
                read_flow(msg.msg_type, &flows[obj_index], timer->chronometer, settings.diff.evil_croc_rate);
                break;
            case FROG_PROJ: //leggiamo il messaggio del proiettile della rana
                read_proj(msg.msg_type, frog, proj_index);
                break;
            case PLANT_PROJ: //leggiamo il messaggio del proiettile della pianta
                read_proj(msg.msg_type, &plants[obj_index], proj_index);
                break;
            case CROC:
                //controlliamo se la rana è nello stesso fiume del coccodrillo e se è sopra il coccodrillo che ha mandato il messaggio
                if (obj_index == frog_in_flow_index && proj_index == frog_on_croc_index)
                {
                    //allora la spostiamo assieme al coccodrillo
                    read_croc(msg.msg_type, &flows[obj_index], proj_index, timer->chronometer, frog, true);
                }
                else
                {
                    //altrimenti muoviamo solo il coccodrillo
                    read_croc(msg.msg_type, &flows[obj_index], proj_index, timer->chronometer, frog, false);
                }
                break;
            case TIMER: //incrementiamo il timer
                timer->chronometer += TIMER_PAUSE;
                break;
        }
        //controllo delle collisioni
        switch (msg.id.obj_type)
        {
            //se abbiamo mosso un coccodrillo, controlliamo le sue collisioni
            case CROC:
                croc_collisions(frog, flows, obj_index, proj_index, proj_in_flow_index, proj_on_croc_index, score);
                //se la rana non si trovava sopra quel coccodrillo interompiamo i controlli altrimenti controlliamo anche le collisioni della rana.......
                if(obj_index != frog_in_flow_index || (obj_index == frog_in_flow_index && proj_index != frog_on_croc_index) )
                {
                    break;
                }
            case FROG: //....controlliamo le collisioni generali della rana ....
                status = frog_collisions(frog, plants, flows, settings.diff, holes, &frog_in_flow_index, &frog_on_croc_index);
                //se la rana non ha generato un proiettile interrompiamo i controlli altimenti .......
                if(msg.msg_type != GEN_PROJ || proj_index == -1)
                {
                    break;
                }
            case FROG_PROJ: //..... controlliamo le collisioni del proiettile sparato
                if (frog->proj[proj_index].dir != NOT_A_DIR)
                {
                    frog_proj_collisions(frog, proj_index, plants, flows, settings.diff, proj_in_flow_index[proj_index], proj_on_croc_index[proj_index], score);
                }
                break;

            case PLANT_PROJ: //collisioni proiettili delle piante
                if (plants[obj_index].proj[proj_index].dir != NOT_A_DIR)
                {
                    status = plant_proj_collisions(frog, &plants[obj_index], proj_index, score);
                }
                break;
            default:
                break;
        }

        //controllo ogni pianta
        for (int i = 0; i < settings.diff.plants; ++i)
        {
            //se la pianta che sto controllando è morta...
            if (plants[i].hp == DEAD)
            {
                //salvo il secondo in cui è morta
                plants_death_time[i] = timer->chronometer;
                //genero in modo randomico il tempo di respawn
                plants_respawn_time[i] = rand_float(PLANT_MIN_RESPAWN_TIME, PLANT_MAX_RESPAWN_TIME);
                //blocco il suo processo
                kill(plants[i].pid, SIGSTOP);
                //imposto le vite a -1
                plants[i].hp = -1;
            }
            //se la pianta è in attesa di respawnare
            else if(plants[i].hp < DEAD)
            {
                //controllo di quanto il cronometro ha superato l'istante in cui è morta ,
                // e controllo se questo intervallo è >= al tempo di respawn
                if ( timer->chronometer - plants_death_time[i] >= plants_respawn_time[i])
                {
                    //nel caso reimposto a -1 l'istante in cui è morta e il tempo di respawn
                    plants_death_time[i] = -1;
                    plants_respawn_time[i] = -1;
                    //faccio riprendere il processo della pianta
                    kill(plants[i].pid,SIGCONT);
                    //reinizializziamo vite e posizione di spawn
                    plants[i].hp = settings.diff.plants_hp;
                    plants[i].pos.x = plant_rand_spawn(i, settings.diff.plants);
                }
            }
        }

        //se lo score è maggiore di 2500 o di suoi multipli
        if (*score >= ONE_UP_SCORE*(*hp_earned+1))
        {
            //allora la rana guadagna una vita in più se ne ha meno del massimo
            if (frog->hp < FROG_HP)
            {
                //suono annesso
                system("aplay -q sound_effect/1-UP.wav > /dev/null 2>&1 &");
                frog->hp ++;
                (*hp_earned) ++;
            }
        }
        //se il cronometro è scaduto perdi la manche
        if(timer->chronometer >= MANCHE_TIME)
        {
            status = MANCHE_LOOSE;
        }
        //se hai perso la manche perdi DEATH_SCORE
        if(status == MANCHE_LOOSE)
        {
            *score += DEATH_SCORE;
            //non puoi avere meno di 0 punti
            if(*score < 0 )
            {
                *score = 0;
            }
            ///la rana perde una vita
            frog->hp --;
        }
        //se hai vinto la manche
        if(status == MANCHE_WIN)
        {
            //guadagni hole_score points
            *score += HOLE_SCORE;
            //se hai vinto la manche in meno di metà del tempo massimo
            if(timer->chronometer <= MANCHE_TIME/2)
            {
                //guadagni time_bonus_score
                *score += TIME_BONUS_SCORE;
            }
            ///raggiunto una tana
            (*holes_reached)++;
        }
        //puliamo la user interface
        clear_a_bit(LINES-UI_HEIGHT, 0, UI_HEIGHT, UI_WIDTH, board_win);
        //stampiamo l'area di gioco
        print_board(*frog, plants, flows, holes, timer->chronometer, settings.diff,board_win);
        print_ui(timer->chronometer, *score, frog->hp,board_win);
        wrefresh(board_win);
        //se hai perso perso o vinto la manche
        if (status == MANCHE_LOOSE || status == MANCHE_WIN)
        {
            //returniamo lo status e interrompiamo la musica di gioco
            system("pkill -f sound_effect/Frogger_ingame.wav");

            delwin(board_win);

            return status;
        }

    }
}
/**
 * processo dell'utente (rana)
 * @param custom_binds
 * @param pipe_out
 */
void player_process(int custom_binds[], int pipe_out)

{
    int c;
    Msg msg;
    //assegno al thread il suo id
    msg.id.obj_type = FROG;
    msg.id.obj_index = 0;
    msg.id.proj_index = 0;

    while(1)
    {
        //se l'utente non preme nulla passiamo stay
        msg.msg_type = STAY;

        c = custom_input(custom_binds);

        //a seconda di cosa preme l'utente il messaggio sarà diverso
        switch (c)
        {
            case KEY_UP:
                msg.msg_type = MV_UP;
                break;
            case KEY_LEFT:
                msg.msg_type = MV_LEFT;
                break;
            case KEY_DOWN:
                msg.msg_type = MV_DOWN;
                break;
            case KEY_RIGHT:
                msg.msg_type = MV_RIGHT;
                break;
            case ENTER:
                msg.msg_type = GEN_PROJ;
                break;
            case ESC:
                msg.msg_type = PAUSE_GAME;
                break;
            default:
                break;
        }

        write(pipe_out, &msg, sizeof(Msg));
    }
}
/**
 * processo dei nemici (piante e flussi)
 * @param pipe_out
 * @param type tipo dell'oggetto
 * @param index indice dell'oggetto
 * @param proj_speed velocità dei proiettili dell'oggetto
 */
void enemies_process(int pipe_out, Obj_type type, int index, float proj_speed)
{
    Msg msg;
    float pause;
    //assegno al thread il suo id e generiamo il suo seed
    srand(generate_seed());
    msg.id.obj_type = type;
    msg.id.obj_index = index;
    msg.id.proj_index = 0;
    msg.msg_type = GEN_PROJ;
    //generazione del primo coccodrillo del flusso oltre i 4 iniziali
    bool first_croc = true;

    while(1)
    {
        switch (type)
        {
            //le pause sono generate moltiplicando la velocità dei proiettili del nemico per un numero casuale
            //di movimenti compreso tra MIN_PAUSE e MAX_PAUSE
            case PLANT:
                //se l'oggeto è una pianta la pausa per sparare prendera...
                pause = rand_float(proj_speed*PLANT_MIN_PAUSE, proj_speed*PLANT_MAX_PAUSE);
                break;
            case FLOW:
                if(first_croc){
                    //pausa che devono fare i flussi prima della generazione succesiva a quella dei coccodrilli iniziali
                    pause = rand_float((proj_speed)*FLOW_FIRST_MIN_PAUSE, (proj_speed)*FLOW_FIRST_MAX_PAUSE);
                }
                //se l'oggetto sono i flussi la loro pausa per muoversi prendera...
                else{
                    pause = rand_float(proj_speed*FLOW_MIN_PAUSE, proj_speed*FLOW_MAX_PAUSE);
                }
                break;
            default:
                break;
        }

        processes_nanosleep(pause);
        //dopo aver generato il primo coccodrillo, neghiamo la variabile
        if(first_croc){
            first_croc = false;
        }

        write(pipe_out, &msg, sizeof(Msg));

    }
}
/**
 * processo dei proiettili (proiettili e coccodrilli)
 * @param pipe_out
 * @param type tipo dell'oggetto a cui appartiene il proiettile
 * @param shooter_index indice dell'oggetto suddetto
 * @param index indice del proiettile
 * @param proj_speed velocità
 */
void proj_process(int pipe_out, Obj_type type, int shooter_index, int index, float proj_speed)
{
    Msg msg;
    //assegno al thread il suo id
    msg.id.obj_type = type;
    msg.id.obj_index = shooter_index;
    msg.id.proj_index = index;
    msg.msg_type = MV_PROJ;

    while(1)
    {
        //quello che fa questo thread è scrivere nel buffer a intervalli di tempo regolari (proj_speed)
        //questi  intervalli dipendono dalla difficoltà e dal tipo di proiettile
        processes_nanosleep(proj_speed);

        write(pipe_out, &msg, sizeof(Msg));
    }
}
/**
 * processo del timer
 * @param pipe_out
 */
void timer_process (int pipe_out)
{
    Msg msg;
    //assegno al processo il suo id
    msg.id.obj_type = TIMER;
    msg.id.obj_index = 0;
    msg.id.proj_index = 0;
    msg.msg_type = STAY;

    while(1)
    {
        //l'unica cosa che farà questo processo è scrivere nel buffer ogni 0.1 secondi
        processes_nanosleep(TIMER_PAUSE);

        write(pipe_out, &msg, sizeof(Msg));
    }
}
/**
 * lettura del messaggio della rana
 * @param msg messaggio della rana
 * @param frog rana
 * @param shoot_time ultima volta che ha sparato
 * @param mov_time ultima volta che si è mossa e abbiamo riprodotto il suono
 * @param chronometer cronometro attuale
 * @return indice del proiettile sparato dalla rana altrimenti -1
 */
int read_frog(Msg_type msg, Obj *frog, float *shoot_time, float *mov_time, float chronometer)
{
    int shooted_proj = -1;
    //se la rana si è mossa
    if (msg >= MV_UP && msg <= MV_RIGHT)
    {
        //controllo se è passato abbastanza tempo dall'ultimo movimento con suono
        //per riprodurre un'altra volta il suono
        if (*mov_time == -1 || chronometer - *mov_time > FROG_MOV_COOLDOWN)
        {
            *mov_time = chronometer;
            system("aplay -q sound_effect/jump.wav > /dev/null 2>&1 &");
        }
    }

    switch (msg)
    {
        case MV_UP:
            //se si muove sopra controllo che non superi il bordo superiore
            if( frog->pos.y > 0)
            {
                //controllo anche se è in RIVER_TOP_Y (13) quindi il flusso più in alto e nel caso deve saltare
                //di 1 in più perchè la parte inferiore del marciapiede ha grandezza rana + 1
                if (frog->pos.y == RIVER_TOP_Y )
                {
                    frog->pos.y -= FROG_HEIGHT+1;
                }
                else
                {
                    frog->pos.y -= FROG_HEIGHT;
                }
            }
            break;
        case MV_DOWN:
            //se si muove verso il basso devo controllare che non vada sotto il bordo del marciapiede inferiore
            if( frog->pos.y < BOARD_HEIGHT - FROG_HEIGHT)
            {
                //controllo anche se è in TOP_SIDEWALK_TOP_Y+FROG_HEIGHT (8) quindi la parte inferiore del marciapiede
                // e nel caso deve saltare di 1 in più perchè la parte inferiore del marciapiede ha grandezza rana + 1
                if (frog->pos.y == TOP_SIDEWALK_TOP_Y+FROG_HEIGHT)
                {
                    frog->pos.y += FROG_HEIGHT+1;
                }
                else
                {
                    frog->pos.y += FROG_HEIGHT;
                }
            }
            break;
        case MV_LEFT:
            //se mi sposto a sinistra devo controllare di non superare il lato sinistro della board
            if( frog->pos.x > 0)
            {
                frog->pos.x -= PIXEL_WIDTH;
            }
            break;
        case MV_RIGHT:
            //se mi sposto a destra devo controllare di non superare il lato destra della board
            if( frog->pos.x < BOARD_WIDTH - FROG_WIDTH)
            {
                frog->pos.x += PIXEL_WIDTH;
            }
            break;
        case GEN_PROJ:
            //controllo quanto tempo è passato dall'ultima volta che ho sparato....
            if (*shoot_time == -1 || chronometer - *shoot_time >= FROG_SHOT_COOLDOWN)
            {
                //...posso quindi sparare e controllo se ho almeno 1 proiettile disponibile....
                if(frog->n_proj < FROG_MAX_PROJ)
                {
                    //.. se lo ho disponibile aggiorno shoot time , quindi quando ho sparato il proiettile
                    *shoot_time = chronometer;
                    //incremento i proiettili in uso
                    frog->n_proj++;
                    //controllo i proiettili disponibili
                    for (int i = 0; i < FROG_MAX_PROJ; ++i)
                    {
                        //creo il proiettile dandogli una direzione e creando il thread associato ad esso
                        if (frog->proj[i].dir == NOT_A_DIR)
                        {
                            shooted_proj = i;
                            generate_Proj(&frog->proj[i], FROG, frog->pos);
                            kill(frog->proj[i].pid, SIGCONT);
                            break;
                        }
                    }
                }
            }
            break;
        default:
            break;
    }

    //inoltre se ha sparato riproduco il suono dello sparo
    if(msg == GEN_PROJ){
        if (shooted_proj != -1){
            system("aplay -q sound_effect/Frog_shoot.wav > /dev/null 2>&1 &");
        }
    }

    return shooted_proj;
}
/**
 * leggo il messaggio di una pianta
 * @param msg messaggio della pianta
 * @param plant oggetto pianta
 * @param index indice della pianta
 * @return indice del proiettile sparato
 */
int read_plant(Msg_type msg, Obj *plant)
{
    int shooted_proj = -1;

    switch (msg)
    {
        case GEN_PROJ:
            //se la pianta genera un proiettile , controllo se ha spazi liberi per crearlo...
            if(plant->n_proj < PLANT_MAX_PROJ)
            {
                //..aumento il numero di proiettili in uso
                plant->n_proj++;
                //..aumento il numero di proiettili in uso
                for (int i = 0; i < PLANT_MAX_PROJ; ++i)
                {
                    //assegno al proiettile la direzione e salvo l'indice
                    if (plant->proj[i].dir == NOT_A_DIR)
                    {
                        shooted_proj = i;
                        generate_Proj(&plant->proj[i], PLANT, plant->pos);
                        kill(plant->proj[i].pid, SIGCONT);
                        break;
                    }
                }
            }
            break;
        default:
            break;
    }
    //riproduco il suono se ha sparato
    if(msg == GEN_PROJ){
        if (shooted_proj != -1){
            system("aplay -q sound_effect/Plants_shoot.wav > /dev/null 2>&1 &");
        }
    }
    //returno l'indice del proiettile
    return shooted_proj;
}
/**
 * leggo i messaggi dei fiumi
 * @param msg messaggio fiume
 * @param flow fiume
 * @param index indice del fiume
 * @param chronometer tempo di gioco
 * @param evil_rate rate di spawn cattivi
 */

void read_flow(Msg_type msg, Flow *flow, float chronometer, float evil_rate)
{
    switch (msg)
    {
        //se il fiume deve generare un coccodrillo...
        case GEN_PROJ:
            //.. controlla se ci sono spazi disponibili
            if(flow->n_croc < FLOW_MAX_CROC)
            {
                //aumenta i coccodrilli di quel fiume
                flow->n_croc++;
                //scorre tutti i coccodrilli per trovarne uno libero
                for (int i = 0; i < FLOW_MAX_CROC; ++i)
                {
                    //appena lo trova...
                    if (flow->croc[i].role == NOT_A_ROLE)
                    {
                        //.. genera un coccodrilli
                        generate_Croc(&flow->croc[i], flow->dir, flow->y, chronometer, evil_rate);
                        kill(flow->croc[i].pid, SIGCONT);
                        break;
                    }
                }
            }
            break;
        default:
            break;
    }
}
/**
 * leggo un messaggio da un proiettile
 * @param msg messaggio del proiettile
 * @param obj proiettile
 * @param index indice di quel proiettile
 */
void read_proj(Msg_type msg, Obj *obj, int index)
{
    switch (msg)
    {
        case MV_PROJ:
            switch (obj->proj[index].dir)
            {
                //se si muove verso l'alto
                case UP:
                    //controlliamo se non va oltre lo schermo superiore...
                    if (obj->proj[index].pos.y > 0 )
                    {
                        //sottraiamo alla posizione una altezza di proiettile
                        obj->proj[index].pos.y -= PROJ_HEIGHT;
                    }
                    //.. nel caso lo cancelliamo
                    else
                    {
                        kill(obj->proj[index].pid, SIGSTOP);
                        init_Proj(&obj->proj[index]);
                        obj->n_proj--;
                    }
                    break;
                case DOWN:
                    //se si muove verso il basso
                    //controlliamo se non va oltre lo schermo inferiore...
                    if (obj->proj[index].pos.y < BOARD_HEIGHT - PROJ_HEIGHT)
                    {
                        //aggiungiamo alla posizione una altezza di proiettile
                        obj->proj[index].pos.y += PROJ_HEIGHT;
                    }
                        //.. nel caso lo cancelliamo
                    else
                    {
                        kill(obj->proj[index].pid, SIGSTOP);
                        init_Proj(&obj->proj[index]);
                        obj->n_proj--;
                    }
                    break;
                default:
                    break;
            }
            break;
        default:
            break;
    }
}
/**
 * leggiamo i messaggi di un coccodrillo
 * @param msg messaggio del coccodrillo
 * @param flow fiume del coccodrillo
 * @param index indice del coccodrillo
 * @param chronometer tempo di gioco
 * @param frog rana
 * @param mv_frog se è sopra il coccodrillo va mossa
 */
void read_croc(Msg_type msg, Flow *flow, int index, float chronometer,  Obj *frog, bool mv_frog)
{
    switch (msg)
    {
        case MV_PROJ:
            //se si sta muovendo
            //controlliamo il ruolo , se è cattivo e il cronometro ha superato il vanish time..
            if(flow->croc[index].role == EVIL && chronometer >= flow->croc[index].vanish_time)
            {
                //.. allora il coccodrillo deve scomparire , cancelliamo il tread e liberiamo uno spazio
                kill( flow->croc[index].pid, SIGSTOP);
                init_Croc(&flow->croc[index]);
                flow->n_croc--;
            }
            else
            {
                //se non è cattivo controlliamo dove si deve muovere il coccodrillo
                switch (flow->croc[index].dir)
                {
                    case LEFT:
                        //se si muove a sinistra controlliamo che non esca dallo schermo a sinistra
                        if (flow->croc[index].pos.x > 0 - CROC_WIDTH)
                        {
                            //sottraiamo per muoverlo
                            flow->croc[index].pos.x -= PIXEL_WIDTH;
                        }
                        else
                            //altrimenti se è uscito dallo schermo lo cancelliamo e liberiamo uno spazio
                        {
                            kill( flow->croc[index].pid, SIGSTOP);
                            init_Croc(&flow->croc[index]);
                            flow->n_croc--;
                        }
                        ///se mv_frog è true , quindi la rana è sopra va spostata anche la rana insime al coccodrillo
                        if(mv_frog)
                        {
                            if( frog->pos.x > 0)
                            {
                                frog->pos.x -= PIXEL_WIDTH;
                            }
                        }
                        break;
                    case RIGHT:
                        //se si muove a destra controlliamo che non esca dallo schermo a destra
                        if (flow->croc[index].pos.x < BOARD_WIDTH)
                        {
                            //sommiamo per muoverlo
                            flow->croc[index].pos.x += PIXEL_WIDTH;
                        }
                        else
                            //altrimenti se è uscito dallo schermo lo cancelliamo e liberiamo uno spazio
                        {
                            kill(flow->croc[index].pid, SIGSTOP);
                            init_Croc(&flow->croc[index]);
                            flow->n_croc--;
                        }
                        ///se mv_frog è true , quindi la rana è sopra va spostata anche la rana insime al coccodrillo
                        if(mv_frog)
                        {
                            if( frog->pos.x < BOARD_WIDTH - FROG_WIDTH)
                            {
                                frog->pos.x += PIXEL_WIDTH;
                            }
                        }
                        break;
                    default:
                        break;
                }
            }

            break;
        default:
            break;
    }

}