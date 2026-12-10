//
// Created by pisellon on 25/01/24.
//
#include "declarations.h"


/**
 * mappatura dei tasti
 * @param custom_binds
 * @return
 */
int custom_input(int custom_binds[])
{
    int c = getch();

    ///in poche parole se hai premuto lo stesso tasto che hai impostato come custom_bind
    ///restituirai i tasti di defaul che funzionano in tutte le funzioni

    if(c == custom_binds[W_B])
    {
        c = KEY_UP;
    }
    else if(c == custom_binds[A_B])
    {
        c = KEY_LEFT;
    }
    else if(c == custom_binds[S_B])
    {
        c = KEY_DOWN;
    }
    else if(c == custom_binds[D_B])
    {
        c = KEY_RIGHT;
    }
    else if(c == custom_binds[SPACE_B])
    {
        c = ENTER;
    }
    else if(c == custom_binds[PAUSE_B])
    {
        c = ESC;
    }

    return c;
}

/**
 * Controllo per vedere se il tasto selezionato è valido
 * @param bind tasto scelto
 * @param custom_binds tasti impostati
 * @param bind_page tasto che si sta provando a cambiare
 * @return
 */
bool free_bind(int bind, int custom_binds[], Binds_pages bind_page)
{
    //non si potranno scegliere tasti non stampabili dall'ascii e la Q essendo un tasto standard non si può cambiare
    if((bind < SPACE_BAR || bind > TILDE || bind == 'q') && bind != TAB)
    {
        return false;
    }

    //for che controlla se la lettera che stiamo selezionando è diversa da tutte le altre
    for (int i = W_B; i <= PAUSE_B; ++i)
    {
        if(i != bind_page)
        {
            if(bind == custom_binds[i])
            {
                return false;
            }
        }
    }

    return true;
}

/**
 * funzione che ci consente di stampare nel file tasti come
 * spazio e tab
 * @param bind
 * @param string
 */
void bind_to_string(int bind, char string[6])
{
    //facciamo un controllo per vedere se è stampabile e nel caso lo stampiamo all'interno del file
    if(bind >= SPACE_BAR+1 && bind <= TILDE)
    {

        sprintf(string, "  %c  ", bind);
    }
    //stampiamo space nel caso sia uno spazio
    else if(bind == SPACE_BAR)
    {

        sprintf(string, "SPACE");
    }
    //stampiamo una tabulazione nel caso sia una tabulazione
    else if (bind == TAB)
    {

        sprintf(string, " TAB ");
    }
    ///attenzione questo controllo è importante , quando chiudiamo il gioco questo andrà a resettare il file dei tasti
    ///se il gioco crasha bisogna cambiarlo a mano con questo altrimenti il codice potrebbe riscontrare qualche bug
    else if (bind == -1)
    {
        sprintf(string, "*    ");
    }

}
/**
 * per questa non credo ci sia bisogno di spiegazioni , iniziallizzazione dello scr ecc...
 */
void set_screen ()
{
    initscr();
    curs_set(0);
    noecho();
    cbreak();
    nodelay(stdscr, false);
    keypad(stdscr, true);
}
/**
 * funzione creata da noi e che a quanto pare era introvabile ovunque , abbiamo
 * dovuto leggere il manuale del terminale per capire bene e a fondo come funzionasse
 * e dopo diversi giorni abbiamo trovato il comando per creare un terminale in fullscreen
 * e poi abbiamo aggiunto un controllo per evitare che il programma si esegua in modo ricorsivo , creando un file e
 * controllandone la sua esistenza nell'esecuzione succesiva , se esiste il file con il nome scelto
 * eseguiamo il codice del gioco e cancelliamo
 * il file creato in modo tale che alla prossima esecuzione del gioco si possa rifare questo processo
 *
 */
void full_screen()
{
    FILE *fp = NULL;
    fp = fopen("FullScreen.txt","r");

    if(fp == NULL)
    {
        system("touch FullScreen.txt");
        //la parte finale serve a riconoscere il file eseguibile
        system("gnome-terminal --full-screen -- ./project.out");
        exit(0);
    }
    else
    {
        system("rm FullScreen.txt");
        sleep(1);
    }
}

/**
 * funzione che mi restituisce l'ora del giorno in nanosecondi
 * @return time_val
 */
long long get_nsec_time()
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);

    long long time_val = ts.tv_sec * SEC_TO_NANO + ts.tv_nsec;

    return time_val;
}
/**
 * funzione che mi genera un seed casuale migliore del solito srand
 * utilizzando la funzione per calcolare l'ora attuale in nanosecondi
 * e moltiplicando per il pid del processo
 * @return
 */
long long generate_seed()
{
    long long time = get_nsec_time();
    long pid = (long) getpid();

    return time*pid;
}
/**
 * funzione che mi genera un seed casuale migliore del solito srand
 * utilizzando la funzione per calcolare l'ora attuale in nanosecondi
 * e moltiplicando per l'id del thread
 * @return
 */
long long generate_thread_seed()
{
    long long time = get_nsec_time();
    long pid = (long) pthread_self();

    return time*pid;
}
/**
 * funzione che calcola e restituisce le cifre di un numero
 * es 100 = 3 cifre
 * @param n
 * @return restituisce le cifre di un numero
 */
int integer_digits (int n)
{
    int dig = 0;
    do
    {
        dig++;
        n /= 10;
    } while (n > 0);
    return dig;
}
/**
 * solita formula per il rand
 * @param min minimo del rand
 * @param max massimo del rand
 * @return numero casuale fra min e max
 */
int rand_int (int min, int max)
{
    return min + rand()%(max - min + 1);
}
/**
 * Calcolo di un numero casuale float
 * @param min
 * @param max
 * @return
 */
float rand_float (float min, float max)
{
    float random = (float)rand() / RAND_MAX; // Genera un float tra 0 e 1
    random = min + random * (max-min);

    return random;
}
/**
 * allocazione di una matrice
 * @param row righe
 * @param col colonne
 * @return matrice
 */
float** alloc_matrix(int row, int col)
{
    // Allocazione dinamica per gli array di puntatori alle righe
    float** matrix = (float**)malloc(row * sizeof(float*));

    if (matrix == NULL)
    {
        perror("Errore durante l'allocazione delle righe della matrice");
        exit(EXIT_FAILURE);
    }

    // Allocazione dinamica per ogni singola riga
    for (int i = 0; i < row; ++i)
    {
        matrix[i] = (float*)malloc(col * sizeof(float));

        if (matrix[i] == NULL)
        {
            perror("Errore durante l'allocazione delle colonne della matrice");
            exit(EXIT_FAILURE);
        }
    }

    return matrix;
}
/**
 * aggiunta di una riga alla matrice
 */
float** add_row_to_matrix(float** matrix, int raw, int col)
{
    // Usa realloc per aumentare il numero di righe
    matrix = (float**)realloc(matrix, (raw + 1) * sizeof(float*));

    if (matrix == NULL)
    {
        perror("Errore durante il ridimensionamento delle righe della matrice");
        exit(EXIT_FAILURE);
    }

    matrix[raw] = (float*)malloc(col * sizeof(float));

    if ( matrix[raw] == NULL) {
        perror("Errore durante l'allocazione delle colonne della nuova riga");
        exit(EXIT_FAILURE);
    }

    return matrix;
}
/**
 * deallocazione
 * @param matrix
 * @param row
 */
void free_matrix(float** matrix, int row)
{
    // Deallocazione delle singole righe
    for (int i = 0; i < row; ++i)
    {
        free(matrix[i]);
    }

    // Deallocazione dell'array di puntatori alle righe
    free(matrix);
}
