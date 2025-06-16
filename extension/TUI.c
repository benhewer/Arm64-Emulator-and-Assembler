#include <curl/curl.h>
#include <ncurses.h>
#include <stdlib.h>
#include <stdio.h>

#include "GPIO_Reader.h"

#define NO_DATA 3
#define EXPECTED_G_VAL 9.81
#define VARIANCE_G_VAL 0.981

// convert double pair to string as { first, second }
void doublepair_tostr(char *buffer, DoublePair dp) {
    sprintf(buffer, "{ %lf, %lf }", dp.first, dp.second);
}

WINDOW* create_window(int ysize, int xsize) 
{   
    WINDOW *window = newwin(ysize, xsize, 0, 0);
    refresh();
    box(window, 0, 0);
    return window;
}

double get_latitude() {
    return rand() % 10;
}

double get_longitude() {
    return rand() % 10;
}

double get_air_qual() {
    return rand() % 10;
}

double get_g_val() {
    return rand() % 10;
}

// if g is 9.81, the hashes will cover half the width
int calculate_no_hashes(double g_val, int no_cols) {
    return g_val / EXPECTED_G_VAL * no_cols / 2;
}

int main() {
    initscr();

    int ymax, xmax;
    getmaxyx(stdscr, ymax, xmax);

    WINDOW *window = create_window(ymax, xmax);

    // hide keypresses
    cbreak();
    noecho();

    DoublePair coord = { 1, 2 };
    double air_qual = 3;
    double g_val = 4;

    const int initial_ypadding = 2;
    const int xpadding = 5;
    
    int ypadding = initial_ypadding; 

    char coord_buffer[100];
    doublepair_tostr(coord_buffer, coord);
    mvwprintw(window, ypadding, xpadding, "Coordinate: %s", coord_buffer);

    ypadding += ymax / NO_DATA;
    mvwprintw(window, ypadding, xpadding, "Air Quality: %lf", air_qual);

    ypadding += ymax / NO_DATA;
    mvwprintw(window, ypadding, xpadding, "g Value: %lf", g_val);
    int no_hashes = calculate_no_hashes(get_g_val(), xmax);
    char hash_buffer[no_hashes];
    char *ptr = hash_buffer;
    for (int i = 0; i < no_hashes; i++) {
        ptr += sprintf(ptr, "#");
    }
    mvwprintw(window, ypadding + 1, xpadding, "%s", hash_buffer);

    wrefresh(window);

    getch();

    endwin();

    return 0;
}