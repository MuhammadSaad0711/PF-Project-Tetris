#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include<conio.h>
#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif
using namespace std;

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

void printBorder();
void pauseMs(int ms);
void drawPiece(const string piece[4][4], int pieceX, int pieceY);
void erasePiece(const string piece[4][4],int pieceX, int pieceY);
void spawnpiece( string piece[4][4], int &pieceX, int &pieceY);
void rotatePiece( string piece[4][4], int &pieceX, int &pieceY);
int main() {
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
    cout<<"\033[2J\033[H"; // Clear screen and move cursor to home position
    printBorder();
    spawnpiece(currentPiece, XPosition, YPosition);
drawPiece( currentPiece, XPosition,YPosition);
  char holder;
  int gravityspeed=10;
  int gravitycounter=0;
 
    while (true) {
        if (kbhit()) {
            holder=getch(); 
               erasePiece(currentPiece,XPosition,YPosition);
              
             switch (holder) {
            case 'D':
            case 'd':
                    XPosition++;
                    break;
            case 'A':
            case 'a':
                    
                    XPosition--;
                    break;
            case 'S':
            case 's':
                    YPosition++;
                    break;
            case 'W':
            case 'w':
                   rotatePiece(currentPiece,XPosition,YPosition);
                    break;
            case 'E': 
            case 'e':
                    YPosition+=5;
                    break;
            case 'q':
            case 'Q':
                    return 0;


            }
			drawPiece(currentPiece,XPosition,YPosition);
			// cout<<x<<" "<<y<<endl;
        }
         gravitycounter++;
            if(gravitycounter>=gravityspeed){ 
            erasePiece(currentPiece,XPosition,YPosition);
            YPosition++;
            drawPiece(currentPiece,XPosition,YPosition);
            gravitycounter=0;
            }
          pauseMs(20);
    }
}

void printBorder() {
    cout<<TL;
    for (int i = 0;i<10;i++) {
        cout<<borderTop<<borderTop;
    }
    cout<<TR<<endl;

    for (int i = 0;i<20;i++) {
        cout<<borderLeft<<string(20,' ')<<borderRight<<endl;
    }

    cout<<BL;
    for (int i = 0;i < 10;i++) {
        cout<<borderBottom<<borderBottom;
    }
    cout<<BR<<endl;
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
    cout.flush(); // Ensure the output is flushed to the console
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
  
}
void spawnpiece( string piece[4][4], int &pieceX, int &pieceY) {
    pieceX = COLS / 2 - 2; // Center the piece horizontally
    pieceY = 0;            // Start at the top of the board
    int spaceIndex=rand() % 7; // Randomly select a piece type (0-6)
    // Initialize the piece based on the selected index
   switch (spaceIndex){
    case 0:
    for(int r=0;r<4;r++){
        for(int c=0;c<4;c++){
            piece[r][c]=O[r][c];
        }
    }
    break;
    case 1:
    for(int r=0;r<4;r++){
        for(int c=0;c<4;c++){
            piece[r][c]=I[r][c];
        }
    }
    break;
    case 2:
    for(int r=0;r<4;r++){
        for(int c=0;c<4;c++){
            piece[r][c]=S[r][c];
        }
    }
    break;
    case 3:
    for(int r=0;r<4;r++){
        for(int c=0;c<4;c++){
            piece[r][c]=Z[r][c];
        }
    }   
    break;
    case 4:
    for(int r=0;r<4;r++){
        for(int c=0;c<4;c++){
            piece[r][c]=L[r][c];
        }
    }
    break;
    case 5:
    for(int r=0;r<4;r++){
        for(int c=0;c<4;c++){
            piece[r][c]=J[r][c];
        }
    }
    break;
    case 6:
    for(int r=0;r<4;r++){
        for(int c=0;c<4;c++){
            piece[r][c]=T[r][c];
        }
    }
    break;

   }
}
void rotatePiece( string piece[4][4], int &pieceX, int &pieceY){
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