//CINMEA SEAT-BOOKING SYSTEM
#include <stdio.h>
#include <string.h>

#define ROW 15
#define COL 24
#define MOVIES 10
#define THEATRES 6
#define SHOWS_PER_THEATRE 3

struct Movie {
    char title[60];
};

struct Show {
    char time[16];  
    int movieIndex;       
    int seats[ROW][COL]; 
};

struct Theatre {
    char name[60];
    struct Show shows[SHOWS_PER_THEATRE];
};

struct Movie movies[MOVIES];
struct Theatre theatres[THEATRES];
const float TICKET_PRICE = 150.0f;

void initData();
void showMovieList();
void listTheatresPlayingMovie(int movieIdx);
void showTheatreShows(int theatreIdx);
void seatLayout(int theatreIdx, int showIdx);
void bookSingleSeat(int theatreIdx, int showIdx);
void bookBlockSeats(int theatreIdx, int showIdx);
void cancelSeat(int theatreIdx, int showIdx);
int getInt();
void flushInput();

int main() {
    initData();

    while (1) {
        int movieChoice;
        printf("\n\n================================ CINEMA TICKET BOOKING SYSTEM ================================\n");
        showMovieList();
        printf("Enter movie number to see theatres (0 to exit): ");
        movieChoice = getInt();
        if (movieChoice == 0) break;
        printf("\n\n");
        if (movieChoice < 1 || movieChoice > MOVIES) {
            printf("Invalid movie choice. Try again.\n");
            continue;
        }
        int movieIdx = movieChoice - 1;
        printf("--------------------------------------------------\n");

        listTheatresPlayingMovie(movieIdx);
        printf("Enter theatre number to select theatre (0 to go back): ");
        int theatreChoice = getInt();
        if (theatreChoice == 0) continue;
        if (theatreChoice < 1 || theatreChoice > THEATRES) {
            printf("Invalid theatre choice. Going back.\n");
            continue;
        }
        int theatreIdx = theatreChoice - 1;
 
        int availableShows = 0;
        for (int s = 0; s < SHOWS_PER_THEATRE; ++s) {
            if (theatres[theatreIdx].shows[s].movieIndex == movieIdx) {
                availableShows++;
            }
        }
        if (availableShows == 0) {
            printf("Selected theatre does not play that movie. Going back.\n");
            continue;
        }

        printf("-----------------------------------------------------------------\n");
        showTheatreShows(theatreIdx);
        printf("Enter show number (1-%d) for theatre (0 to go back): ", SHOWS_PER_THEATRE);
        int showChoice= getInt();
        if (showChoice == 0) continue;
        if (showChoice < 1 || showChoice > SHOWS_PER_THEATRE) {
            printf("\nInvalid show choice. Going back.\n");
            continue;
        }
        int showIdx = showChoice - 1;

        if (theatres[theatreIdx].shows[showIdx].movieIndex != movieIdx) {
            printf("\nThat show is not playing the selected movie. Going back.\n");
            continue;
        }

        printf("-----------------------------------------------------------------------------\n");
        printf("\nSelected: Movie: %s\nTheatre: %s\nShow time: %s\nTicket price (fixed): %.2f\n",
               movies[movieIdx].title, theatres[theatreIdx].name,
               theatres[theatreIdx].shows[showIdx].time, TICKET_PRICE);

        printf("\n--------------------------------------------------------\n");
        seatLayout(theatreIdx,showIdx);
        while (1) {
            printf("\n-- Theatre Menu (Theatre: %s | Show: %s) --\n", theatres[theatreIdx].name,
                   theatres[theatreIdx].shows[showIdx].time);
            printf("1. View seat layout\n");
            printf("2. Book single seat\n");
            printf("3. Book block of seats (contiguous in same row)\n");
            printf("4. Cancel booking\n");
            printf("5. Back to movie list\n");
            printf("Enter choice: ");
            int opt= getInt();
            if (opt == 1) seatLayout(theatreIdx, showIdx);
            else if (opt == 2) bookSingleSeat(theatreIdx, showIdx);
            else if (opt == 3) bookBlockSeats(theatreIdx, showIdx);
            else if (opt == 4) cancelSeat(theatreIdx, showIdx);
            else if (opt == 5) break;
            else printf("Invalid option. Try again.\n");
        }
    }
    printf("\n\n");
    printf("Thank you for using the Cinema Booking System.\n");
    printf("Exiting...\n.\n.\n.\n.\n");
    return 0;
}


int getInt() {
    int x;
    if (scanf("%d", &x) != 1) {
        flushInput();
        return -1;
    }
    flushInput();
    return x;
}
void flushInput() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}


void initData() {
    
    strcpy(movies[0].title, "KALKI 2898 AD");
    strcpy(movies[1].title, "RAJASAAB");
    strcpy(movies[2].title, "SALAAR");
    strcpy(movies[3].title, "SAAHO");
    strcpy(movies[4].title, "FAUZI");
    strcpy(movies[5].title, "BAAHUBALI");
    strcpy(movies[6].title, "VARANASI");
    strcpy(movies[7].title, "THE PARADISE");
    strcpy(movies[8].title, "THEY CALL HIM OG");
    strcpy(movies[9].title, "SPIRIT");

    strcpy(theatres[0].name, "Sandhya 70MM");
    strcpy(theatres[1].name, "Sudarshan 35MM");
    strcpy(theatres[2].name, "Devi 70MM");
    strcpy(theatres[3].name, "Gokul Theatre");
    strcpy(theatres[4].name, "Mythri Theatres, Vimal 70MM");
    strcpy(theatres[5].name, "Sri Ramulu Theatre");

    const char *defaultTimes[SHOWS_PER_THEATRE] = {"10:00AM", "02:30PM", "07:30PM"};
    int mapping[THEATRES][SHOWS_PER_THEATRE] = {
        {0, 1, 2}, 
        {3, 4, 5}, 
        {6, 7, 8}, 
        {1, 2, 9},
        {0, 3, 6}, 
        {4, 5, 7}  
    };
    for (int t = 0; t < THEATRES; ++t) {
        for (int s = 0; s < SHOWS_PER_THEATRE; ++s) {
            strncpy(theatres[t].shows[s].time, defaultTimes[s], sizeof(theatres[t].shows[s].time)-1);
            theatres[t].shows[s].time[sizeof(theatres[t].shows[s].time)-1] = '\0';
            theatres[t].shows[s].movieIndex = mapping[t][s];

            for (int r = 0; r < ROW; ++r)
                for (int c = 0; c < COL; ++c)
                    theatres[t].shows[s].seats[r][c] = 0;
        }
    }
}

void showMovieList() {
    printf("\nMovies available:\n");
    for (int i = 0; i < MOVIES; ++i) {
        printf("%2d. %s\n", i+1, movies[i].title);
    }
}

void listTheatresPlayingMovie(int movieIdx) {
    printf("\nTheatres playing \"%s\":\n", movies[movieIdx].title);
    int found = 0;
    for (int t = 0; t < THEATRES; ++t) {

        for (int s = 0; s < SHOWS_PER_THEATRE; ++s) {
            if (theatres[t].shows[s].movieIndex == movieIdx) {
                printf("enter %d for %s\n", t+1, theatres[t].name);
                found = 1;
                break;
            }
        }
    }
    if (!found) {
        printf("No theatres currently playing this movie.\n");
    }
}

void showTheatreShows(int theatreIdx) {
    printf("\nShows for theatre: %s\n", theatres[theatreIdx].name);
    for (int s = 0; s < SHOWS_PER_THEATRE; ++s) {
        int midx = theatres[theatreIdx].shows[s].movieIndex;
        const char *mname = (midx >= 0 && midx < MOVIES) ? movies[midx].title : "No Movie";
        printf(" %d) %s  |  %s\n", s+1, theatres[theatreIdx].shows[s].time, mname);
    }
}

void seatLayout(int theatreIdx, int showIdx) {
    struct Show *sh = &theatres[theatreIdx].shows[showIdx];
    int midx = sh->movieIndex;
    printf("----------------------------------------------------------------------------\n");
    printf("\nSeat layout - Theatre: %s | Show: %s | Movie: %s\n",
           theatres[theatreIdx].name, sh->time,
           (midx>=0?movies[midx].title:"No Movie"));


    printf("      ");
    for (int c = 0; c < COL; ++c) printf("%2d ", c);
    printf("\n");

    for (int r = 0; r < ROW; ++r) {
        printf("Row%2d ", r);
        for (int c = 0; c < COL; ++c) {
            printf(" %c ", (sh->seats[r][c] ? 'X' : 'O'));
        }
        printf("\n");
    }
    printf("\nLegend: O = available, X = booked\n");
    printf("\n-----------------------------------------------------------------------------\n");
}

void bookSingleSeat(int theatreIdx, int showIdx) {
    struct Show *sh = &theatres[theatreIdx].shows[showIdx];
    int r, c;
    printf("Enter row and column to book (row col): ");
    if (scanf("%d %d", &r, &c) != 2) {
        flushInput();
        printf("Invalid input.\n");
        return;
    }
    flushInput();
    if (r < 0 || r >= ROW || c < 0 || c >= COL) {
        printf("Invalid seat indices.\n");
        return;
    }
    if (sh->seats[r][c] == 1) {
        printf("Seat is already booked.\n");
        return;
    }

    char name[80];
    printf("Enter your name (no newline): ");
    if (fgets(name, sizeof(name), stdin) == NULL) {
        name[0] = '\0';
    } else {

        name[strcspn(name, "\n")] = '\0';
    }

    sh->seats[r][c] = 1;
    printf("\n---------------------------------------------------------------\n");
    printf("Booking confirmed for %s.\nMovie: %s\nTheatre: %s\nShow: %s\nSeat: Row %d Col %d\nPrice: %.2f\n",
           name[0]?name:"Customer", movies[sh->movieIndex].title,
           theatres[theatreIdx].name, sh->time, r, c, TICKET_PRICE);
    printf("\n---------------------------------------------------------------\n");
}

void bookBlockSeats(int theatreIdx, int showIdx) {
    struct Show *sh = &theatres[theatreIdx].shows[showIdx];
    int r, c, n;
    printf("Enter starting row and starting column (row col): ");
    if (scanf("%d %d", &r, &c) != 2) { flushInput(); printf("Invalid input.\n"); return; }
    printf("Enter number of contiguous seats to book: ");
    if (scanf("%d", &n) != 1) { flushInput(); printf("Invalid input.\n"); return; }
    flushInput();

    if (r < 0 || r >= ROW || c < 0 || c >= COL || n <= 0 || c + n > COL) {
        printf("Invalid range.\n");
        return;
    }
    for (int i = 0; i < n; ++i) {
        if (sh->seats[r][c+i] == 1) {
            printf("One or more seats in the requested block are already booked. Aborting.\n");
            return;
        }
    }

    char name[80];
    printf("Enter your name (no newline): ");
    if (fgets(name, sizeof(name), stdin) == NULL) name[0] = '\0';
    name[strcspn(name, "\n")] = '\0';

    for (int i = 0; i < n; ++i) sh->seats[r][c+i] = 1;
    printf("\n-----------------------------------------------------------------------------------\n");
    printf("Block booking confirmed for %s.\nMovie: %s\nTheatre: %s\nShow: %s\nSeats: Row %d Col %d to Col %d\nTotal price: %.2f\n",
           name[0]?name:"Customer", movies[sh->movieIndex].title,
           theatres[theatreIdx].name, sh->time, r, c, c+n-1, TICKET_PRICE * n);
    printf("----------------------------------------------------------------------------------------\n");
}

void cancelSeat(int theatreIdx, int showIdx) {
    struct Show *sh = &theatres[theatreIdx].shows[showIdx];
    int r, c;
    printf("Enter row and column to cancel (row col): ");
    if (scanf("%d %d", &r, &c) != 2) { flushInput(); printf("Invalid input.\n"); return; }
    flushInput();
    if (r < 0 || r >= ROW || c < 0 || c >= COL) {
        printf("Invalid seat indices.\n");
        return;
    }
    if (sh->seats[r][c] == 0) {
        printf("Seat is not booked.\n");
        return;
    }
    sh->seats[r][c] = 0;
    printf("-------\n\nSeat Row %d Col %d cancellation successful.\n-----------\n", r, c);
}
