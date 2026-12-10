//
// Created by pisellon on 25/01/24.
//

#include "menu.h"

extern Sprites_file_info title, buttons, selected_buttons, guide, endgame, numbers, words, life, binds;
extern int frog_sprite[FROG_HEIGHT][FROG_WIDTH], plant_sprite [PLANT_HEIGHT][PLANT_WIDTH], croc_sprite [CROC_HEIGHT][CROC_WIDTH],
        evil_croc_sprite [CROC_HEIGHT][CROC_WIDTH], vanishing_croc_sprite [CROC_HEIGHT][CROC_WIDTH];

/**
 * Questa funzione si occupa di gestire un generale menu orizzontale
 * @param first_button bottone da qui partiamo all'interno del file buttons , primo a sinistra
 * @param last_button ultimo bottone a destra che stampiamo
 * @param selected  bottone da cui partiremo , questo verrà preso da buttons_selected
 * @param exit_button verifica se vogliamo il bottone per tornare indietro
 * @param y altezza iniziale della stampa
 * @param win window in cui stamparlo
 * @param custom_bind bottoni personalizzati
 * @return
 */
Buttons horizontal_menu(Buttons first_button, Buttons last_button, Buttons selected, bool exit_button, int y, WINDOW *win,int custom_bind[])
{
    int c;

    ///stampa dei tre bottoni
    print_horizontal_menu(first_button, last_button, selected, y, MENU_GREEN_BORDERS, win);

    //se true allora abbiamo il tasto per tornare indietro
    if(exit_button)
    {
        print_exit_button(selected, win);
    }
    wrefresh(win);

    nodelay(stdscr, true);
    while(1)
    {
        ///controllo se la musica è finita e la faccio ripartire
        if (system("pgrep -x aplay > /dev/null") != 0)
        {
            system("aplay -q sound_effect/main_menu.wav > /dev/null 2>&1 &");
        }

        ///mappatura dell'input
        c = custom_input(custom_bind);

        ///3 case , con q si quitta , con freccia sinistra si decrementa selected e si va nel tasto a sinista ,  con freccia destra si incrementa e si va a destra
        switch(c)
        {
            case KEY_LEFT:

                if (selected > first_button)
                {
                    selected--;
                }
                break;

            case KEY_RIGHT:

                if (selected < last_button)
                {
                    selected++;
                }
                break;

            case ESC:
            case 'q':
                if(exit_button)
                {
                    selected = EXIT;
                }
                break;

            default:
                break;
        }

        switch (c)
        {
            case KEY_LEFT:
            case KEY_RIGHT:
                //puliamo il vecchio menu
                clear_horizontal_menu(first_button, last_button, y, TERM, win);
                //stampiamo il nuovo in cui ci siamo spostati , e riproduciamo il suono
                print_horizontal_menu(first_button, last_button, selected, y, MENU_GREEN_BORDERS, win);
                wrefresh(win);

                system("aplay -q sound_effect/Button_move.wav > /dev/null 2>&1 &");
                usleep(0.2 * SEC_TO_MICRO);
                break;

            case ESC:
            case 'q':
                if(exit_button)
                {
                    print_exit_button(selected, win);
                    wrefresh(win);

                    system("aplay -q sound_effect/Button_back.wav > /dev/null 2>&1 &");
                    usleep(0.2 * SEC_TO_MICRO);

                    nodelay(stdscr, false);
                    return selected;
                }
                break;

            case ENTER:
                if(selected == QUIT)
                {
                    system("aplay -q sound_effect/Button_back.wav > /dev/null 2>&1 &");
                }
                else
                {
                    system("aplay -q sound_effect/Button_click.wav > /dev/null 2>&1 &");
                }
                usleep(0.2 * SEC_TO_MICRO);

                nodelay(stdscr, false);

                ///restituiamo il bottone selezionato
                return selected;

            default:
                break;
        }
    }

}
/**
 *  Identico a horizontal menu ma in questo caso gestiamo la selezione dei bottoni verticali
 * @param first_button
 * @param last_button
 * @param selected
 * @param exit_button
 * @param x unica differenza in questo caso ci serve la x in cui stamparli
 * @param win
 * @param custom_binds
 * @return
 */
Buttons vertical_menu(Buttons first_button, Buttons last_button, Buttons selected, bool exit_button, int x,WINDOW *win, int custom_binds[])
{
    int c;

    clear_vertical_menu(first_button, last_button, x, TERM, win);
    print_vertical_menu(first_button, last_button, selected, x, MENU_GREEN_BORDERS, win);
    if(exit_button){
        print_exit_button(selected,win);
    }
    wrefresh(win);

    nodelay(stdscr, true);
    while(1)
    {
        if (system("pgrep -x aplay > /dev/null") != 0)
        {
            system("aplay -q sound_effect/main_menu.wav > /dev/null 2>&1 &");
        }

        c = custom_input(custom_binds);
        switch(c)
        {
            case KEY_UP:
                if (selected > first_button)
                {
                    selected--;
                }
                break;

            case KEY_DOWN:
                if (selected < last_button)
                {
                    selected++;
                }
                break;

            case ESC:
            case 'q':
                if(exit_button)
                {
                    selected = EXIT;
                }

            default:
                break;
        }

        switch (c) {
            case KEY_UP:
            case KEY_DOWN:

                clear_vertical_menu(first_button, last_button, x, TERM, win);
                print_vertical_menu(first_button, last_button, selected, x, MENU_GREEN_BORDERS, win);
                wrefresh(win);

                system("aplay -q sound_effect/Button_move.wav > /dev/null 2>&1 &");
                usleep(0.2 * SEC_TO_MICRO);
                break;

            case ESC:
            case 'q':
                if(exit_button)
                {
                    print_exit_button(selected,win);
                    wrefresh(win);

                    system("aplay -q sound_effect/Button_back.wav > /dev/null 2>&1 &");
                    usleep(0.2 * SEC_TO_MICRO);

                    nodelay(stdscr, false);
                    return selected;
                }
                break;

            case ENTER:
                if(selected == QUIT){
                    system("aplay -q sound_effect/Button_back.wav > /dev/null 2>&1 &");
                }
                else{
                    system("aplay -q sound_effect/Button_click.wav > /dev/null 2>&1 &");
                }
                usleep(0.2 * SEC_TO_MICRO);

                nodelay(stdscr, false);
                return selected;

            default:
                break;
        }
    }

}
/**
 * menu principale di gioco con tre scelte
 * @param settings variabile per le varie difficoltà e tasti custom
 */
void main_menu(Settings *settings)
{
    Buttons choice;

    //sound main menu
    system("aplay -q sound_effect/main_menu.wav > /dev/null 2>&1 &");

    do
    {
        clear();
        wbkgd(stdscr,COLOR_PAIR(MENU_GREEN_BORDERS));
        box(stdscr, ACS_VLINE, ACS_HLINE);
        ///stampa del titolo
        print_sprite_from_file(title, 0, COLS/2, LINES/8*3, MENU_GREEN_BORDERS,stdscr);
        refresh();

        choice = horizontal_menu(QUIT, OPTIONS, PLAY, false, LINES/8*7,stdscr, settings->custom_binds);
        ///tre opzioni play , quit e options
        switch (choice)
        {
            case QUIT: break;
            case PLAY: play(*settings); break;
            case OPTIONS: options_menu(settings); break;
            default: break;
        }
    }while(choice != QUIT);

    system("pkill -f sound_effect/main_menu.wav");
}
/**
 * menu personalizzazioni e guide
 * @param settings variabile per le varie difficoltà e tasti custom
 */
void options_menu(Settings *settings)
{
    Buttons choice;

    do
    {
        clear();
        box(stdscr, ACS_VLINE, ACS_HLINE);
        refresh();

        choice = horizontal_menu(SETTINGS, CREDITS, GUIDE, true, LINES/2,stdscr, settings->custom_binds);

        switch (choice)
        {
            case EXIT: break;
            case SETTINGS: settings_menu(settings); break;
            case GUIDE: guide_menu(settings->custom_binds); break;
            case CREDITS: credits_menu(settings->custom_binds); break;
            default: break;
        }
    }while(choice != EXIT);
}
/**
 * menu personalizzazioni varie
 * @param settings variabile per le varie difficoltà e tasti custom
 */
void settings_menu(Settings *settings)
{
    Buttons choice;

    do
    {
        clear();
        box(stdscr, ACS_VLINE, ACS_HLINE);
        refresh();

        choice = horizontal_menu(BINDS, VOLUME, DIFFICULTY, true, LINES/8*1,stdscr,settings->custom_binds);
        //customizzazioni dei tasti ,volume e della difficolta
        switch (choice)
        {
            case EXIT: break;
            case BINDS: binds_menu(settings->custom_binds); break;
            case DIFFICULTY: difficulty_menu(settings); break;
            case VOLUME: volume_menu(settings); break;
            default: break;
        }
    }while(choice != EXIT);
}

/**
 * menu per la scelta della difficoltà
 * @param settings variabile per le varie difficoltà e tasti custom
 */
void difficulty_menu(Settings *settings){
    Buttons choice;

    clear();
    box(stdscr, ACS_VLINE, ACS_HLINE);
    print_horizontal_menu(BINDS, VOLUME, NORMAL, LINES/8*1, MENU_GREEN_BORDERS,stdscr);
    refresh();

    choice = vertical_menu(NORMAL, HARD, NORMAL, true, COLS/2, stdscr, settings->custom_binds);

    switch (choice)
    {
        case EXIT: break;
        case NORMAL:

            settings->diff.plants = PLANTS;
            settings->diff.plants_hp = PLANT_HP;
            settings->diff.proj_speed = PROJ_PAUSE;
            settings->diff.evil_croc_rate = EVIL_CROC_RATE;
            break;
        case HARD:
            ///uniche differenze 5 piante , velocita dei proiettili delle piante aumentata , due vite alle piante e spaw aumentato di coccdrilli cattivi
            settings->diff.plants = PLANTS_HARD;
            settings->diff.plants_hp = PLANT_HP_HARD;
            settings->diff.proj_speed = PROJ_PAUSE_HARD;
            settings->diff.evil_croc_rate = EVIL_CROC_RATE_HARD;
            break;
        default: break;
    }

}
/**
 * menu contenete regole e scopo del gioco
 * @param custom_binds
 */
void guide_menu(int custom_binds[])
{
    nodelay(stdscr, true);

    int c;
    Pos pos;
    //partiamo dalla pagina della rana
    Guide_pages guide_page=FROG_G;

    clear();
    ///continua fino alla pressione del tasto Q o ESC
    while(c != ESC && c != 'q' )
    {
        //controllo musica finita
        if (system("pgrep -x aplay > /dev/null") != 0)
        {
            system("aplay -q sound_effect/main_menu.wav > /dev/null 2>&1 &");
        }

        //stampo la nuova pagina in base a guide page (pagina selezionata)
        print_sprite_from_file(guide,guide_page,COLS/2,LINES/2,MENU_GREEN_BORDERS, stdscr);
        print_exit_button(NOT_A_BUTTON, stdscr);

        ///a seconda della pagina in cui sono stampo gli sprite inerenti a quella pagina cambiando la posizione in cui stanno
        if(guide_page == PLANTS_G)
        {
            pos.x = COLS/2 - PLANT_WIDTH/2;
            pos.y = LINES/2 + guide.sprites[guide_page].height/2 - PLANT_HEIGHT - 1;
            print_sprite(PLANT_HEIGHT,PLANT_WIDTH,plant_sprite,pos,false, stdscr);

        }
        else if(guide_page == CROCODILES_G)
        {
            pos.x = COLS/2 - CROC_WIDTH*3/2 - SPACE/2;
            pos.y = LINES/2 + guide.sprites[guide_page].height/2 - CROC_HEIGHT - 1;
            print_sprite(CROC_HEIGHT,CROC_WIDTH,croc_sprite,pos,false,stdscr);
            pos.x += CROC_WIDTH + SPACE/2;
            print_sprite(CROC_HEIGHT,CROC_WIDTH,evil_croc_sprite,pos,false,stdscr);
            pos.x += CROC_WIDTH + SPACE/2;
            print_sprite(CROC_HEIGHT,CROC_WIDTH,vanishing_croc_sprite,pos,false,stdscr);

        }
        else if(guide_page == FROG_G)
        {
            pos.x = COLS/2 - FROG_WIDTH/2;
            pos.y = LINES/2 + guide.sprites[guide_page].height/2 - FROG_HEIGHT - 1;
            print_sprite(FROG_HEIGHT,FROG_WIDTH,frog_sprite,pos,false,stdscr);
        }
        refresh();

        ///mappatura dell'input
        c = custom_input(custom_binds);

        //scorrimento delle sezioni e quit
        switch (c)
        {
            case KEY_LEFT:
                if(guide_page > FROG_G)
                {
                    guide_page--;
                    clear();
                    system("aplay -q sound_effect/Button_move.wav > /dev/null 2>&1 &");
                    usleep(0.2 * SEC_TO_MICRO);
                }
                break;
            case KEY_RIGHT:
                if(guide_page < CROCODILES_G)
                {
                    guide_page++;
                    clear();
                    system("aplay -q sound_effect/Button_move.wav > /dev/null 2>&1 &");
                    usleep(0.2 * SEC_TO_MICRO);
                }
                break;

            case ESC:
            case 'q':
                print_exit_button(EXIT, stdscr);
                refresh();
                system("aplay -q sound_effect/Button_back.wav > /dev/null 2>&1 &");
                usleep(0.2 * SEC_TO_MICRO);
                nodelay(stdscr, false);
                return;

            default:break;
        }
    }

}
/**
 * menu dei crediti
 * @param custom_binds si serve solo per la Q
 */
void credits_menu(int custom_binds[])
{
    nodelay(stdscr, true);
    int c;
    clear();
    print_sprite_from_file(guide,CREDITS_G,COLS/2,LINES/2,MENU_GREEN_BORDERS,stdscr);
    print_exit_button(NOT_A_BUTTON,stdscr);
    refresh();

    while(c != 'q' && c != ESC)
    {
        if (system("pgrep -x aplay > /dev/null") != 0)
        {
            system("aplay -q sound_effect/main_menu.wav > /dev/null 2>&1 &");
        }

        c = custom_input(custom_binds);
        if(c == 'q' || c == ESC)
        {
            print_exit_button(EXIT,stdscr);
            refresh();
            system("aplay -q sound_effect/Button_back.wav > /dev/null 2>&1 &");
            usleep(0.2 * SEC_TO_MICRO);
            nodelay(stdscr, false);
            return;
        }
    }


}
/**
 * menu per la mappatura dei tasti
 * @param custom_binds
 */
void binds_menu(int custom_binds[])
{
    nodelay(stdscr, true);

    //partiamo dal tasto più in alto del menu , in questo caso la W
    int choice, bind = W_B;

    clear();
    box(stdscr, ACS_VLINE, ACS_HLINE);
    //ristampiamo i 3 tasti sopra con anche il tasto del QUIT
    print_horizontal_menu(BINDS, VOLUME, NOT_A_BUTTON, LINES/8*1, MENU_GREEN_BORDERS, stdscr);
    print_exit_button(NOT_A_BUTTON,stdscr);
    refresh();

    //questa y ci servirà a capire da dove inizieremo a stampare
    int start_y = 0, y;

    for (int i = 0; i < CUSTOM_BINDS; ++i)
    {
        start_y += binds.sprites[i].height;
    }

    //ci portiamo in alto a sinistra della grandezza totale dei bottoni per iniziare la stampa
    start_y = LINES/2-start_y/2;

    //fino a quando non preme q o ESC continua
    while(choice != 'q' && choice != ESC )
    {
        //solito controllo sulla musica
        if (system("pgrep -x aplay > /dev/null") != 0)
        {
            system("aplay -q sound_effect/main_menu.wav > /dev/null 2>&1 &");
        }


        y = start_y;
        for(int i = 0; i < CUSTOM_BINDS;i++ )
        {
            //iniziamo con le stampe dei vari pezzi dal file binds
            y += binds.sprites[i].height/2;
            //controlliamo se siamo in un binds normale allora prendiamo il bottone senza evidenziatura
            //altrimenti se siamo in corrispondeza del bottone selezionato (binds) allora stampiamo il bottone con evidenziatura
            if(i == bind)
            {
                //i+custom_binds ci aiuta a spostarci nel giusto bottone
                print_sprite_from_file(binds, i+CUSTOM_BINDS, COLS / 2, y, MENU_GREEN_BORDERS,stdscr);
            }
            else
            {
                print_sprite_from_file(binds, i, COLS / 2, y, MENU_GREEN_BORDERS,stdscr);
            }
            //la y dovra salire ogni volta di metà di un altezza dello sprite per trovarci alla y iniziale
            y += binds.sprites[i].height/2;
        }


        refresh();
        //mappatura dell'input
        choice = custom_input(custom_binds);
        ///selezione del tasto che vogliamo cambiare
        switch (choice)
        {

            case KEY_UP:
                if( bind > W_B )
                {
                    bind--;
                }
                break;


            case KEY_DOWN:
                if( bind < PAUSE_B )
                {
                    bind++;
                }
                break;


            case ENTER:
                system("aplay -q sound_effect/Button_click.wav > /dev/null 2>&1 &");
                usleep(0.2 * SEC_TO_MICRO);

                nodelay(stdscr,false);
                //ti continua a chidere un tasto fino a quando non è uno valido
                do
                {

                    choice = getch();

                    if(free_bind(choice, custom_binds, bind))
                    {
                        custom_binds[bind] = choice;
                        //se è valido lo stampiamo nel file in modo da sostituirlo a quello vecchio
                        print_binds(custom_binds, false);
                        break;
                    }
                    else
                    {
                        system("aplay -q sound_effect/Error.wav > /dev/null 2>&1 &");
                        usleep(0.2 * SEC_TO_MICRO);
                    }

                }while(true);

                nodelay(stdscr,true);
                break;

            case 'q':
            case ESC:
                //solito quit
                print_exit_button(EXIT,stdscr);
                refresh();
                system("aplay -q sound_effect/Button_back.wav > /dev/null 2>&1 &");
                usleep(0.2 * SEC_TO_MICRO);

                nodelay(stdscr,false);
                break;

            default:break;
        }

    }

}
/**
 * menu per la personalizzazione del volume di gioco
 * @param settings
 */
void volume_menu(Settings *settings)
{
    nodelay(stdscr, true);
    clear();
    box(stdscr, ACS_VLINE, ACS_HLINE);
    //solita stampa del menu in alto e del bottone di uscita in bassso a sinistra
    print_horizontal_menu(BINDS, VOLUME, NOT_A_BUTTON, LINES/8*1, MENU_GREEN_BORDERS,stdscr);
    print_exit_button(NOT_A_BUTTON,stdscr);
    refresh();
    //ci sevirà questa variabile local per salvare in che stato abbiamo lasciato il volume nel caso decidessimo di quittare senza premere ENTER
    int local_vol = settings->volume;
    int choice;
    char command[MAX_FILENAME_LENGTH];


    while(choice != 'q' && choice != ESC)
    {
        //solito controllo della musica
        if (system("pgrep -x aplay > /dev/null") != 0)
        {
            system("aplay -q sound_effect/main_menu.wav > /dev/null 2>&1 &");
        }

        ///funzione che si consente di stampare delle ProgressinveBar e la rendiamo interattiva
        updateProgressBar(local_vol,100,100,COLS/2 - 100/2,LINES/2,SIDEWALK,MENU_GREEN_FILLER,stdscr);
        clear_a_bit(LINES/2 - 1, COLS/2 - 104/2, 1, 104, stdscr);
        ///stampando sopra il valore del volume attuale
        mvprintw(LINES/2 - 1 ,COLS/2 - 100/2 + local_vol - 1,"%d",local_vol);
        refresh();

        choice = custom_input(settings->custom_binds);
        switch (choice)
        {
            case KEY_LEFT:
                if(local_vol > 0 )
                {
                    local_vol--;
                }
                else
                {
                    //suono di errore
                    system("aplay -q sound_effect/Error.wav > /dev/null 2>&1 &");
                    usleep(0.2 * SEC_TO_MICRO);
                }
                break;

            case KEY_RIGHT:
                if(local_vol < 100)
                {
                    local_vol++;

                }
                else
                {
                    system("aplay -q sound_effect/Error.wav > /dev/null 2>&1 &");
                    usleep(0.2 * SEC_TO_MICRO);
                }
                break;

            case 'q':
            case ESC:

                print_exit_button(EXIT,stdscr);
                refresh();
                system("aplay -q sound_effect/Button_back.wav > /dev/null 2>&1 &");
                usleep(0.2 * SEC_TO_MICRO);
                nodelay(stdscr,false);

                break;

            case ENTER:
                ///dopo aver premuto enter verrà cambiata la varibiale del volume effettivo e il volume stesso attraverso la funzione amixer sottostante
                settings->volume = local_vol;
                snprintf(command, sizeof(command), "amixer sset Master %d%% > /dev/null 2>&1 &", settings->volume);
                system(command);
                system("aplay -q sound_effect/Button_click.wav > /dev/null 2>&1 &");
                usleep(0.2 * SEC_TO_MICRO);
                break;

            default:break;
        }
    }
}
/**
 * Funzione per la pausa di gioco
 * @param frog ci serve per bloccare i thread della rana
 * @param plants ci serve per bloccare i threads delle piante
 * @param flows ci serve per bloccare i threads dei fiumi e dei coccodrilli
 * @param timer ci serve per bloccare i thread del timer
 * @param settings
 * @param win finestra in qui stampiamo
 * @return
 */
Status pause_menu(Obj frog, Obj plants[], Flow flows[], Timer timer, Settings settings, WINDOW *win)
{
    Buttons choice;

    //funzione per la pausa dei processi e per il continuo a seconda del segnale passato
    pause_processes(frog, plants, flows, timer, settings.diff, SIGSTOP);

    //blocchiamo tutti i processi dei suoni
    system("killall -STOP aplay");

    //stampa dei due bottoni di pausa
    choice = vertical_menu(RESUME, QUIT, RESUME, false, BOARD_WIDTH/2, win,settings.custom_binds);

    //facciamo ripartire tutti i suoni
    system("killall -CONT aplay");

    //funzione per la pausa dei processi e per il continuo a seconda del segnale passato
    pause_processes(frog, plants, flows, timer, settings.diff, SIGCONT);

    if (choice == QUIT)
    {
        return CLOSE;
    }
    else
    {
        return NOT_A_STATUS;
    }
}

