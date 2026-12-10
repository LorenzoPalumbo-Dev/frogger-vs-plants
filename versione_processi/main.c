
#include "menu.h"

int main()
{
    //impostazione dello schermo intero e del volume
    full_screen();
    system("amixer sset Master 75% > /dev/null 2>&1 &");
    //impostazione di ncurses (schermo e colori)
    set_screen();
    set_color();
    //impostazione delle impostazioni di default
    Settings settings = {DEFAULT_CUSTOM_BINDS, DEFAULT_DIFFICULTY, DEFAULT_VOLUME};
    //lettura, allocazione e impostazione dei file contenenti gli sprite
    set_sprites_files(settings.custom_binds);
    //chiamata al main menu
    main_menu(&settings);
    //deallocazioe e reimpostazione dei file conteneti gli sprite
    free_sprites_files(settings.custom_binds);
    //chiusura di ncurses
    endwin();
    //reimpostazione del volume
    system("amixer sset Master 100% > /dev/null 2>&1 &");
    return 0;
}
