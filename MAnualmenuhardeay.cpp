#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#ifdef _WIN32
#include <conio.h>
#include <windows.h>
#else
#include <unistd.h>
#include <termios.h>
#include <sys/select.h>
#endif
using namespace std;

#ifndef _WIN32
termios originalTerminal;

void restoreTerminal() {
    tcsetattr(STDIN_FILENO, TCSANOW, &originalTerminal);
}

void setupTerminal() {
    tcgetattr(STDIN_FILENO, &originalTerminal);
    termios raw = originalTerminal;
    raw.c_lflag &= ~(ICANON | ECHO);
    raw.c_cc[VMIN] = 0;
    raw.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO, TCSANOW, &raw);
    atexit(restoreTerminal);
}

int kbhit() {
    timeval tv = {0, 0};
    fd_set fds;
    FD_ZERO(&fds);
    FD_SET(STDIN_FILENO, &fds);
    return select(STDIN_FILENO + 1, &fds, nullptr, nullptr, &tv) > 0;
}

char getch() {
    char ch = 0;
    read(STDIN_FILENO, &ch, 1);
    return ch;
}
#endif

const string EMPTY = "  ";
const string BLOCK = "\xE2\x96\x88\xE2\x96\x88";
const string borderLeft =  "\u2590";
const string borderRight = "\u258C";
const string borderTop = "\u2584";
const string borderBottom = "\u2580";
const string TL = "\u2597";
const string TR = "\u2596";
const string BL = "\u259D";
const string BR = "\u2598";

const int ROWS = 20;
const int COLS = 10;
const int heightLimit = 4;
const int COLSIDE = 26;
const int ROW_POINTS = 10;

int score = 0;
string nextPiece[4][4];
 int gravityspeed = 10;
int gravitycounter = 0;

string O[4][4] = {
    {EMPTY, EMPTY, EMPTY, EMPTY},
    {EMPTY, BLOCK, BLOCK, EMPTY},
    {EMPTY, BLOCK, BLOCK, EMPTY},
    {EMPTY, EMPTY, EMPTY, EMPTY}
};
string I[4][4] = {
    {EMPTY, BLOCK, EMPTY, EMPTY},
    {EMPTY, BLOCK, EMPTY, EMPTY},
    {EMPTY, BLOCK, EMPTY, EMPTY},
    {EMPTY, BLOCK, EMPTY, EMPTY}
};
string S[4][4] = {
    {EMPTY, EMPTY, EMPTY, EMPTY},
    {EMPTY, EMPTY, BLOCK, BLOCK},
    {EMPTY, BLOCK, BLOCK, EMPTY},
    {EMPTY, EMPTY, EMPTY, EMPTY}
};
string Z[4][4] = {
    {EMPTY, EMPTY, EMPTY, EMPTY},
    {EMPTY, BLOCK, BLOCK, EMPTY},
    {EMPTY, EMPTY, BLOCK, BLOCK},
    {EMPTY, EMPTY, EMPTY, EMPTY}
};
string L[4][4] = {
    {EMPTY, EMPTY, EMPTY, EMPTY},
    {EMPTY, BLOCK, EMPTY, EMPTY},
    {EMPTY, BLOCK, EMPTY, EMPTY},
    {EMPTY, BLOCK, BLOCK, EMPTY}
};
string J[4][4] = {
    {EMPTY, EMPTY, EMPTY, EMPTY},
    {EMPTY, EMPTY, BLOCK, EMPTY},
    {EMPTY, EMPTY, BLOCK, EMPTY},
    {EMPTY, BLOCK, BLOCK, EMPTY}
};
string T[4][4] = {
    {EMPTY, EMPTY, EMPTY, EMPTY},
    {EMPTY, EMPTY, BLOCK, EMPTY},
    {EMPTY, BLOCK, BLOCK, BLOCK},
    {EMPTY, EMPTY, EMPTY, EMPTY}
};

string board[20][10]= {
    {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
    {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
    {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
    {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
    {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
    {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
    {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
    {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
    {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
    {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
    {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
    {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
    {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
    {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
    {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
    {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
    {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
    {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
    {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
    {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
};

void printBorder();
void pauseMs(int ms);
bool canPlace(const string piece[4][4], int pieceX, int pieceY);
void drawPiece(const string piece[4][4], int pieceX, int pieceY);
void erasePiece(const string piece[4][4], int pieceX, int pieceY);
void spawnpiece(string piece[4][4], int &pieceX, int &pieceY);
void rotatePiece(string piece[4][4], int &pieceX, int &pieceY);
void pieceUpdate(const string piece[4][4], int pieceX, int pieceY);
void gameOver();
bool reachLimit();
void removeFullRows();
void generateNextPiece();
void drawNextPiece();
void drawScore();
void drawPauseStatus(bool paused);
void RedrawBoard(){
    for(int r=0;r<ROWS;r++){
        for(int c=0;c<COLS;c++){
            cout<<"\033["<<(2+r)<<";"<<(2+c*2)<<"H"<<board[r][c];
        }
    }
    
}
void clearScreen() {
    cout << "\033[2J\033[H"; 
}
void printMenu();

int main() {
    #ifndef _WIN32
        setupTerminal();
    #endif

    srand(time(0));
    string currentPiece[4][4];
    int XPosition = 0;
    int YPosition = 0;

    #ifdef _WIN32
        SetConsoleOutputCP(CP_UTF8);
        HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
        DWORD dwMode = 0;
        GetConsoleMode(hOut, &dwMode);
        #ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
        #define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
        #endif
        SetConsoleMode(hOut, dwMode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    #endif

    cout<<"\033[?25l"; 
    cout<<"\033[2J\033[H";
    printMenu();
    printBorder();
    cout<<"A = Left | D = Right"<<endl;
    cout<<"S = Down | E = Soft Drop"<<endl;
    cout<<"W = Rotate | Q = Quit"<<endl;
    cout<<"P = Pause / Play"<<endl;

    generateNextPiece();
    spawnpiece(currentPiece, XPosition, YPosition);
    drawPiece(currentPiece, XPosition, YPosition);
    drawNextPiece();
    drawScore();

   
    bool paused = false;

    while (true) {
        if (kbhit()) {
            char holder = getch();

            int newX = XPosition;
            int newY = YPosition;

            if (holder == 'p' || holder == 'P') {
                paused = !paused;
                drawPauseStatus(paused);
            }
            else if (paused && holder != 'q' && holder != 'Q') {
                holder = 0;
            }

            switch (holder) {
                case 'D':
                case 'd':
                    newX++;
                    break;
                case 'W':
                case 'w':{
                    string rotated[4][4];
                    for (int r = 0;r<4;r++) {
                        for (int c = 0; c < 4; c++) {
                            rotated[r][c] = currentPiece[r][c];
                        }
                    }
                    rotatePiece(rotated, newX, newY);
                    if (canPlace(rotated, XPosition, YPosition)) {
                        erasePiece(currentPiece, XPosition, YPosition);
                        for (int r = 0;r<4;r++) {
                            for (int c = 0;c<4;c++) {
                                currentPiece[r][c] = rotated[r][c];
                            }
                        }
                        drawPiece(currentPiece, XPosition, YPosition);
                    }
                    break;
                }

                case 'A':
                case 'a':
                    newX--;
                    break;

                case 'S':
                case 's':
                    newY++;
                    break;

                case 'E': 
                case 'e':
                    for (int i = 0; i < 5 && canPlace(currentPiece, newX, newY + 1); i++) {
                        newY++;
                    }
                    break;

                case 'Q':
                case 'q':
                    gameOver();
                    return 0;
            }

            if ((newX != XPosition || newY != YPosition) && canPlace(currentPiece, newX, newY)) {
                erasePiece(currentPiece, XPosition, YPosition);
                XPosition = newX;
                YPosition = newY;
                drawPiece(currentPiece, XPosition, YPosition);
            }
        }

        if (paused) {
            pauseMs(20);
            continue;
        }

        gravitycounter++;
        if (gravitycounter >= gravityspeed) {
            if (canPlace(currentPiece, XPosition, YPosition + 1)) {
                erasePiece(currentPiece, XPosition, YPosition);
                YPosition++;
                drawPiece(currentPiece, XPosition, YPosition);
            } 
            else {
                pieceUpdate(currentPiece, XPosition, YPosition);
                removeFullRows( );
                RedrawBoard();
                drawScore();
                


                if (reachLimit()) {
                    gameOver();
                    return 0;
                }

                spawnpiece(currentPiece, XPosition, YPosition);

                if (!canPlace(currentPiece, XPosition, YPosition)) {
                    gameOver();
                    return 0;
                }

                drawPiece(currentPiece, XPosition, YPosition);
                drawNextPiece();
            }
            gravitycounter = 0;
        }

        pauseMs(20);
    }
}

void printBorder() {
    cout << TL;
    for (int i = 0; i < 10; i++) {
        cout << borderTop << borderTop;
    }
    cout << TR << endl;

    for (int i = 0; i < 20; i++) {
        cout << borderLeft << string(20, ' ') << borderRight << endl;
    }

    cout << BL;
    for (int i = 0; i < 10; i++) {
        cout << borderBottom << borderBottom;
    }
    cout << BR << endl;
}

void pauseMs(int ms) {
    #ifdef _WIN32
        Sleep(ms);
    #else
        usleep(ms * 1000);
    #endif
}

void drawPiece(const string piece[4][4], int pieceX, int pieceY) {
    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 4; c++) {
            if (piece[r][c] == BLOCK) {
                int bx = pieceX + c;
                int by = pieceY + r;
                if (bx >= 0 && bx < COLS && by >= 0 && by < ROWS) {
                    cout << "\033[" << (2 + by) << ";" << (2 + bx * 2) << "H" << BLOCK;
                }
            }
        }
    }
    cout.flush();
}

void erasePiece(const string piece[4][4], int pieceX, int pieceY) {
    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 4; c++) {
            if (piece[r][c] == BLOCK) {
                int bx = pieceX + c;
                int by = pieceY + r;
                if (bx >= 0 && bx < COLS && by >= 0 && by < ROWS) {
                    cout << "\033[" << (2 + by) << ";" << (2 + bx * 2) << "H" << EMPTY;
                }
            }
        }
    }
    cout.flush();
}

void spawnpiece(string piece[4][4], int &pieceX, int &pieceY) {
    pieceX = COLS / 2 - 2;
    pieceY = 0;

    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 4; c++) {
            piece[r][c] = nextPiece[r][c];
        }
    }

    generateNextPiece();
}

void generateNextPiece() {
    string (*shapes[7])[4] = {O, I, S, Z, L, J, T};
    string (*chosen)[4] = shapes[rand() % 7];

    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 4; c++) {
            nextPiece[r][c] = chosen[r][c];
        }
    }
}

void drawNextPiece() {
    cout<<"\033[2;"<<COLSIDE<<"H"<<"Next:";
    for (int r = 0;r < 4;r++) {
        for (int c = 0;c < 4;c++) {
            cout<<"\033["<<(3 + r)<< ";"<<(COLSIDE + c * 2)<<"H"<<nextPiece[r][c];
        }
    }
    cout.flush();
}

void drawScore() {
    cout<<"\033[8;"<<COLSIDE<<"H"<<"Score: "<<score;
    cout.flush();
}

void drawPauseStatus(bool paused) {
    cout<<"\033[10;"<<COLSIDE<<"H"<<(paused ? "PAUSED" : "      ");
    cout.flush();
}

bool canPlace(const string piece[4][4], int pieceX, int pieceY) {
    for (int r = 0;r<4;r++) {
        for (int c = 0;c<4;c++) {
            if (piece[r][c] == BLOCK) {
                int x = pieceX + c;
                int y = pieceY + r;

                if (x<0||x>=COLS||y<0||y>=ROWS || board[y][x] == BLOCK) {
                    return false;
                }
            }
        }
    }
    return true;
}

void rotatePiece(string piece[4][4], int &pieceX, int &pieceY) {
     string temp[4][4];
    for(int r=0;r<4;r++){
        for(int c=0;c<4;c++){
             temp[r][c]=piece[r][c];
        }
    }
    for(int r=0;r<4;r++){
        for(int c=0;c<4;c++){
             piece[r][c]=temp[3-c][r];
        }
    }
}
void pieceUpdate(const string piece[4][4], int pieceX, int pieceY){
    for(int r=0;r<4;r++){
        for(int c=0;c<4;c++){
            if(piece[r][c]==BLOCK){
                int x=pieceX+c;
                int y=pieceY+r;
                if(x>=0&&x<COLS&&y>=0&&y<ROWS){
                    board[y][x]=BLOCK;
                }
            }
        }
    }
}

bool reachLimit() {
    for (int r = 0;r<heightLimit;r++) {
        for (int c = 0;c<COLS;c++) {
            if (board[r][c] == BLOCK) {
                return true;
            }
        }
    }
    return false;
}

void gameOver(){
    cout<<"\033[27;1H"<<"Game Over!"<<endl;
    cout<<"Final Score: "<<score<<endl;
    cout.flush();
}
void removeFullRows() {
    for (int r=0;r<ROWS;r++) {
        bool fullrow=true;
        for (int c = 0;c<COLS;c++) {
            if (board[r][c] != BLOCK) {
fullrow=false;
                break;
            }
            }
        if (fullrow) {
            score += ROW_POINTS;
            for (int R = r;R>0;R--) {
                for (int C = 0;C<COLS;C++) {
                    board[R][C] = board[R-1][C];
                }
            }
            for (int C = 0;C<COLS;C++) {
                board[0][C] = EMPTY;
            }
            r--;
        }
    }
}
void printMenu(){
    cout<<"\033[2J\033[H"; 
    cout<<"Welcome to Tetris!"<<endl;
    int n=0;
    cout<<"Enter 1 for Easy Mode or 2 for Hard Mode: ";
    int mode;
    cin>>mode;
    if(mode==1){
        cout<<"Easy Mode Selected"<<endl;
          gravityspeed = 10;
          gravitycounter = 0;
    }
    else if(mode==2){
        cout<<"Hard Mode Selected"<<endl;
        gravityspeed = 5;
        gravitycounter = 0;
    }
    else{
        cout<<"Invalid Mode Selected. Defaulting to Easy Mode."<<endl;
    }
    cin.ignore();
    clearScreen();
}