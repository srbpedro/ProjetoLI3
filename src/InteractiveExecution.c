#include "InteractiveExecution.h"
#include "Querier.h"
#include "RepositoryManager.h"
#include "Tokeniser.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ncurses.h>

#define MAX_INPUT 4096
#define MAX_HISTORY 100

#define ASCII_DEL 127
#define ASCII_BACKSPACE 8

#define INPUT_PREFIX ">> "



typedef struct {

    // business logic handling
    const char *              datasetDirectory;
    const RepositoryManager * manager;
    const Querier *           querier;

    // CLI logic handling
    char inputBuffer[MAX_INPUT];
    int inputPos;
    bool running;

} ReplState;

ReplState * ReplState_new() {
    ReplState * self = malloc(sizeof *self);
    self->manager = RepositoryManager_new();
    self->querier = Querier_new(self->manager);
    self->inputBuffer[0] = '\0';
    self->inputPos = 0;
    self->running = true;
    return self;
}








/////////////////////////////////////////////////////////////////////////////
//// Visual Interface
/////////////////////////////////////////////////////////////////////////////


void Repl_printInputPrefix() {
    printw("%s", INPUT_PREFIX);
}

void Repl_printWelcome() {
    printw("Welcome to the interactive console. Press F2 to exit. \n");
}

void Repl_printMainHint() {
    printw("Load Datasets | :load <datasetDir>  \n");
    printw("Execute Query | :query <id>[S] ...\n");
    printw("General Help  | :help\n");
    printw("Query Help    | :qhelp\n");
    printw("\n");
}

void Repl_printQueryHint() {
    printw("Airport Details                         | :query 1[S] <airportCode>"             "\n");
    printw("N Most Frequent Aircrafts               | :query 2[S] <N> [manufacturer]"        "\n");
    printw("Most Frequent Origin (Daily)            | :query 3[S] <YYYY/MM/DD> <YYYY/MM/DD>" "\n");
    printw("Most Frequent Major Spender (Weekly)    | :query 4[S] [YYYY/MM/DD YYYY/MM/DD]"   "\n");
    printw("N Most Delayed Airlines                 | :query 5[S] <N>"                       "\n");
    printw("Nationality's Most Frequent Destination | :query 6[S] <nationality>"             "\n");
    printw("\n");
}

void Repl_parseInputLine(ReplState * state) {
    state->inputBuffer[state->inputPos] = '\0';

    // replCommand + rest of string
    char * argv[2] = {0};
    int argc = Tokeniser_tokeniseCommandLine(state->inputBuffer, argv, 2, ' ');
    if (argc==0) return;

    //printw("You entered command '%s' and rest '%s'\n", argv[0], argv[1]);

    if (strcmp(argv[0], ":load") == 0) {
        printw("Calling dataset loader...\n");
        
    } else if (strcmp(argv[0], ":query") == 0) {

        if (!argv[0]) {
            Repl_printQueryHint();
        } else {
            printw("Calling querier...\n");
        }
        
    } else if (strcmp(argv[0], ":quit") == 0) {
        printw("Quitting...'\n");
        state->running = false;
        
    } else if (strcmp(argv[0], ":help") == 0) {
        Repl_printMainHint();
    
    } else if (strcmp(argv[0], ":qhelp") == 0) {
        Repl_printQueryHint();    
    
    } else {
        printw("Unrecognised command. Enter ':help' for a hint.\n");
    }
}




















/////////////////////////////////////////////////////////////////////////////
//// Keybind Actions
/////////////////////////////////////////////////////////////////////////////

void Repl_handleEnterKey(ReplState * state) {
    printw("\n");

    Repl_parseInputLine(state);
    
    if (!state->running) {
        return;
    }

    // clear input buffer for next input
    Repl_printInputPrefix();
    state->inputPos = 0;
    memset(state->inputBuffer, 0, MAX_INPUT);
}

void Repl_handleBackspace(ReplState * state) {
    if (state->inputPos > 0) {

        // pop top character out of input
        state->inputBuffer[--state->inputPos] = '\0';
        move(getcury(stdscr), getcurx(stdscr)-1);
        delch();
    }
}

void Repl_handleDefaultKey(ReplState * state, int ch) {
    if (ch >= 32 && ch <= 126 && state->inputPos < MAX_INPUT - 1) {
        
        // push new character into input
        state->inputBuffer[state->inputPos++] = ch;
        addch(ch);
    }
}

void Repl_processKey(ReplState * state, int ch) {

    switch (ch) {

        // F2: quit program
        case KEY_F(2):
            state->running = false;
            break;
            
        // Enter: execute command interpretation logic
        case '\n':
        case KEY_ENTER:
            Repl_handleEnterKey(state);
            break;
        
        // Backspace: pop last char in input buffer
        case KEY_BACKSPACE:
        case ASCII_BACKSPACE:
        case ASCII_DEL:
            Repl_handleBackspace(state);
            refresh();
            break;
            
        // Any char key: push char into input buffer
        default:
            Repl_handleDefaultKey(state, ch);
            refresh();
            break;
    }
}















/////////////////////////////////////////////////////////////////////////////
//// Top-Level Logic
/////////////////////////////////////////////////////////////////////////////

void Repl_eventLoop() {

    ReplState * state = ReplState_new();    
    int ch;
    
    // first input prompt
    Repl_printInputPrefix();
    refresh();
    
    while (state->running) {
        ch = getch();
        Repl_processKey(state, ch);
    }
}

void Repl_end() {
    endwin();
    printf("Goodbye!\n");
}

void Repl_init() {
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
}

void InteractiveExecution() {

    Repl_init();
    
    Repl_printWelcome();
    Repl_printMainHint();
    
    Repl_eventLoop();
    
    Repl_end();    

}
