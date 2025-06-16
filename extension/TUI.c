#include <curl/curl.h>
#include <ncurses.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <stdbool.h>

#include "GPIO_Reader.h"

#define MIN(a, b) a < b ? a : b

#define NO_DATA 3
#define EXPECTED_G_VAL 9.81
#define VARIANCE_G_VAL 0.981

#define SLEEP_TIME 1

#define YPADDING 2
#define XPADDING 5

// convert double pair to string as { first, second }
void doublepair_tostr(char *buffer, DoublePair dp) {
    sprintf(buffer, "{ %lf, %lf }", dp.first, dp.second);
}

WINDOW* create_window(int ysize, int xsize) 
{   
    WINDOW *window = newwin(ysize, xsize, 0, 0);
    refresh();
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
    return rand() % 20;
}

// if g is 9.81, the hashes will cover half the width
int calculate_no_hashes(double g_val, int no_cols) {
    int no_hashes = g_val / EXPECTED_G_VAL * no_cols / 2;
    // caps number of hashes to avoid wraparound
    return MIN(no_hashes, no_cols - XPADDING - 3);
}

bool is_g_val_outlier(double g_val) {
    return g_val < EXPECTED_G_VAL - VARIANCE_G_VAL ||
           g_val > EXPECTED_G_VAL + VARIANCE_G_VAL;
}

int main() {
    initscr();

    int ymax, xmax;
    getmaxyx(stdscr, ymax, xmax);

    start_color();

    // hide keypresses
    cbreak();
    noecho();

    // Check if terminal supports colors
    if (!has_colors()) {
        endwin();
        printf("Your terminal does not support color\n");
        return 1;
    }

    init_pair(1, COLOR_RED, COLOR_BLACK);
    init_pair(2, COLOR_GREEN, COLOR_BLACK);
    init_pair(3, COLOR_WHITE, COLOR_BLACK);

    const int red = COLOR_PAIR(1);
    const int green = COLOR_PAIR(2);
    const int white = COLOR_PAIR(3);
    
    WINDOW *window = create_window(ymax, xmax);

    wbkgd(window, white);
    wrefresh(window);

    while(1) {  
        wclear(window);
        box(window, 0, 0);

        int ypadding = YPADDING; 

        DoublePair coord = { get_latitude(), get_longitude() };
        double air_qual = get_air_qual();
        double g_val = get_g_val();

        char coord_buffer[100];
        doublepair_tostr(coord_buffer, coord);
        mvwprintw(window, ypadding, XPADDING, "Coordinate: %s", coord_buffer);

        ypadding += ymax / NO_DATA;
        mvwprintw(window, ypadding, XPADDING, "Air Quality: %lf", air_qual);

        ypadding += ymax / NO_DATA;
        mvwprintw(window, ypadding, XPADDING, "g Value: %lf", g_val);
        int no_hashes = calculate_no_hashes(g_val, xmax);
        char hash_buffer[no_hashes + 1];
        char *ptr = hash_buffer;
        for (int i = 0; i < no_hashes; i++) {
            ptr += sprintf(ptr, "#");
        }
        // print if green if actual close enough to expected
        // else red if g val is outlier
        int color = is_g_val_outlier(g_val) ? red : green;
        wattron(window, color);
        mvwprintw(window, ypadding + 1, XPADDING, "%s", hash_buffer);
        wattroff(window, color);

        wrefresh(window);

        sleep(SLEEP_TIME);
    }

    getch();

    endwin();

    return 0;
}