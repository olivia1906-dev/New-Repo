#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#ifdef _WIN32
    #include <windows.h>
    #define CLEAR "cls"
#else
    #include <unistd.h>
    #define CLEAR "clear"
#endif

// Fix input skipping
void flushInput() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Structure storing game stats
typedef struct {
    int totalChars;
    int correctChars;
    int errors;
    double timeTaken;
    double wpm;
    double accuracy;
    char original[300];
    char typed[300];
} GameStats;

/* ---------------- TEXT BANKS ---------------- */

char *easyTexts[] = {
    "The quick brown fox",
    "Hello world programming",
    "Code is poetry",
    "Learn C language",
    "Practice makes perfect",
    "Type fast and accurate",
    "Simple words only"
};

char *mediumTexts[] = {
    "Practice makes perfect in programming",
    "Recursion is an elegant solution",
    "Variables store data in memory",
    "Functions make code reusable and clean",
    "Arrays hold multiple values of same type",
    "Pointers are powerful in C language"
};

char *hardTexts[] = {
    "Recursion is a powerful technique in computer science!",
    "The complexity of algorithms determines program efficiency.",
    "Data structures organize information for optimal access patterns.",
    "Mastering C requires understanding memory management deeply.",
    "Professional programmers write clean, maintainable code always!"
};

int easyCount = 7, mediumCount = 6, hardCount = 5;

/* ---------------- BASIC FUNCTIONS ---------------- */

void clearScreen() {
    system(CLEAR);
}

void displayTitle() {
    printf("\n+=====================================================+\n");
    printf("|                  TYPING SPEED MASTER                |\n");
    printf("+=====================================================+\n");
}

int validateInput(int min, int max) {
    int value, ok;

    while (1) {
        ok = scanf("%d", &value);
        flushInput();

        if (ok == 1 && value >= min && value <= max)
            return value;

        printf("Invalid input! Enter a number (%d-%d): ", min, max);
    }
}

void showInstructions() {
    clearScreen();
    displayTitle();

    printf("\nINSTRUCTIONS:\n");
    printf("1. Select difficulty.\n");
    printf("2. A random sentence is shown.\n");
    printf("3. Type EXACTLY as shown.\n");
    printf("4. Press Enter.\n");
    printf("5. WPM and accuracy are calculated.\n\n");

    printf("Press Enter to return...");
    getchar();
}

char* getRandomText(int difficulty) {
    if (difficulty == 1) return easyTexts[rand() % easyCount];
    if (difficulty == 2) return mediumTexts[rand() % mediumCount];
    if (difficulty == 3) return hardTexts[rand() % hardCount];
    return easyTexts[0];
}

void countdown(int n) {
    if (n == 0) {
        printf("\rGO!            \n");
        return;
    }

    printf("\rStarting in %d...", n);
    fflush(stdout);

#ifdef _WIN32
    Sleep(1000);
#else
    sleep(1);
#endif

    countdown(n - 1);
}

/* ---------------- RECURSIVE STRING COMPARISON ---------------- */

int compareStringsRecursive(char *original, char *typed, int index, int *errors) {

    if (original[index] == '\0' && typed[index] == '\0')
        return index;

    if (original[index] == '\0' || typed[index] == '\0') {
        (*errors)++;
        return compareStringsRecursive(original, typed, index + 1, errors);
    }

    if (original[index] != typed[index])
        (*errors)++;

    return compareStringsRecursive(original, typed, index + 1, errors);
}

/* ---------------- STATS CALCULATOR ---------------- */

void calculateStats(char *original, char *typed, double timeTaken, GameStats *stats) {
    int errors = 0;

    compareStringsRecursive(original, typed, 0, &errors);

    strcpy(stats->original, original);
    strcpy(stats->typed, typed);

    stats->totalChars = strlen(original);
    stats->errors = errors;
    stats->correctChars = stats->totalChars - stats->errors;
    stats->timeTaken = timeTaken;

    int typedLength = strlen(typed);

    stats->wpm = (typedLength / 5.0) / (timeTaken / 60.0);
    stats->accuracy = ((double)stats->correctChars / stats->totalChars) * 100.0;
}

/* ---------------- SHOW RESULTS ---------------- */

void displayResults(GameStats stats) {
    clearScreen();
    displayTitle();

    printf("\n============== RESULTS ==============\n\n");

    printf("Original : %s\n", stats.original);
    printf("Typed    : %s\n\n", stats.typed);

    printf("Time Taken : %.2f sec\n", stats.timeTaken);
    printf("Correct    : %d\n", stats.correctChars);
    printf("Errors     : %d\n", stats.errors);
    printf("Accuracy   : %.2f%%\n", stats.accuracy);
    printf("WPM        : %.2f\n", stats.wpm);

    printf("\n=====================================\n");

    if (stats.wpm > 40 && stats.accuracy > 90)
        printf("Excellent typing!\n");
    else if (stats.wpm > 30)
        printf("Good job! Keep practicing.\n");
    else
        printf("Keep practicing! You will improve.\n");
}

int playAgain() {
    char c;

    printf("\nPlay again? (y/n): ");
    scanf(" %c", &c);
    flushInput();

    if (tolower(c) == 'y') return 1;
    if (tolower(c) == 'n') return 0;

    printf("Invalid input! Try again.\n");
    return playAgain();
}

/* ---------------- MAIN GAME LOGIC ---------------- */

void startGame(int difficulty) {
    char typed[300];
    char *original = getRandomText(difficulty);

    clearScreen();
    displayTitle();

    printf("\nGet Ready!\n");
    countdown(3);

    printf("\nType this exactly:\n\"%s\"\n\n", original);
    printf("Your input: ");

    time_t start = time(NULL);
    fgets(typed, sizeof(typed), stdin);
    typed[strcspn(typed, "\n")] = 0;  // remove newline
    time_t end = time(NULL);

    GameStats stats;
    calculateStats(original, typed, difftime(end, start), &stats);

    displayResults(stats);

    if (!playAgain()) {
        printf("\nGoodbye!\n");
        exit(0);
    }
}

/* ---------------- MENU ---------------- */

int displayMenu() {
    clearScreen();
    displayTitle();

    printf("\n+----------------------------+\n");
    printf("|           MENU             |\n");
    printf("+----------------------------+\n");
    printf("| 1. Start Game              |\n");
    printf("| 2. Instructions            |\n");
    printf("| 3. Exit                    |\n");
    printf("+----------------------------+\n");
    printf("Enter choice: ");

    int choice = validateInput(1, 3);

    if (choice == 1) {
        printf("\nSelect Difficulty:\n");
        printf("1. Easy\n");
        printf("2. Medium\n");
        printf("3. Hard\n");
        printf("Enter choice: ");

        int diff = validateInput(1, 3);
        startGame(diff);
    }
    else if (choice == 2) {
        showInstructions();
        return displayMenu();
    }
    else {
        printf("\n***THANK YOU PLAYING GAME***\n");
        printf("\n***SEE YOU SOON***\n");
        exit(0);
    }

    return 0;
}

/* ---------------- MAIN ---------------- */

int main() {
    srand(time(NULL));

    clearScreen();
    displayTitle();

    printf("\nPress Enter to continue...");
    getchar();

    displayMenu();
    return 0;
}
