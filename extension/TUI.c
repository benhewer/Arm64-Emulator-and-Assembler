#include <curl/curl.h>
#include <ncurses.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <stdbool.h>
#include <panel.h>
#include <string.h>

#include "GPIO_Reader.h"

#define MIN(a, b) a < b ? a : b

#define COLOR_GREY 8

#define HEADER_YSIZE 5

#define EXPECTED_G_VAL 1
#define VARIANCE_G_VAL 0.1

#define SLEEP_TIME 1

#define YPADDING (HEADER_YSIZE + 2)
#define XPADDING 5

#define MAP_XSIZE 40
#define MAP_YSIZE 10
#define MAP_XSTART 50
#define MAP_YSTART 5

// lat and long of huxley
#define STARTLAT 51.498860
#define STARTLONG -0.178899

// +- 0.01 degrees around centre (and scaled by aspect ratio for longitude)
#define LAT_RANGE 0.01
#define LONG_RANGE (LAT_RANGE * MAP_YSIZE / (double) MAP_XSIZE)

double latitude = STARTLAT;
double longitude = STARTLONG;

// convert double pair to string as { first, second }
void doublepair_tostr(char *buffer, DoublePair dp) {
    sprintf(buffer, "{ %lf, %lf }", dp.first, dp.second);
}

WINDOW* create_window(int ysize, int xsize, int ystart, int xstart) {   
    WINDOW *window = newwin(ysize, xsize, ystart, xstart);
    refresh();
    return window;
}

double rand_between(double min, double max) {
    return min + (rand() / (double)RAND_MAX) * (max - min);
}

double get_latitude() {
    return latitude + rand_between(-0.0005, 0.0005);
}

double get_longitude() {
    return longitude + rand_between(-0.0005, 0.0005);
}

double get_air_qual() {
    return rand() % 10;
}

double get_g_val() {
    return rand() / (double) RAND_MAX * 2;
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

int get_even_padding(int start, int end, int no_items) {
    return (end - start) / no_items;
}

int get_map_x(double longitude) {
    return (int) ((longitude - (STARTLONG - LONG_RANGE)) / (2 * LONG_RANGE) * MAP_XSIZE);
}

int get_map_y(double latitude) {
    return (int) ((STARTLAT + LAT_RANGE - latitude) / (2 * LAT_RANGE) * MAP_YSIZE);
}

// sets recent_coords[0] to be new_coords and shifts the other coords down the array
void update_recent_coords(int no_coords, DoublePair **recent_coords, DoublePair new_coords) {
    for (int i = no_coords - 1; i >= 0; i--) {
        recent_coords[i + 1] = recent_coords[i];
    }
    recent_coords[0] = new_coords;
}

// MAP TODO: add arrow direction since last time
//           greyed out stars to represent older locations

int main() {
    initscr();

    int ymax, xmax;
    getmaxyx(stdscr, ymax, xmax);

    start_color();

    // hide keypresses
    cbreak();
    noecho();
    
    // hide cursor
    curs_set(0);

    // Check if terminal supports colors
    if (!has_colors()) {
        endwin();
        printf("Your terminal does not support color\n");
        return 1;
    }

    init_pair(1, COLOR_RED, COLOR_BLACK);
    init_pair(2, COLOR_GREEN, COLOR_BLACK);
    init_pair(3, COLOR_WHITE, COLOR_BLACK);
    init_pair(4, COLOR_GREY, COLOR_BLACK);

    const int red = COLOR_PAIR(1);
    const int green = COLOR_PAIR(2);
    const int white = COLOR_PAIR(3);
    const int grey = COLOR_PAIR(4);
    
    // main window containing the whole terminal
    WINDOW *main = create_window(ymax, xmax, 0, 0);
    wbkgd(main, white);
    wrefresh(main);

    // header window to display the title
    WINDOW *header = create_window(HEADER_YSIZE, xmax, 0, 0);
    box(header, 0, 0);

    wbkgd(header, white);
    char *str = "SENSOR MONITORING TERMINAL";
    mvwprintw(header, HEADER_YSIZE / 2, (xmax - strlen(str)) / 2, "%s", str);

    WINDOW *map = create_window(MAP_YSIZE, MAP_XSIZE, MAP_YSTART, MAP_XSTART);
    wbkgd(map, white);

    // the header_panel will be displayed above the main_panel
    PANEL *main_panel = new_panel(main);
    PANEL *header_panel = new_panel(header);
    // the map_panel is on top
    PANEL *map_panel = new_panel(map);

    while(1) {  
        // clear main
        werase(main);
        box(main, 0, 0);

        // clear map
        werase(map);
        box(map, 0, 0);

        const int no_data = 3;

        int ypadding = YPADDING; 

        DoublePair coord = { get_latitude(), get_longitude() };
        double air_qual = get_air_qual();
        double g_val = get_g_val();

        char coord_buffer[100];
        doublepair_tostr(coord_buffer, coord);
        mvwprintw(main, ypadding, XPADDING, "Coordinate: %s", coord_buffer);

        ypadding += get_even_padding(YPADDING, ymax, no_data);
        mvwprintw(main, ypadding, XPADDING, "Air Quality: %lf", air_qual);

        ypadding += get_even_padding(YPADDING, ymax, no_data);
        mvwprintw(main, ypadding, XPADDING, "g Value: %lf", g_val);
        int no_hashes = calculate_no_hashes(g_val, xmax);
        char hash_buffer[no_hashes + 1];
        char *ptr = hash_buffer;
        for (int i = 0; i < no_hashes; i++) {
            ptr += sprintf(ptr, "#");
        }
        // print if green if actual close enough to expected
        // else red if g val is outlier
        int color = is_g_val_outlier(g_val) ? red : green;
        wattron(main, color);
        mvwprintw(main, ypadding + 1, XPADDING, "%s", hash_buffer);
        wattroff(main, color);

        // set the users location to *
        mvwprintw(map, get_map_y(coord.first), get_map_x(coord.second), "*");

        // displays new changes
        update_panels();
        doupdate();

        sleep(SLEEP_TIME);
    }

    getch();

    endwin();

    return 0;
}