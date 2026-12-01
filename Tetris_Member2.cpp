#include <iostream>
#include <string>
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

int main() {

    printBorder();
    return 0;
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