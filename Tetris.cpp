#include <iostream>
#include <string>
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

int main() {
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
drawPiece( T, XPosition,YPosition);

 //int x=0,y=0;
  //char W,A,S,D;
  char holder;
  int gravityspeed=10;
  int gravitycounter=0;
 
    while (true) {
        if (kbhit()) {
            holder=getch(); 
               erasePiece(T,XPosition,YPosition);
              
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
                   // case 'W':
                  //  case 'w':
                   // for (int i=0;i<cols;i++) {   // transpose for 90 degree rotation
                   //     for (int j=0;j<rows;j++) {
                    //       holder=[j][i];
                  //          cout<<holder<<" ";
                //        }
                //    }
               //     break;
            case 'E': //soft drop
            case 'e':
                    YPosition+=5;
                    break;
            case 'q':
            case 'Q':
                    return 0;


            }
			drawPiece(T,XPosition,YPosition);
			// cout<<x<<" "<<y<<endl;
        }
         gravitycounter++;
            if(gravitycounter>=gravityspeed){ 
            erasePiece(T,XPosition,YPosition);
            YPosition++;
            drawPiece(T,XPosition,YPosition);
            gravitycounter=0;
            }
          pauseMs(100);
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
