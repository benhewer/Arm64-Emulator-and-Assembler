#include <curl/curl.h>
#include <ncurses.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <stdbool.h>
#include <panel.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#include "GPIO_Reader.h"

#define MIN(a, b) a < b ? a : b

#define WINDOW_YSIZE 25
#define WINDOW_XSIZE 100

#define COLOR_GREY 8
#define COLOR_DEFAULT -1

#define HEADER_YSIZE 5

#define EXPECTED_G_VAL 1
#define VARIANCE_G_VAL 0.1

#define SLEEP_TIME 1

#define MAP_XSTART 2
#define MAP_YSTART HEADER_YSIZE
#define MAP_XSIZE (WINDOW_XSIZE / 2 - MAP_XSTART)
#define MAP_YSIZE (WINDOW_YSIZE / 2)

#define YPADDING 2
#define XPADDING (MAP_XSTART + MAP_XSIZE) + 4

// lat and long of huxley
#define STARTLAT 51.498860
#define STARTLONG -0.178899

// +- 0.01 degrees around centre (and scaled by aspect ratio for longitude)
#define LAT_RANGE 0.01
#define LONG_RANGE (LAT_RANGE * MAP_YSIZE / (double) MAP_XSIZE)

#define NO_RECENT_COORDS 3

#define RIGHT_PADDING 9
#define RIGHT_XSIZE (WINDOW_XSIZE - (MAP_XSIZE + 4))
#define RIGHT_XCENTRE(strlen) (XPADDING + (RIGHT_XSIZE - strlen) / 2 - 2)

#define WINDOW_YCENTRE (HEADER_YSIZE + (WINDOW_YSIZE - HEADER_YSIZE) / 2)

double latitude = STARTLAT;
double longitude = STARTLONG;

WINDOW* create_window(int ysize, int xsize, int ystart, int xstart) {   
    WINDOW *window = newwin(ysize, xsize, ystart, xstart);
    refresh();
    return window;
}

double rand_between(double min, double max) {
    return min + (rand() / (double) RAND_MAX) * (max - min);
}

double get_latitude() {
    return latitude + rand_between(-0.0005, 0.0005);
}

double get_longitude() {
    return longitude + rand_between(-0.0005, 0.0005);
}

int get_air_qual() {
    return rand() % 2;
}

double get_g_val() {
    return rand() / (double) RAND_MAX * 2;
}

// if g is expected val, the hashes will cover half the width
int calculate_no_hashes(double g_val, int no_cols) {
    int no_hashes = (g_val / EXPECTED_G_VAL) * (no_cols / 2);
    // caps number of hashes to avoid wraparound
    return MIN(no_hashes, no_cols);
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
void update_recent_coords(int no_coords, DoublePair recent_coords[], DoublePair new_coords) {
    for (int i = no_coords - 2; i >= 0; i--) {
        recent_coords[i + 1] = recent_coords[i];
    }
    recent_coords[0] = new_coords;
}

char *get_direction_label(DoublePair prev, DoublePair curr) {
    double dlat = curr.first - prev.first;
    double dlon = curr.second - prev.second;

    if (dlat > 0.0001 && dlon > 0.0001) return "NE";
    if (dlat > 0.0001 && dlon < -0.0001) return "NW";
    if (dlat < -0.0001 && dlon > 0.0001) return "SE";
    if (dlat < -0.0001 && dlon < -0.0001) return "SW";
    if (dlat > 0.0001) return "North";
    if (dlat < -0.0001) return "South";
    if (dlon > 0.0001) return "East";
    if (dlon < -0.0001) return "West";
    return "Stationary";
}

// we gonna have a socket listener here yay


static void get_data(int sock) {
    struct sockaddr_in server_addr = {0};
    ssize_t addr_len = sizeof(server_addr);

    int conn = accept(sock, (struct sockaddr *)&server_addr, (socklen_t *) &addr_len);


    if (conn < 0) {
        puts("accept failed");
        return;
    }

    char buffer[1024];

    ssize_t bytes_received = recv(conn, buffer, sizeof(buffer) - 1, 0);

    if (bytes_received < 0) {
        puts("recv failed");
        close(conn);
        return;
    } else if (bytes_received == 0) {
        close(conn);
        return;
    }


    buffer[bytes_received] = '\0'; // null terminate

    printf("Received: %s\n", buffer);

    close(conn);
}

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr = {0};
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY); // listen on all interfaces
    server_addr.sin_port = htons(6969);

    bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));
    listen(sock, 10);

    while (1) {
        get_data(sock);
        sleep(1);
    }


    initscr();

    start_color();
    use_default_colors();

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

    init_pair(1, COLOR_RED, COLOR_DEFAULT);
    init_pair(2, COLOR_GREEN, COLOR_DEFAULT);
    init_pair(3, COLOR_WHITE, COLOR_DEFAULT);
    init_pair(4, COLOR_GREY, COLOR_DEFAULT);

    const int red = COLOR_PAIR(1);
    const int green = COLOR_PAIR(2);
    const int white = COLOR_PAIR(3);
    const int grey = COLOR_PAIR(4);
    
    // main window containing the whole terminal
    WINDOW *main = create_window(WINDOW_YSIZE, WINDOW_XSIZE, 0, 0);
    wbkgd(main, white);
    wrefresh(main);


    // header window to display the title
    WINDOW *header = create_window(HEADER_YSIZE, WINDOW_XSIZE, 0, 0);
    box(header, 0, 0);

    wbkgd(header, white);
    char *str = "SENSOR MONITORING TERMINAL";
    mvwprintw(header, HEADER_YSIZE / 2, (WINDOW_XSIZE - strlen(str)) / 2, "%s", str);

    WINDOW *map = create_window(MAP_YSIZE, MAP_XSIZE, MAP_YSTART, MAP_XSTART);
    wbkgd(map, white);

    // the header_panel will be displayed above the main_panel
    new_panel(main);
    new_panel(header);
    // the map_panel is on top
    new_panel(map);


    // set most recent coords to current coord
    DoublePair curr_coord = { get_latitude(), get_longitude() };
    DoublePair recent_coords[] = { curr_coord, curr_coord, curr_coord };

    while (1) {
        // clear main
        werase(main);

        // clear map
        werase(map);
        box(map, 0, 0);

        DoublePair coord = { get_latitude(), get_longitude() };
        int air_qual = get_air_qual();
        double g_val = get_g_val();

        // N, E, S, W on each side of the map
        mvwprintw(map, 0, MAP_XSIZE / 2, "N");
        mvwprintw(map, MAP_YSIZE / 2, MAP_XSIZE - 1, "E");
        mvwprintw(map, MAP_YSIZE - 1, MAP_XSIZE / 2, "S");
        mvwprintw(map, MAP_YSIZE / 2, 0, "W");

        int map_bottom = MAP_YSTART + MAP_YSIZE;
        int map_left = MAP_XSTART;

        char *map_str = "Map";
        mvwprintw(main, map_bottom, map_left + (MAP_XSIZE - strlen(map_str)) / 2 + 1, "%s", map_str);

        DoublePair prev_coord = recent_coords[0];
        // align coordinate with the bottom of the map
        mvwprintw(main, map_bottom + 2, map_left + 1, "Current Latitude:        %lf\n", coord.first);
        mvwprintw(main, map_bottom + 3, map_left + 1, "Current Longitude:       %lf\n", coord.second);
        mvwprintw(main, map_bottom + 4, map_left + 1, "Current Direction:       %s", get_direction_label(prev_coord, coord));

        
        const int no_data = 2;
        int ypadding = YPADDING + HEADER_YSIZE; 

        char *air_qual_str = "Detecting air quality...";
        mvwprintw(main, ypadding + 1, RIGHT_XCENTRE(strlen(air_qual_str)), "%s", air_qual_str);

        char *status_str;
        if (air_qual == 1) {
            wattron(main, red);
            status_str = "WARNING: CO / SMOKE DETECTED!";
        } else {
            wattron(main, green);
            status_str = "Safe: No CO or smoke detected";
        }
        mvwprintw(main, ypadding + 3, RIGHT_XCENTRE(strlen(status_str)), "%s", status_str);
        wattroff(main, green);
        wattroff(main, red);

        ypadding += get_even_padding(YPADDING, WINDOW_YSIZE, no_data);

        const int width = 5;
        const int precision = 4;
        char *g_val_str = "Value of g detected: ";

        mvwprintw(main, ypadding, RIGHT_XCENTRE(strlen(g_val_str)) - (width / 2 + 2), "%s%*.*lf", g_val_str, width, precision, g_val);

        int no_hashes = calculate_no_hashes(g_val, WINDOW_XSIZE - XPADDING - RIGHT_PADDING);
        char hash_buffer[no_hashes + 1];
        char *ptr = hash_buffer;
        for (int i = 0; i < no_hashes; i++) {
            ptr += sprintf(ptr, "#");
        }
        // print if green if actual close enough to expected
        // else red if g val is outlier
        int color = is_g_val_outlier(g_val) ? red : green;
        wattron(main, color);
        mvwprintw(main, ypadding + 2, XPADDING, "%s", hash_buffer);
        wattroff(main, color);

        // displays most recent positions as grey *
        wattron(map, grey);
        for (int i = 0; i < NO_RECENT_COORDS; i++) {
            DoublePair recent_coord = recent_coords[i];
            mvwprintw(map, get_map_y(recent_coord.first), get_map_x(recent_coord.second), "*");
        }
        wattron(map, grey);

        wattron(map, red);
        // set the users location to *
        mvwprintw(map, get_map_y(coord.first), get_map_x(coord.second), "*");
        wattroff(map, red);

        // redraw the box around the terminal
        box(main, 0, 0);

        // draw horizontal line through right middle
        wmove(main, WINDOW_YCENTRE - 1, XPADDING - 2);
        whline(main, ACS_HLINE, WINDOW_XSIZE - XPADDING - RIGHT_PADDING + 2);

        // draw vertical line down middle
        wmove(main, HEADER_YSIZE, WINDOW_XSIZE / 2 + 1);
        wvline(main, ACS_VLINE, WINDOW_YSIZE - HEADER_YSIZE - 1);

        // update recent coords to have the current coord
        update_recent_coords(NO_RECENT_COORDS, recent_coords, coord);

        // displays new changes
        update_panels();
        doupdate();

        sleep(SLEEP_TIME);
    }

    getch();

    endwin();

    return 0;
}