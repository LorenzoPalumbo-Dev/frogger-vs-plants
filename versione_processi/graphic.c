//
// Created by pisellon on 25/01/24.
//

#include "graphic.h"

//array che ci indica la posizione all'interno del file binds , in cui andremo a scrivere i nuovi tasti(non evidenziati)
long int binds_pos[CUSTOM_BINDS];
//array che ci indica la posizione all'interno del file binds , in cui andremo a scrivere i nuovi tasti(evidenziati)
long int selected_binds_pos[CUSTOM_BINDS];

Sprites_file_info title, buttons, selected_buttons, guide, endgame, numbers, words, life, binds;

const int frog_sprite [FROG_HEIGHT][FROG_WIDTH] =
        {
                {-1, ORANGE, -1, -1, -1, -1, ORANGE, -1},
                {-1, GREEN, YELLOW, LIGHT_GREEN, LIGHT_GREEN, YELLOW, GREEN, -1},
                {ORANGE, -1, LIGHT_GREEN, LIGHT_GREEN, LIGHT_GREEN, LIGHT_GREEN, -1, ORANGE},
                {GREEN, GREEN, LIGHT_GREEN, LIGHT_GREEN, LIGHT_GREEN, LIGHT_GREEN, GREEN, GREEN}
        };

const int plant_sprite [PLANT_HEIGHT][PLANT_WIDTH] ={
        {-1, GREEN, LIGHT_GREEN, LIGHT_GREEN, LIGHT_GREEN, LIGHT_GREEN, GREEN, -1},
        {GREEN, LIGHT_GREEN, BLACK, LIGHT_GREEN, LIGHT_GREEN,BLACK,LIGHT_GREEN,GREEN},
        {-1,GREEN,LIGHT_GREEN,DARK_GREEN,DARK_GREEN,LIGHT_GREEN,GREEN,-1},
        {-1,-1,-1,GREEN,GREEN,-1,-1,-1},
        {-1,GREEN,LIGHT_GREEN,GREEN,GREEN,LIGHT_GREEN,GREEN,-1}
};

const int frog_proj_sprite[PROJ_HEIGHT][PROJ_WIDTH] = {
        {FROG_PROJ_COLOR, FROG_PROJ_COLOR}
};

const int plant_proj_sprite[PROJ_HEIGHT][PROJ_WIDTH] = {
        {MENU_GREEN_FILLER, MENU_GREEN_FILLER}
};

const int croc_sprite [CROC_HEIGHT][CROC_WIDTH] = {
        {-1,-1,-1,-1,-1,-1,-1,-1,CROC_GREEN,CROC_GREEN,CROC_GREEN,-1,CROC_GREEN,CROC_GREEN,CROC_GREEN,-1,-1,-1,-1,-1,-1,-1,-1,-1},
        {CROC_GREEN,DARK_GREEN,CROC_GREEN,DARK_GREEN,CROC_GREEN,-1,-1,CROC_GREEN,CROC_GREEN,BLACK,CROC_GREEN,CROC_GREEN,CROC_GREEN,BLACK,CROC_GREEN,DARK_GREEN,DARK_GREEN,CROC_GREEN,DARK_GREEN,DARK_GREEN,CROC_GREEN,DARK_GREEN,CROC_GREEN,CROC_GREEN},
        {CROC_GREEN,CROC_GREEN,CROC_GREEN,CROC_GREEN,CROC_GREEN,CROC_GREEN,CROC_GREEN,CROC_GREEN,CROC_GREEN,CROC_GREEN,CROC_GREEN,CROC_GREEN,CROC_GREEN,CROC_GREEN,CROC_GREEN,CROC_GREEN,CROC_GREEN,CROC_GREEN,CROC_GREEN,CROC_GREEN,CROC_GREEN,CROC_GREEN,CROC_GREEN,CROC_GREEN},
        {WHITE,PINK,WHITE,PINK,WHITE,PINK,WHITE,PINK,WHITE,GREEN,GREEN,GREEN,GREEN,GREEN,GREEN,GREEN,GREEN,GREEN,GREEN,GREEN,GREEN,GREEN,GREEN,GREEN}
};

const int evil_croc_sprite [CROC_HEIGHT][CROC_WIDTH] = {
        {-1,-1,-1,-1,-1,-1,-1,-1,CROC_GREEN,CROC_GREEN,CROC_GREEN,-1,CROC_GREEN,CROC_GREEN,CROC_GREEN,-1,-1,-1,-1,-1,-1,-1,-1,-1},
        {CROC_GREEN,BORDEAUX,CROC_GREEN,BORDEAUX,CROC_GREEN,-1,-1,CROC_GREEN,CROC_GREEN,RED,CROC_GREEN,CROC_GREEN,CROC_GREEN,RED,CROC_GREEN,BORDEAUX,BORDEAUX,CROC_GREEN,BORDEAUX,BORDEAUX,CROC_GREEN,BORDEAUX,CROC_GREEN,CROC_GREEN},
        {CROC_GREEN,CROC_GREEN,CROC_GREEN,CROC_GREEN,CROC_GREEN,CROC_GREEN,CROC_GREEN,CROC_GREEN,CROC_GREEN,CROC_GREEN,CROC_GREEN,CROC_GREEN,CROC_GREEN,CROC_GREEN,CROC_GREEN,CROC_GREEN,CROC_GREEN,CROC_GREEN,CROC_GREEN,CROC_GREEN,CROC_GREEN,CROC_GREEN,CROC_GREEN,CROC_GREEN},
        {WHITE,PINK,WHITE,PINK,WHITE,PINK,WHITE,PINK,WHITE,GREEN,GREEN,GREEN,GREEN,GREEN,GREEN,GREEN,GREEN,GREEN,GREEN,GREEN,GREEN,GREEN,GREEN,GREEN}
};

const int vanishing_croc_sprite [CROC_HEIGHT][CROC_WIDTH] = {
        {-1,-1,-1,-1,-1,-1,-1,-1,RED,RED,RED,-1,RED,RED,RED,-1,-1,-1,-1,-1,-1,-1,-1,-1},
        {RED,BORDEAUX,RED,BORDEAUX,RED,-1,-1,RED,RED,BLACK,RED,RED,RED,BLACK,RED,BORDEAUX,BORDEAUX,RED,BORDEAUX,BORDEAUX,RED,BORDEAUX,RED,RED},
        {RED,RED,RED,RED,RED,RED,RED,RED,RED,RED,RED,RED,RED,RED,RED,RED,RED,RED,RED,RED,RED,RED,RED,RED},
        {WHITE,PINK,WHITE,PINK,WHITE,PINK,WHITE,PINK,WHITE,GREEN,GREEN,GREEN,GREEN,GREEN,GREEN,GREEN,GREEN,GREEN,GREEN,GREEN,GREEN,GREEN,GREEN,GREEN}
};

const int hole_sprite[HOLE_HEIGHT][HOLE_WIDTH]= {
        {RED,RED,RED,RED,RED,RED,RED,RED},
        {RED,RED,BROWN,BROWN,BROWN,BROWN,RED,RED},
        {RED,RED,BROWN,BROWN,BROWN,BROWN,RED,RED},
        {RED,RED,BROWN,BROWN,BROWN,BROWN,RED,RED}
};

/**
 * inizialliziamo i colori
 */
void set_color()
{

    start_color();

    init_color(YELLOW, YELLOW_RGB);
    init_color(ORANGE, ORANGE_RGB);
    init_color(RED, RED_RGB);
    init_color(BORDEAUX, BORDEAUX_RGB);
    init_color(BROWN, BROWN_RGB);
    init_color(LIGHT_GREEN, LIGHT_GREEN_RGB);
    init_color(GREEN, GREEN_RGB);
    init_color(DARK_GREEN, DARK_GREEN_RGB);
    init_color(CROC_GREEN, CROC_GREEN_RGB);
    init_color(FROG_PROJ_COLOR, FROG_PROJ_COLOR_RGB);
    init_color(PINK, PINK_RGB);
    init_color(WHITE, WHITE_RGB);
    init_color(BLACK, BLACK_RGB);
    init_color(GARDEN_GREEN , GARDEN_GREEN_RGB);
    init_color(SIDEWALK_PURPLE , SIDEWALK_PURPLE_RGB);
    init_color(RIVER_BLUE , RIVER_BLUE_RGB);
    init_color(TERM, TERM_RGB);
    init_color(MENU_GREEN, MENU_GREEN_RGB);
    //qui per ogni colore di base inizializziamo anche il suo color pair 
    for (int i = 1; i <= BLACK; ++i)
    {
        init_pair(i,i,i);
    }

    init_pair(GARDEN, GARDEN_GREEN, BROWN);
    init_pair(SIDEWALK, RED, SIDEWALK_PURPLE);
    init_pair(RIVER, RIVER_BLUE, RIVER_BLUE);
    init_pair(TERM, TERM, TERM);
    init_pair(MENU_GREEN_BORDERS, MENU_GREEN, TERM);
    init_pair(MENU_GREEN_FILLER, MENU_GREEN, MENU_GREEN);
    init_pair(MENU_RED_BORDERS, RED, TERM);
    init_pair(MENU_RED_FILLER, RED, RED);
}
/**
 * funzione importantitssima per il nostro codice , sere ad
 * inizializzare tutte le strtture di tutti gli sprite dei file
 * @param custom_binds
 */
void set_sprites_files(int custom_binds[])
{

    get_sprites_file_info(TITLE_FILE, &title);

    get_sprites_file_info(BUTTONS_FILE, &buttons);

    get_sprites_file_info(SELECTED_BUTTONS_FILE, &selected_buttons);

    get_sprites_file_info(GUIDE_FILE, &guide);

    get_sprites_file_info(ENDGAME_FILE, &endgame);

    get_sprites_file_info(WORDS_FILE, &words);

    get_sprites_file_info(NUMBERS_FILE, &numbers);

    get_sprites_file_info(LIFE_FILE, &life);

    get_sprites_file_info(BINDS_FILE, &binds);
    //prendiamo la posizione nel file in cui dobbiamo scrivere i nuovi tasti inseriti
    find_binds_pos();
    //mettiamo i nuovi tasti nel file
    print_binds(custom_binds, false);
}
/**
 * deallocazione di tutte le strutture degli sprite dei file
 * @param custom_binds
 */
void free_sprites_files(int custom_binds[])
{
    free(title.sprites);
    free(buttons.sprites);
    free(selected_buttons.sprites);
    free(guide.sprites);
    free(endgame.sprites);
    free(words.sprites);
    free(numbers.sprites);
    free(life.sprites);
    free(binds.sprites);
    ///rimettiamo gli asterischi nel file per far ricalcolare la posizione durante le prossime esecuzioni
    print_binds(custom_binds, true);
}
/**
 * funzione che ci consente la stampa di diversi
 * caratteri di ncurses in base a che carattere gli passiamo
 * @param c carattere passato
 * @param x posizione x
 * @param y posizione y
 * @param color_pair colore che vogliamo
 * @param reverse_flag se vogliamo il reverse deve essere true
 * @param win window in cui stampiamo
 */
void print_char (char c, int x, int y, int color_pair, bool reverse_flag, WINDOW *win)
{
    wattron(win, COLOR_PAIR(color_pair));
    if(reverse_flag)
    {
        wattron(win,A_REVERSE);
    }

    switch (c)
    {
        case '=':
            mvwaddch(win, y, x, ACS_HLINE);
            break;
        case '!':
            mvwaddch(win, y, x, ACS_VLINE);
            break;
        case '{':
            mvwaddch(win, y, x, ACS_ULCORNER);
            break;
        case '[':
            mvwaddch(win, y, x, ACS_LLCORNER);
            break;
        case ']':
            mvwaddch(win, y, x, ACS_LRCORNER);
            break;
        case '}':
            mvwaddch(win, y, x, ACS_URCORNER);
            break;
        case '@':
            wattron(win,A_REVERSE);
            mvwaddch(win, y, x, ' ');
            wattroff(win,A_REVERSE);
            break;
        default:
            mvwaddch(win, y, x, c);
    }

    if(reverse_flag)
    {
        wattroff(win,A_REVERSE);
    }
    wattroff(win,COLOR_PAIR(color_pair));
}
/**
 * stampa lo sprite dalla strttura passata
 * @param info struttura desiderata
 * @param index indice per capire quale degli sprite dentro il file desiderato
 * @param x stampiamo sempre a partire da in alto a sinistra dello sprite
 * @param y stampiamo sempre a partire da in alto a sinistra dello sprite
 * @param color_pair colore che desideriamo
 * @param win finestra in cui stamparlo
 */
void print_sprite_from_file(Sprites_file_info info, int index, int x, int y, int color_pair, WINDOW *win) {
    char c;

    FILE *fp = fopen(info.file_name, "r");

    if (fp == NULL)
    {
        exit(FILE_ER);
    }

    ///ci posizione all'interno del file nella posizione iniziale del nostro sprite (in alto a sinista)
    fseek(fp, info.sprites[index].start_pos, SEEK_SET);

    x = x - info.sprites[index].width / 2;
    y = y - info.sprites[index].height / 2;

    bool reverse_flag = false;

    //altezza
    for (int i = 0; i < info.sprites[index].height; ++i)
    {
        int j = 0;
        //larghezza
        do
        {
            c = fgetc(fp);

            //quando incotra % fa il reverse del colore per sembrare un evidenziatura
            if (c == '%')
            {
                reverse_flag = !reverse_flag;
            }
                //se non è finita la riga stampiamo normalmente
            else if (c != '\n')
            {
                print_char(c, x+j, y+i, color_pair, reverse_flag, win);
                j++;
            }
        } while (c != '\n');
    }

    fclose(fp);
}
/**
 * funzione che ci serve ad inizializzare tutte le strutture con i dati sugli sprite dei file
 * @param file_name nome del file scelto
 * @param info struttura di cui farà parte
 */
void get_sprites_file_info(char file_name[], Sprites_file_info *info)
{
    char c;
    int sprite_height, sprite_width, index;
    long int pos;

    FILE *fp = NULL;

    fp = fopen(file_name, "r");

    if (fp == NULL)
    {
        exit(FILE_ER);
    }

    //copiamo all'interno della strttura il nome del file
    strcpy(info->file_name, file_name);
    info->sprites_counter = 0;
    info->sprites = NULL;

    do
    {
        c = fgetc(fp);

        //quando incontriamo il simbolo sottostante lo sprite sta iniziando quindi facciamo partire il nostro counter
        if (c == '$') {

            info->sprites_counter++;
            //allochiamo un nuovo spazio se per caso nel file ci sono più sprite
            info->sprites = (Sprite *) realloc(info->sprites, info->sprites_counter * sizeof(Sprite));
            //indice che ci servià a ritrovare lo sprite
            index = info->sprites_counter - 1;

            //serve ad andare accapo fino a quando non troviamo un char differente dal \n questo indicherà l'inizio dello sprite
            do {
                c = fgetc(fp);
                pos = ftell(fp);
            } while (c != '\n');

            //inizializziamo tutto , e sopratutto la posizione della prima riga dello sprite con la pos salvata di prima
            info->sprites[index].height = 0;
            info->sprites[index].width = 0;
            info->sprites[index].start_pos = pos;

            sprite_height = 0;

            //uscita (sprite finito)
            do {
                sprite_width = 0;
                //altezza
                //larghezza
                do {
                    c = fgetc(fp);

                    //la larghezza viene incrementata solo se non trova caratteri speciali(specifici messi da noi nei file)
                    if (c != '$' && c != '\n' && c != '%') {
                        sprite_width++;
                    }
                        //se troviamo un \n dovremmo incrementare l'altezza
                    else if (c == '\n') {
                        sprite_height++;
                        //salviamo quale è la larghezza più grande dello sprite
                        if (sprite_width > info->sprites[index].width) {
                            info->sprites[index].width = sprite_width;
                        }
                    }
                    //se troviamo un \n abbiamo finito la riga e riniziamo
                } while (c != '\n' && c != '$');
                //se troviamo un $ finito lo sprite
            } while (c != '$');

            info->sprites[index].height = sprite_height;

        }
        //fino alla fine del file
    } while (c != EOF);

    fclose(fp);
}
/**
 * funzione per la stampa di un pixel di uno sprite ( attenzione non gli sprite dei file ma del gioco)
 * @param x posizione x
 * @param y posizione y
 * @param color_pair colore letto dallo sprite
 * @param win finestra in cui lo stampiamo
 */
void print_sprite_char(int x, int y, int color_pair, WINDOW *win)
{
    //lo stampa solo se è compreso fra 0 e board_width e 0 e BOARD_HEIGHT
    if (0 <= x && x < BOARD_WIDTH && 0 <= y && y < BOARD_HEIGHT)
    {
        //se è -1 attiva il color pair altrimenti non stampa
        if (color_pair != -1)
        {
            wattron(win,COLOR_PAIR(color_pair));
            mvwaddch(win, y, x, ' ');
            wattroff(win,COLOR_PAIR(color_pair));
        }
    }
}
/**
 * funzione che legge un matrice (sprite) e lo stampa nella windows scelta
 * @param height altezza sprite
 * @param width larghezza sprite
 * @param sprite la matrice
 * @param pos posizione in cui vogliamo stamparla
 * @param mirror true se vogliamo lo sprite specchiato(solo per i coccodrilli al momento)
 * @param win window in cui stampiamo
 */
void print_sprite(int height, int width, int sprite[height][width], Pos pos, bool mirror,WINDOW *win)
{
    for (int i = 0; i < height; ++i)
    {
        for (int j = 0 ; j < width ; ++j)
        {
            if (mirror)
            {
                //stampiamo da destra verso sinistra
                print_sprite_char(pos.x + j, pos.y + i, sprite[i][width - 1 - j],win);
            }
            else
            {
                print_sprite_char(pos.x + j, pos.y + i, sprite[i][j],win);
            }
        }
    }
}
/**
 * funzione di stampa principale , la nostra bellissima board di gioco
 * @param frog posizione e qualsiasi cosa inerente la rana
 * @param plants posizione e qualsiasi cosa inerente alle piante
 * @param flows posizione e qualsiasi cosa inerente ai fiumi e ai coccodrilli
 * @param holes posizione delle tane
 * @param chronometer a che punto è il cronometro
 * @param diff difficolta
 * @param win finestra in cui stampiamo
 */
void print_board(Obj frog, Obj plants[], Flow flows[], Hole holes[], float chronometer, Difficulty diff, WINDOW *win)
{
    int color;
    //altezza
    for (int i = 0 ; i < BOARD_HEIGHT ; ++i)
    {
        //larghezza
        for (int j = 0; j < BOARD_WIDTH; ++j)
        {
            //iniziamo dalle prime 4 righe , quelle delle tane
            if(i < TOP_SIDEWALK_TOP_Y)
            {
                color = GARDEN;

                ///if per il pattern del prato :D
                ///stampiamo un filo d'erba ogni quattro caratteri nelle righe pari e li stampiamo traslati di due nelle righe dispari
                if(i % 2 == 0)
                {
                    if((j - 1) %  4 == 0)
                    {
                        print_char('|', j, i, color, false, win);
                    }
                    else
                    {
                        print_sprite_char(j, i, color, win);
                    }
                }
                else
                {
                    if((j + 1) %  4 == 0)
                    {
                        print_char('|', j, i, color, false, win);
                    }
                    else
                    {
                        print_sprite_char(j, i, color, win);
                    }
                }
            }
                ///stampa di tutti i fiumi
            else if (RIVER_TOP_Y <= i && i < BOTTOM_SIDEWALK_TOP_Y)
            {
                color = RIVER;
                print_sprite_char(j, i, color, win);
            }
            else
                ///rimane solo il marciapiede in basso e quello in alto
            {
                color = SIDEWALK;
                ///pattern dei marciapiedi
                if(i % 2 == 0)
                {
                    if((j - 1) %  4 == 0)
                    {
                        print_char('.', j, i, color, false, win);
                    }
                    else
                    {
                        print_sprite_char(j, i, color, win);
                    }
                }
                else
                {
                    if((j - 1) %  6 == 0)
                    {
                        print_char('.', j, i, color, false, win);
                    }
                    else{
                        print_sprite_char(j, i, color, win);
                    }
                }

            }

        }
    }

    //stampiamo le buche e nel caso una sia stata raggiunta facciamo un controllo su hole reached e nel caso non la stampiamo
    for (int i = 0; i < HOLES; ++i)
    {
        if(holes[i].reached == false)
        {
            print_sprite(HOLE_HEIGHT, HOLE_WIDTH,  hole_sprite, holes[i].pos, false, win);
        }
    }

    //stampiamo le piante , facendo attenzione che stampiamo solo quelle vive
    for (int i = 0; i < diff.plants; ++i)
    {
        if (plants[i].hp > DEAD)
        {
            print_sprite(PLANT_HEIGHT, PLANT_WIDTH,  plant_sprite, plants[i].pos, false, win);
        }
    }

    //fiumi
    for (int i = 0; i < FLOWS; ++i)
    {
        //coccodrilli nel fiume i
        for (int j = 0; j < FLOW_MAX_CROC; ++j)
        {
            //se il coccdrillo che stiamo guardado è cattivo e il suo vanish time diventa <= dei 4 secondi allora
            //vanish time lo otteniamo dal cronometro attuale + numero rand ( in un altra funzione e momento)
            if(flows[i].croc[j].role == EVIL && flows[i].croc[j].vanish_time - chronometer <= CROC_WARNING_TIME)
            {
                //lo stampiamo a destra o sinistra con lo sprite del vanish time
                if (flows[i].dir == LEFT)
                {
                    print_sprite(CROC_HEIGHT, CROC_WIDTH,  vanishing_croc_sprite, flows[i].croc[j].pos , false, win);
                }
                else if (flows[i].dir == RIGHT)
                {
                    print_sprite(CROC_HEIGHT, CROC_WIDTH,  vanishing_croc_sprite, flows[i].croc[j].pos , true, win);
                }
            }
            else
            {
                //stampe normali di coccodrilli buoni e cattivi
                if (flows[i].croc[j].role == GOOD && flows[i].dir == LEFT)
                {
                    print_sprite(CROC_HEIGHT, CROC_WIDTH,  croc_sprite, flows[i].croc[j].pos , false, win);
                }
                else if (flows[i].croc[j].role == GOOD && flows[i].dir == RIGHT)
                {
                    print_sprite(CROC_HEIGHT, CROC_WIDTH,  croc_sprite, flows[i].croc[j].pos , true, win);
                }
                else if (flows[i].croc[j].role == EVIL && flows[i].dir == LEFT)
                {
                    print_sprite(CROC_HEIGHT, CROC_WIDTH,  evil_croc_sprite, flows[i].croc[j].pos , false, win);
                }
                else if (flows[i].croc[j].role == EVIL && flows[i].dir == RIGHT)
                {
                    print_sprite(CROC_HEIGHT, CROC_WIDTH,  evil_croc_sprite, flows[i].croc[j].pos , true, win);
                }
            }
        }
    }

    //piante
    for (int i = 0; i < diff.plants; ++i)
    {
        //proiettili della pianta i
        for (int j = 0; j < PLANT_MAX_PROJ; ++j)
        {
            //se il proietile ha una direzione (quindi esiste) allora lo stampiamo a schermo
            if (plants[i].proj[j].dir != NOT_A_DIR)
            {
                print_sprite(PROJ_HEIGHT,PROJ_WIDTH, plant_proj_sprite ,plants[i].proj[j].pos, false, win);
            }
        }
    }
    ///stampa dei proiettili della rana
    for (int i = 0; i < FROG_MAX_PROJ; ++i)
    {
        if (frog.proj[i].dir != NOT_A_DIR)
        {
            print_sprite(PROJ_HEIGHT,PROJ_WIDTH,frog_proj_sprite,frog.proj[i].pos, false, win);
        }
    }
    ///stampa  della rana
    print_sprite(FROG_HEIGHT,FROG_WIDTH,frog_sprite,frog.pos,false, win);
}
/**
 * stampa di una qualsiasi barra con un progresso
 * @param time_left tempo rimanente alla barra
 * @param totalTime tempo totale della barra
 * @param barWidth larghezza della barra
 * @param x posizione x
 * @param y posizione y
 * @param color1 colore della parte rimanente della barra
 * @param color2 colore della parte trascorsa della barra
 * @param win finestra di stampa
 */
void updateProgressBar(int time_left, int totalTime, int barWidth, int x, int y, int color1, int color2,WINDOW*win)
{
    //calcoliamo di quanto scendere la barra in base al tempo rimanente
    float progress = (float) time_left / (float) totalTime * (float) barWidth;

    for (int  i = 0; i < barWidth; ++i)
    {
        if ( i < (int) progress)
        {
            print_char(' ', x+ i, y, color1, false,win);
        }
        else
        {
            print_char(' ', x + i, y , color2, false,win);
        }
    }
}
/**
 * funzione per la stampa del tempo rimanente
 * @param time_left tempo rimanente
 * @param win finestra di stampa
 */
void print_time(int time_left, WINDOW *win)
{
    int color, x, y;
    //nel caso sia sotto i 10 secondi coloriamo i numeri di rosso
    if(time_left <= TIMER_WARNING_TIME)
    {
        color = MENU_RED_BORDERS;
    }
    else
    {
        color = MENU_GREEN_BORDERS;
    }

    x = SPACE + PROGRESS_BAR_WIDTH + SMALL_SPACE + (numbers.sprites[0].width * integer_digits(time_left))/2;
    y = LINES - UI_HEIGHT/2;
    //stampa dei numeri
    print_number(time_left, x, y, color, win);
}
/**
 * stampa dello score
 * @param score score attuale
 * @param win finestra in cui stampiamo
 */
void print_score(int score,WINDOW *win)
{
    int x, y;

    x = UI_WIDTH/2;
    y = LINES - UI_HEIGHT/2;
    //funzione di stampa dei numeri
    print_number(score, x, y, MENU_GREEN_BORDERS,win);
}
/**
 * stampa delle vite
 * @param hp vite attuali
 * @param win finestra in cui stampiamo
 */
void print_LifePoints(int hp,WINDOW *win)
{
    int x, y;

    //questa variabile conta quanto spazio ci servirà per stampate tutti gli sprite di ogni vita staccate tutte di 3(small space)
    int total_width = FROG_HP*life.sprites[0].width + (FROG_HP-1)*SMALL_SPACE;

    //ci portiamo nella vita tutta a sinistra
    x = UI_WIDTH - SPACE - total_width;
    y = LINES - UI_HEIGHT/2;
    for (int counter = 0; counter < FROG_HP; ++counter)
    {
        //se il counter (i) è < delle vite stia stampando quelle rimanenti (in verde)
        if(counter < hp)
        {
            x += life.sprites[0].width/2;
            print_sprite_from_file(life, LIFE, x, y, MENU_GREEN_BORDERS,win);
            x += life.sprites[0].width/2 + SMALL_SPACE;
        }
            //altrimenti stiamo stampando le vite perse(in rosso con le X negli occhi)
        else
        {
            x += life.sprites[0].width/2;
            print_sprite_from_file(life, LOST_LIFE, x, y, MENU_RED_BORDERS,win);
            x += life.sprites[0].width/2 + SMALL_SPACE;
        }
    }
}
/**
 * stampa di tutto quello che è inerente alle informazioni di gioco variabili , quali punteggio , tempo rimasto e vite
 * @param chronometer tempo rimanente
 * @param score punteggio attuale
 * @param hp vite attuali
 * @param win finestra di stampa
 */
void print_ui(int chronometer, int score, int hp,WINDOW *win){
    int time_left = MANCHE_TIME - chronometer;
    updateProgressBar(time_left, MANCHE_TIME ,PROGRESS_BAR_WIDTH, SPACE, LINES - UI_HEIGHT/2, MENU_GREEN_FILLER, MENU_RED_FILLER,win);
    print_time(time_left,win);
    print_score(score,win);
    print_LifePoints(hp,win);
}
/**
 * stampa di un qualsiasi numero
 * @param n numero da stampare
 * @param x poszione x
 * @param y poszione y
 * @param color_pair colore con cui lo vogliamo stampare
 * @param win finestra di stampa
 */
void print_number(int n, int x, int y, int color_pair,WINDOW *win)
{
    //ci calcoliamo di quante cifre è composto il numero e la larghezza totale che occupera l'intero numero
    int digits = integer_digits(n), total_width = numbers.sprites[0].width*digits, number;

    x = x - total_width/2;

    //a partire dalla cifra più a sinistra andiamo a stampare verso destra
    for (int i = digits - 1 ; i >= 0 ; --i)
    {
        //esempio 112 / 10^2 = 1,12 = 1 (int) e via dicendo...
        number = (int) (n / pow(10,i));
        //112 - 100 = 12 e via dicendo....
        n -= (int) (number * pow(10,i));
        x += numbers.sprites[number].width/2;
        print_sprite_from_file(numbers, number, x, y, color_pair,win);
        x += numbers.sprites[number].width/2 + 1;
    }
}
/**
 * stampa di un menu orizzontale
 * @param first_button primo bottone dal file
 * @param last_button ultimo bottone che ci serve dal file
 * @param selected bottone attuale
 * @param y posizione y
 * @param color colore generale dei bottoni
 * @param win finestra in cui stampare
 */
void print_horizontal_menu(Buttons first_button, Buttons last_button, Buttons selected, int y, int color,WINDOW *win)
{

    int total_width = 0, x = COLS/2;

    //qui salviamo quanto sara il totale di spazio che occuperanno i bottoni
    for (int i = first_button; i <= last_button; ++i)
    {
        if(i == selected)
        {
            total_width += selected_buttons.sprites[i].width;
        }
        else
        {
            total_width += buttons.sprites[i].width;
        }
    }
    //spazi in mezzoai bottoni
    total_width += (last_button-first_button)*SPACE;

    x -= total_width/2 - 1;
    for (int i = first_button; i <= last_button; ++i)
    {
        //se è il bottone selezionato stampiamo da selected button
        if(i == selected)
        {
            x +=  selected_buttons.sprites[i].width/2;
            print_sprite_from_file(selected_buttons, i, x, y, color,win);
            x +=  selected_buttons.sprites[i].width/2 + SPACE;
        }
        else
        {
            x += buttons.sprites[i].width/2;
            print_sprite_from_file(buttons, i, x, y, color,win);
            x += buttons.sprites[i].width/2 + SPACE;
        }
    }
}
/**
 * stampa del bottone di quit / andata indietro
 * @param selected bottone selezionato
 * @param win finestra corrente
 */
void print_exit_button(Buttons selected,WINDOW *win){
    int x, y;
    //se mettiamo EXIT stampa quello non selezionato altrimenti quello selezionato (cambia che si ingrandisce e si evidenzia
    if(selected == EXIT)
    {
        x = selected_buttons.sprites[EXIT].width/2 + 2;
        y = LINES - 2 - selected_buttons.sprites[EXIT].height/2;
        print_sprite_from_file(selected_buttons, EXIT, x, y, MENU_GREEN_BORDERS,win);
    }
    else
    {
        x = buttons.sprites[EXIT].width/2 + 2;
        y = LINES - 2 - buttons.sprites[EXIT].height/2;
        print_sprite_from_file(buttons, EXIT, x, y, MENU_GREEN_BORDERS,win);
    }
}
/**
 * uguale identico a horizontal menu però per una sequenza di tasti in verticale
 * @param first_button primo da qui partire nel file
 * @param last_button ultimo bottone a cui arrivare nel file
 * @param selected  bottone attuale / selezionato
 * @param x posizione x
 * @param color colore dei bottoni
 * @param win finestra di stampa
 */
void print_vertical_menu(Buttons first_button, Buttons last_button, Buttons selected, int x, int color,WINDOW *win)
{
    int total_height = 0, y = LINES/2;
    for (int i = first_button; i <= last_button; ++i) {
        if(i == selected){
            total_height += selected_buttons.sprites[i].height;
        }
        else
        {
            total_height += buttons.sprites[i].height;
        }
    }
    total_height += (last_button-first_button)*SPACE/2;

    y -= total_height/2;

    for (int i = first_button; i <= last_button; ++i)
    {
        if(i == selected){
            y +=  selected_buttons.sprites[i].height/2;
            print_sprite_from_file(selected_buttons, i, x, y, color,win);
            y +=  selected_buttons.sprites[i].height/2 + SPACE/2;
        }
        else
        {
            y += buttons.sprites[i].height/2;
            print_sprite_from_file(buttons, i, x, y, color,win);
            y += buttons.sprites[i].height/2 + SPACE/2;
        }
    }
}
/**
 * fa horizontal menu ma in questo caso riempiremo
 * gli spazi calcolati con spazi bianchi per pulire dai vecchi bottoni
 * @param first_button
 * @param last_button
 * @param y
 * @param color
 * @param win
 */
void clear_horizontal_menu(Buttons first_button, Buttons last_button, int y, int color,WINDOW *win)
{
    int total_width = 0, max_height = 0, x = COLS/2;

    for (int i = first_button; i <= last_button; ++i)
    {
        total_width += selected_buttons.sprites[i].width;
    }
    total_width += (last_button-first_button)*SPACE;

    for (int i = first_button; i <= last_button; ++i)
    {
        if(selected_buttons.sprites[i].height > max_height){
            max_height += selected_buttons.sprites[i].height;
        }
    }

    x -= total_width/2;
    y -= max_height/2;
    clear_a_bit(y,x,max_height, total_width, win);
}
/**
 * fa come vertical menu ma in questo caso riempiremo
 * gli spazi calcolati di spazi bianchi per pulire dai vecchi bottoni
 * @param first_button
 * @param last_button
 * @param x
 * @param color
 * @param win
 */
void clear_vertical_menu(Buttons first_button, Buttons last_button, int x, int color,WINDOW *win)
{
    int total_height = 0, max_width = 0, y = LINES/2;

    for (int i = first_button; i <= last_button; ++i) {
        total_height += selected_buttons.sprites[i].height;
    }
    total_height += (last_button-first_button)*SPACE/2;

    for (int i = first_button; i <= last_button; ++i) {
        if(selected_buttons.sprites[i].width > max_width){
            max_width += selected_buttons.sprites[i].width;
        }
    }

    x -= max_width/2;
    y -= total_height/2;
    clear_a_bit(y,x,total_height-1, max_width, win);
}
/**
 * stampa come dice il nome gli sprite di fine gioco
 * e il punteggio ottenuto alla fine di esso
 * @param status WIN o LOSE a seconda se ha vinto o perso
 * @param score punteggio finale
 * @param win finestra corrente
 */
void print_end_game(Status status, int score,WINDOW *win)
{
    int color;
    int total_score_width = words.sprites[0].width + SPACE + numbers.sprites[0].width * integer_digits(score);
    int x = COLS/2 - total_score_width/2 + words.sprites[0].width/2;
    int y = LINES - 1 - words.sprites[0].height/2;
    if (status == LOOSE)
    {
        color = MENU_RED_BORDERS;
        system("aplay -q sound_effect/Gameover.wav > /dev/null 2>&1 &");
    }
    else if(status == WIN)
    {
        color = MENU_GREEN_BORDERS;
        system("aplay -q sound_effect/Win.wav > /dev/null 2>&1 &");
    }
    clear();
    //a seconda di se abbiamo perso o vinto stampiamo lo sprite di vittorio o di sconfitta
    print_sprite_from_file(endgame, status, COLS/2,LINES/2, color,win);
    //e sotto stampiamo lo score
    print_sprite_from_file(words, 0, x, y,color,win);
    x += words.sprites[0].width/2 + SPACE + (numbers.sprites[0].width * integer_digits(score))/2;
    print_number(score, x, y, color,win);
    refresh();
    usleep( 5 * SEC_TO_MICRO);
    getch();
    if (status == LOOSE)
    {
        system("pkill -f sound_effect/Gameover.wav");
    }
    else if(status == WIN)
    {
        system("pkill -f sound_effect/Win.wav");
    }
}
/**
 * serve a stampare spazi bianchi solitamente lo usiamo per cancellare bottoni ecc..
 * @param start_y posizione y da cui iniziare
 * @param start_x posizione x da cui iniziare
 * @param row righe da fare
 * @param col colonne da fare
 * @param win finestra di stampa
 */
void clear_a_bit(int start_y, int start_x, int row, int col, WINDOW *win)
{
    for (int i = start_y; i < start_y+row; ++i)
    {
        for (int j = start_x; j < start_x + col; ++j)
        {
            print_char(' ', j, i, MENU_GREEN_BORDERS, false, win);
        }
    }

}
/**
 * funzione per l'individuazione degli * nel file dei binds , ci
 * serviranno queste posizoni per stampare i nuovi custom binds a schemro e nel file
 */
void find_binds_pos()
{
    long int pos;
    int c ;
    FILE *fp = NULL;
    fp= fopen(BINDS_BACKUP,"r");
    if(fp == NULL)
    {
        exit(FILE_ER);
    }

    for (int i = W_B  ; i < binds.sprites_counter;i++ )
    {
        //inzio del file
        fseek(fp, binds.sprites[i].start_pos, SEEK_SET);
        do
        {
            //salviamo la posizone dell'* appena trovato
            pos = ftell(fp);
            c = fgetc(fp);
        }while(c != '*' && c != EOF);

        //mettiamo le posizioni nei corrispettivi array
        if(i < CUSTOM_BINDS)
        {
            binds_pos[i%CUSTOM_BINDS] = pos;
        }
        else
        {
            selected_binds_pos[i%CUSTOM_BINDS] = pos;
        }
    }

    fclose(fp);


}
/**
 * stampa dentro al file binds i custom binds attuali
 * @param custom_binds mappatura dei tasti
 * @param reset reset del file
 */
void print_binds(int custom_binds[], bool reset)
{
    char stringa[BINDS_NAME_WIDTH+1];
    FILE *fp = NULL;

    fp = fopen(binds.file_name, "r+");
    if(fp == NULL)
    {
        exit(FILE_ER);
    }

    for (int i = 0; i < binds.sprites_counter; ++i)
    {
        if(i < CUSTOM_BINDS)
        {
            //ci spostiamo posizione alla posizone del bottone corrispondente a i e attraverso il modulo ci
            //possiamo spostare alla posizione del bottone corrispondente quando è selezionato
            fseek(fp, binds_pos[i%CUSTOM_BINDS], SEEK_SET);
        }
        else
        {
            //ci posizione alla posizone del bottone corrispondente a i e attraverso il modulo ci
            //possiamo spostare alla posizione del bottone corrispondente quando è selezionato
            fseek(fp, selected_binds_pos[i%CUSTOM_BINDS], SEEK_SET);
        }
        //se true reimposta i tasti customizabili all'interno dei file stampando sostituendoli con un asterisco
        if(reset)
        {
            bind_to_string(-1, stringa);
        }
            //altrimenti imposta i tasti customizzabili attuali
        else
        {
            bind_to_string(custom_binds[i%CUSTOM_BINDS], stringa);
        }

        fprintf(fp, "%s", stringa);
    }
    fclose(fp);
}