//
// Created by pisellon on 25/01/24.
//

#include "menu.h"
//dichiarazione delle variabili di gestione del buffer
Buffer buffer;
sem_t empty;
sem_t full;
pthread_mutex_t producers_mutex;
//variabili di gestione della pausa
bool enable_pause = false;
sem_t pause_semaphore;
pthread_mutex_t pause_mutex;
//dichiarazione degli argomenti da passare ai thread alla loro creazione
Thread_arg frog_arg;
Thread_arg frog_proj_arg [FROG_MAX_PROJ];
Thread_arg plants_arg[PLANTS_HARD];
Thread_arg plants_proj_arg[PLANTS_HARD][PLANT_MAX_PROJ];
Thread_arg flows_arg[FLOWS];
Thread_arg croc_arg[FLOWS][FLOW_MAX_CROC];
Thread_arg timer_arg;

/**
 * inizializzazione degli argument del thread
 * @param flows array fiumi
 * @param settings impostaziooni custom
 */
void init_thread_arg(Flow flows[], Settings settings)
{
    //inizializzazione arg rana e custom binds
    frog_arg.id.obj_type = FROG;
    frog_arg.id.obj_index = 0;
    frog_arg.id.proj_index = 0;
    frog_arg.speed = 0;

    for (int i = 0; i < CUSTOM_BINDS; ++i)
    {
        frog_arg.custom_binds[i] = settings.custom_binds[i];
    }

    //inizializzazione arg dei fiumi
    for (int j = 0; j < FROG_MAX_PROJ; ++j)
    {
        frog_proj_arg[j].id.obj_type = FROG_PROJ;
        frog_proj_arg[j].id.obj_index = 0;
        frog_proj_arg[j].id.proj_index = j;
        frog_proj_arg[j].speed = PROJ_PAUSE_HARD;
    }

    //inizializzazione arg piante e arg proiettili delle piante
    for (int i = 0; i < settings.diff.plants; ++i)
    {
        plants_arg[i].id.obj_type = PLANT;
        plants_arg[i].id.obj_index = i;
        plants_arg[i].id.proj_index = 0;
        plants_arg[i].speed = settings.diff.proj_speed;
        for (int j = 0; j < PLANT_MAX_PROJ; ++j)
        {
            plants_proj_arg[i][j].id.obj_type = PLANT_PROJ;
            plants_proj_arg[i][j].id.obj_index = i;
            plants_proj_arg[i][j].id.proj_index = j;
            plants_proj_arg[i][j].speed = settings.diff.proj_speed;
        }
    }

    //inizializzazione arg fiumi e coccodrilli del fiume
    for (int i = 0; i < FLOWS; ++i)
    {
        flows_arg[i].id.obj_type = FLOW;
        flows_arg[i].id.obj_index = i;
        flows_arg[i].id.proj_index = 0;
        flows_arg[i].speed = flows[i].speed;
        for (int j = 0; j < FLOW_MAX_CROC; ++j)
        {
            croc_arg[i][j].id.obj_type = CROC;
            croc_arg[i][j].id.obj_index = i;
            croc_arg[i][j].id.proj_index = j;
            croc_arg[i][j].speed = flows[i].speed;
        }

    }

    //inizializzazione arg timer
    timer_arg.id.obj_type = TIMER;
    timer_arg.id.obj_index = 0;
    timer_arg.id.proj_index = 0;
    timer_arg.speed = TIMER_PAUSE;
}
/**
 * mette in pausa tutti i thread
 * @param pause true se vogliamo bloccare i thread
 */
void pause_enabler(bool pause)
{
    //blocchiamo accesso al mutex
    pthread_mutex_lock(&pause_mutex);
    //cambiamo la varibile di pausa globale
    enable_pause = pause;
    //sblocchiamo accesso al mutex
    pthread_mutex_unlock(&pause_mutex);
}
/**
 * segnale asincrono utilizzato per bloccare i thread durante la pausa
 */
void sigusr1_handler(int signo)
{
    //tentiamo di acquisire il semaforo, che sarà già in possesso del thread principale, bloccandoci
    sem_wait(&pause_semaphore);
    //una volta rilasciato dal thread principale e acquisito da noi sbloccandoci, lo rilasciamo
    sem_post(&pause_semaphore);
}
/**
 * scrittura del buffer
 * @param msg scrittura del messaggio
 */
void write_buffer(Msg msg)
{
    //decrementiamo il semaforo degli elementi vuoti
    sem_wait(&empty);

    //in scrittura blocchiamo il mutex
    pthread_mutex_lock(&producers_mutex);
    //scriviamo il messaggio sul buffer
    buffer.array[buffer.write].msg_type = msg.msg_type;
    buffer.array[buffer.write].id.obj_type = msg.id.obj_type;
    buffer.array[buffer.write].id.obj_index = msg.id.obj_index;
    buffer.array[buffer.write].id.proj_index = msg.id.proj_index;
    //modulo che serve per aggiornare indice di scrittura
    buffer.write = (buffer.write + 1) % BUFFER_DIM;
    //sblocchiamo il mutex
    pthread_mutex_unlock(&producers_mutex);

    //incrementiamo il semaforo degli elementi pieni
    sem_post(&full);
}
/**
 * lettura del buffer
 * @param msg lettura del messaggio
 */
void read_buffer(Msg *msg)
{
    //decrementiamo il semaforo degli elementi pieni
    sem_wait(&full);
    //leggiamo il buffer e lo assegnamo al messaggio
    msg->msg_type  = buffer.array[buffer.read].msg_type ;
    msg->id.obj_type  = buffer.array[buffer.read].id.obj_type;
    msg->id.obj_index  = buffer.array[buffer.read].id.obj_index;
    msg->id.proj_index  = buffer.array[buffer.read].id.proj_index;
    //modulo che serve per aggiornare indice di lettura
    buffer.read = (buffer.read + 1) % BUFFER_DIM;
    //incrementiamo il semaforo degli elementi vuoti
    sem_post(&empty);
}
/**
 * creazione di tutti i therad
 * @param frog rana
 * @param plants array piante
 * @param flows array fiumi
 * @param timer cronometro
 * @param diff difficoltà
 */
void create_threads(Obj *frog, Obj plants[], Flow flows[], Timer *timer, Difficulty diff)
{
    //resettiamo la variabile globale della pausa a false
    pause_enabler(false);

    //iniziallizzazione del semaforo di pausa
    if (sem_init(&pause_semaphore, 0, 1) == ERROR)
    {
        exit(SEM_ER);
    }
    //iniziallizzazione del mutex di pausa
    pthread_mutex_init(&pause_mutex,NULL);

    //inziziallizzazione degli indici del buffer
    buffer.read=0;
    buffer.write=0;

    //iniziallizzazione del semaforo che tiene conto degli elementi vuoti del buffer
    if(sem_init(&empty, 0, BUFFER_DIM) == ERROR)
    {
        exit(SEM_ER);
    }
    //iniziallizzazione del semaforo che tiene conto degli elemtni pieni del buffer
    if(sem_init(&full,0,0) == ERROR)
    {
        exit(SEM_ER);
    }

    //inizializzazione del mutex per la scrittura sul buffer
    pthread_mutex_init(&producers_mutex, NULL);

    //creazione thread della rana
    if (pthread_create(&frog->pid, NULL, &player_thread,  (void*) &frog_arg) != 0)
    {
        exit(THREAD_ER);
    }

    //creazione thread delle piante
    for(int i = 0; i < diff.plants; ++i)
    {
        if(pthread_create(&plants[i].pid, NULL, &enemies_thread, (void*) &plants_arg[i]) != 0)
        {
            exit(THREAD_ER);
        }
    }

    //creazione thread dei fiumi
    for (int i = 0; i < FLOWS; ++i)
    {
        if(pthread_create(&flows[i].pid, NULL, &enemies_thread, (void*) &flows_arg[i]) != 0)
        {
            exit(THREAD_ER);
        }
        //creazione thread dei coccodrilli del fiume
        for (int j = 0; j < FLOW_START_CROC ; ++j)
        {
            if(pthread_create(&flows[i].croc[j].pid, NULL, &proj_thread, (void*) &croc_arg[i][j]) != 0)
            {
                exit(THREAD_ER);
            }
        }
    }

    //creazione thread del timer
    if(pthread_create(&timer->pid, NULL, &timer_thread, (void*) &timer_arg)!=0)
    {
        exit(THREAD_ER);
    }
}
/**
 * funzione che ci cosente di mettere in sleep un thread tenendo conto di eventuali interruzioni
 * @param requested_pause
 */
void threads_nanosleep(float requested_pause)
{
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
 * cancelliamo tutti i thread creati
 * @param frog rana
 * @param plants array delle piante
 * @param flows array dei fiumi
 * @param timer cronometro
 * @param diff difficicoltà
 */
void cancel_threads (Obj *frog, Obj plants[], Flow flows[], Timer *timer, Difficulty diff)
{
    //cancelliamo il thread della rana
    pthread_cancel(frog->pid);
    pthread_join(frog->pid, NULL);

    //cancelliamo i threads dei proiettili attivi della rana
    for (int i = 0; i < FROG_MAX_PROJ; ++i)
    {
        if(frog->proj[i].dir != NOT_A_DIR)
        {
            pthread_cancel(frog->proj[i].pid);
            pthread_join(frog->proj[i].pid, NULL);
        }

    }

    //cancelliamo i thread delle piante
    for (int i = 0; i < diff.plants ; ++i)
    {
        //cancelliamo i threads della pianta se la pianta è viva
        if(plants[i].hp > DEAD){
            pthread_cancel(plants[i].pid);
            pthread_join(plants[i].pid, NULL);
        }

        //cancelliamo i threads dei proiettili della pianta se hanno una direzione
        for (int j = 0; j < PLANT_MAX_PROJ; ++j)
        {
            if(plants[i].proj[j].dir != NOT_A_DIR)
            {
                pthread_cancel(plants[i].proj[j].pid);
                pthread_join(plants[i].proj[j].pid, NULL);
            }

        }

    }

    //cancelliamo i threads dei fiumi
    for (int i = 0; i < FLOWS ; ++i)
    {
        //cancelliamo i threads dei fiumi
        pthread_cancel(flows[i].pid);
        pthread_join(flows[i].pid, NULL);
        //cancelliamo i threads dei coccodrilli del fiume se sono attivi
        for (int j = 0; j < FLOW_MAX_CROC; ++j)
        {
            if(flows[i].croc[j].role != NOT_A_ROLE)
            {
                pthread_cancel(flows[i].croc[j].pid);
                pthread_join(flows[i].croc[j].pid, NULL);
            }

        }

    }

    //cancelliamo il thread del timer
    pthread_cancel(timer->pid);
    pthread_join(timer->pid, NULL);

    //distruggiamo tutti i semafori e i mutex
    sem_destroy(&pause_semaphore);
    pthread_mutex_destroy(&pause_mutex);

    sem_destroy(&empty);
    sem_destroy(&full);
    pthread_mutex_destroy(&producers_mutex);
}
/**
 * funzione che serve a mettere in pausa i thread
 * @param frog rana
 * @param plants array piante
 * @param flows array flussi
 * @param timer cronometro
 * @param diff difficoltà
 * @param signal signal per bloccare / sbloccare
 */
void pause_threads(Obj frog , Obj plants[] , Flow flows[] , Timer timer, Difficulty diff, int signal)
{
    //se passiamo come signal STOP = 0
    if(signal == STOP)
    {
        //Acquisiamo il semaforo di pausa
        sem_wait(&pause_semaphore);

        //mandiamo ai thread della rana attivi il SIGUSR1 che li bloccherà
        for (int i = 0; i < FROG_MAX_PROJ; ++i)
        {
            if(frog.proj[i].dir != NOT_A_DIR)
                pthread_kill(frog.proj[i].pid, SIGUSR1);
        }

        //mandiamo ai thread delle piante attivi il SIGUSR1 che li bloccherà
        for (int i = 0; i < diff.plants; ++i)
        {
            //se le piante sono vive
            //allora possiamo bloccare i loro thread con SIGUSR1
            if(plants[i].hp > DEAD)
                pthread_kill(plants[i].pid,SIGUSR1);
            ///mandiamo ai thread dei proiettili delle piante attivi il SIGUSR1 che li bloccherà
            for (int j = 0; j < PLANT_MAX_PROJ; ++j)
            {
                if(plants[i].proj[j].dir != NOT_A_DIR)
                    pthread_kill(plants[i].proj[j].pid,SIGUSR1);
            }
        }

        //per ogni fiume....
        for (int i = 0; i < FLOWS; ++i)
        {
            //blocchiamo il suo thread usando SIGUSR1
            pthread_kill(flows[i].pid,SIGUSR1);

            //controlliamo anche quali coccodrilli sono attivi e nel caso li blocchiamo con la SIGUSR1
            for (int j = 0; j < FLOW_MAX_CROC; ++j)
            {
                if(flows[i].croc[j].role != NOT_A_ROLE)
                    pthread_kill(flows[i].croc[j].pid,SIGUSR1);
            }
        }

        //blocchiamo anche il timer allo stesso modo
        pthread_kill(timer.pid, SIGUSR1);
    }
    //se la signal è CONT = 1
    else if (signal == CONT)
    {
        ///impostiamo la varibialie globale a false di nuovo
        pause_enabler(false);
        //e rilasciamo il semaforo di pausa
        sem_post(&pause_semaphore);
    }
}
/**
 * funzione principarle del nostro progetto, riceve e interpreta i messaggi dei produttori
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
 * @return status vittoria della manche , chiusura del gioco, perdita della manche
 */
Status master(Obj *frog , Obj plants[] , Flow flows[] , Timer *timer, Settings settings, Hole holes[], int *holes_reached, int *hp_earned, int *score)
{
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
    for (int i = 0; i < settings.diff.plants; ++i)
    {
        plants_death_time[i] = -1;
        plants_respawn_time[i] = -1;
    }
    //istante dell'ultimo sparo della rana
    float shoot_time = -1;
    //istante dell'ultimo movimento con suono della rana
    float mov_time = -1;

    int obj_index, proj_index;
    //blocchiamo la musica del menu principale
    system("pkill -f sound_effect/main_menu.wav");
    //facciamo partire la musica di gioco
    system("aplay -q sound_effect/Frogger_ingame.wav > /dev/null 2>&1 &");

    clear();
    refresh();
    //stampiamo la board di gioco e la User interface
    print_board(*frog, plants, flows, holes, timer->chronometer, settings.diff,board_win);
    print_ui(timer->chronometer, *score, frog->hp,board_win);
    wrefresh(board_win);

    while (1)
    {
        status = NOT_A_STATUS;

        ///leggiamo il messaggio dal buffer
        read_buffer(&msg);
        //assegnamo gli indice dell'oggetto mittente del messaggio
        obj_index = msg.id.obj_index;
        proj_index = msg.id.proj_index;

        //a seconda del tipo dell'oggetto mittente....
        switch (msg.id.obj_type)
        {
            //..se era la rana....
            case FROG:
                switch (msg.msg_type)
                {
                    //..se ha premuto la pausa mettiamo il gioco in pausa
                    case PAUSE_GAME:
                        status = pause_menu(*frog, plants, flows, *timer, settings,board_win);
                        //nel caso preme quit allora fermiamo la musica e returniamo close
                        if(status == CLOSE)
                        {
                            system("pkill -f sound_effect/Frogger_ingame.wav");
                            delwin(board_win);
                            return status;
                        }
                        break;

                    default: //altrimenti usiamo la funzione read frog per eseguire l'azione scelta
                        proj_index = read_frog(msg.msg_type, frog, &shoot_time, &mov_time, timer->chronometer);
                        //se ha sparato un proiettile....
                        if (proj_index != -1)
                        {
                            //gli assegnamo l'indice del fiume in cui si trovava la rana quando ha sparato
                            proj_in_flow_index[proj_index] = frog_in_flow_index;
                            //gli assegnamo l'indice del coccodrillo in cui si torvava la rana quando ha sparato
                            proj_on_croc_index[proj_index] = frog_on_croc_index;
                        }
                        break;
                }
                break;
            case PLANT: //leggiamo il mesaggio della pianta
                read_plant(msg.msg_type, &plants[obj_index], obj_index);
                break;
            case FLOW: //leggiamo il messaggio del flusso
                read_flow(msg.msg_type, &flows[obj_index], obj_index, timer->chronometer, settings.diff.evil_croc_rate);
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
            case CROC:
                //se abbiamo mosso un coccodrillo controlliamo le sue collisioni
                croc_collisions(frog, flows, obj_index, proj_index, proj_in_flow_index, proj_on_croc_index, score);
                //se la rana non si trovava sopra quel coccodrillo interrompiamo i controlli altrimenti controlliamo anche le collisioni della rana.......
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
                //cancello il suo thread
                pthread_cancel(plants[i].pid);
                pthread_join(plants[i].pid, NULL);
                //imposto le vite a -1
                plants[i].hp = -1;
            }
            //se la pianta è in attesa di respawnare...
            else if(plants[i].hp < DEAD)
            {
                //controllo di quanto il cronometro ha superato l'istante in cui è morta ,
                // e controllo se questo intervallo è >= al tempo di respawn
                if ( timer->chronometer - plants_death_time[i] >= plants_respawn_time[i])
                {
                    //nel caso reimposto a -1 l'istante in cui è morta
                    plants_death_time[i] = -1;
                    //reimposto a -1 l'istante randomico in cui dovrà respawnare
                    plants_respawn_time[i] = -1;
                    //ricreaiamo il thread della pianta
                    if(pthread_create(&plants[i].pid, NULL, (void *(*)(void *)) &enemies_thread, &plants_arg[i])!=0)
                    {
                        exit(THREAD_ER);
                    }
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
 * thread della rana
 * @param thread_arg
 * @return messaggio dell'azione scelta dall'utente
 */
void *player_thread(void *thread_arg)
{
    Thread_arg *arg = (Thread_arg*) thread_arg;
    //signal per bloccare il thread in caso di pausa
    signal(SIGUSR1, sigusr1_handler);

    int c;
    Msg msg;
    //assegno al thread il suo id
    msg.id.obj_type = arg->id.obj_type;
    msg.id.obj_index = arg->id.obj_index;
    msg.id.proj_index = arg->id.proj_index;

    while(1)
    {
        if(!enable_pause)
        {
            //se l'utente non preme nulla passiamo stay
            msg.msg_type = STAY;

            //questo serve a rendere il thread cancellabile durante la getch perchè la getch non è sempre
            // considerata come un punto di cancellazione nello standard POSIX
            pthread_setcanceltype(PTHREAD_CANCEL_ASYNCHRONOUS, NULL);

            c = custom_input(arg->custom_binds);

            //facciamo tornare il thread cancellabile solo nei punti di cancellazione
            pthread_setcanceltype(PTHREAD_CANCEL_DEFERRED, NULL);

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
                    //mette la variabile di pausa globale a true cosi da bloccare tutti i thread
                    pause_enabler(true);
                    break;
                default:
                    break;
            }

            write_buffer(msg);
        }

    }
}
/**
 * thread inerente ad ogni nemico della rana (piante e flussi)
 * @param thread_arg
 * @return
 */
void *enemies_thread(void *thread_arg)
{
    Thread_arg *arg = (Thread_arg*) thread_arg;
    //predispongo il thread alla ricezione del segnale di pausa
    signal(SIGUSR1, sigusr1_handler);

    Msg msg;
    float pause;
    //assegno al thread il suo id e generiamo il suo seed
    srand(generate_thread_seed());
    msg.id.obj_type = arg->id.obj_type;
    msg.id.obj_index = arg->id.obj_index;
    msg.id.proj_index = arg->id.proj_index;
    msg.msg_type = GEN_PROJ;

    //generazione del primo coccodrillo del flusso oltre i 4 iniziali
    bool first_croc = true;

    while(1)
    {
        if(!enable_pause)
        {
            switch (arg->id.obj_type)
            {
                //le pause sono generate moltiplicando la velocità dei proiettili del nemico per un numero casuale
                //di movimenti compreso tra MIN_PAUSE e MAX_PAUSE
                case PLANT:
                    //se l'oggeto è una pianta la pausa per sparare prendera...
                    pause = rand_float(arg->speed*PLANT_MIN_PAUSE, arg->speed*PLANT_MAX_PAUSE);
                    break;
                case FLOW:
                    if(first_croc)
                    {
                        //pausa che devono fare i flussi prima della generazione succesiva a quella dei coccodrilli iniziali
                        pause = rand_float((arg->speed)*FLOW_FIRST_MIN_PAUSE, (arg->speed)*FLOW_FIRST_MAX_PAUSE);
                    }
                    //se l'oggetto sono i flussi la loro pausa per muoversi prendera...
                    else
                    {
                        pause = rand_float(arg->speed*FLOW_MIN_PAUSE, arg->speed*FLOW_MAX_PAUSE);
                    }
                    break;
                default:
                    break;
            }

            threads_nanosleep(pause);
            //dopo aver generato il primo coccodrillo, neghiamo la variabile
            if(first_croc)
            {
                first_croc = false;
            }

            write_buffer(msg);

        }
    }
}
/**
 * thread dei proiettili (proiettili e coccodrilli)
 * @param thread_arg
 * @return il messaggio MV_PROJ
 */
void *proj_thread(void *thread_arg)
{
    Thread_arg *arg = (Thread_arg*) thread_arg;
    //predispongo il thread alla ricezione del segnale di pausa
    signal(SIGUSR1, sigusr1_handler);

    Msg msg;
    //assegno al thread il suo id
    msg.id.obj_type = arg->id.obj_type;
    msg.id.obj_index = arg->id.obj_index;
    msg.id.proj_index = arg->id.proj_index;
    msg.msg_type = MV_PROJ;

    while(1)
    {
        //quello che fa questo thread è scrivere nel buffer a intervalli di tempo regolari (arg->speed)
        //questi  intervalli dipendono dalla difficoltà e dal tipo di proiettile
        if(!enable_pause)
        {
            threads_nanosleep(arg->speed);

            write_buffer(msg);
        }
    }
}
/**
 * thread del timer
 * @param thread_arg
 * @return returna il messaggio TIMER
 */
void *timer_thread(void *thread_arg)
{
    Thread_arg *arg = (Thread_arg*) thread_arg;
    //predispongo il thread alla ricezione del segnale di pausa
    signal(SIGUSR1, sigusr1_handler);

    Msg msg;
    //assegno al thread il suo id
    msg.id.obj_type = arg->id.obj_type;
    msg.id.obj_index = arg->id.obj_index;
    msg.id.proj_index = arg->id.proj_index;
    msg.msg_type = STAY;

    while(1)
    {
        //l'unica cosa che farà questo thread è scrivere nel buffer ogni 0.1 secondi (arg->speed)
        if(!enable_pause)
        {
            threads_nanosleep(arg->speed);

            write_buffer(msg);
        }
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
                            if(pthread_create(&frog->proj[i].pid, NULL, (void *(*)(void *)) &proj_thread,  &frog_proj_arg[i])!=0)
                            {
                                exit(THREAD_ER);
                            }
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
    if(msg == GEN_PROJ)
    {
        if (shooted_proj != -1)
        {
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
int read_plant(Msg_type msg, Obj *plant, int index)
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
                //scorro i proiettili
                for (int i = 0; i < PLANT_MAX_PROJ; ++i)
                {
                    //assegno al proiettile la direzione e salvo l'indice
                    if (plant->proj[i].dir == NOT_A_DIR)
                    {
                        shooted_proj = i;
                        generate_Proj(&plant->proj[i], PLANT, plant->pos);
                        if(pthread_create(&plant->proj[i].pid, NULL, (void *(*)(void *)) &proj_thread,  &plants_proj_arg[index][i])!=0)
                        {
                            exit(THREAD_ER);
                        }
                        break;
                    }
                }
            }
            break;
        default:
            break;
    }

    //riproduco il suono se ha sparato
    if(msg == GEN_PROJ)
    {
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
void read_flow(Msg_type msg, Flow *flow, int index, float chronometer, float evil_rate)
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
                        if(pthread_create(&flow->croc[i].pid, NULL, &proj_thread,  (void* ) &croc_arg[index][i]))
                        {
                            exit(THREAD_ER);
                        }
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
                    else
                    //.. nel caso lo cancelliamo
                    {
                        pthread_cancel(obj->proj[index].pid);
                        pthread_join(obj->proj[index].pid, NULL);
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
                        pthread_cancel(obj->proj[index].pid);
                        pthread_join(obj->proj[index].pid, NULL);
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
 * @param mv_frog true se è sopra il coccodrillo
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
                pthread_cancel(flow->croc[index].pid);
                pthread_join(flow->croc[index].pid, NULL);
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
                            pthread_cancel(flow->croc[index].pid);
                            pthread_join(flow->croc[index].pid, NULL);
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
                            pthread_cancel(flow->croc[index].pid);
                            pthread_join(flow->croc[index].pid, NULL);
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