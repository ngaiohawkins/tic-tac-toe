#include <iostream>
#include <cmath>
using namespace std;

bool win(char[][3]);
bool open(char[][3], int, int);
void display(char[][3]);
bool full(char[][3]);
void easy_computer_move(char[][3]);
void hard_computer_move(char[][3]);

int main() {
    cout << "*****Tic Tac Toe*****" << '\n' << endl;

    cout << "Rules: " << '\n' 
    << "1. First to get 3 in a row wins" << '\n'
    << "2. Position format is first value space second value (Ex: 1 1)" << '\n'
    << "3. 0 0 is the top left and 2 2 is the bottom right" << '\n' << endl;

    char game[3][3] = {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '};
    int p1, p2, mode;
    bool pick = false; 

    cout << "Staring board:" << endl;
    display(game);

    //mode select
    while (pick == false) {
        cout << "Do you want to play on easy or hard mode?" << '\n'
        << "Enter 1 for easy, 2 for hard: ";
        cin >> mode;

        if (mode != 1 && mode != 2) {
            cout << "That is not a valid number.";
        }
        else {
            pick = true;
        }
    }
    
    cout << endl;

    if (mode == 1) {
        cout << "You have selected EASY mode." << endl;
    }
    else if (mode == 2) {
        cout << "You have selected HARD mode." << endl;
    }

    cout << endl;

    while (win(game) == false && full(game) == false) {
        bool invalid = false;

        cout << "Where do you want to go?: ";
        cin >> p1 >> p2;

        //player move
        if (open(game, p1, p2)) {
            game[p1][p2] = 'X';

            cout << endl;

            cout << "Your move:" << endl;
            display(game);

            if (win(game) == true) {
                cout << "*****You win!*****" << endl;
            }
            if (full(game) == true && win(game) == false) {
                cout << "*****It's a draw!*****";
            }

            invalid = false;
        }
        else {
            cout << "Invalid position. Try again." << '\n' << endl;

            invalid = true;
        }

        //computer move
        if (win(game) == false && invalid == false && full(game) == false) {
            cout << "Computer's move: " << endl;
            
            if (mode == 1) {
                easy_computer_move(game);
                display(game);
            }
            else if (mode == 2) {
                hard_computer_move(game);
                display(game);
            }

            if (win(game) == true) {
                cout << "*****You lose!*****" << endl;
            }
            if (full(game) == true && win(game) == false) {
                cout << "*****It's a draw!*****";
            }
        }
    }

    return 0;
}

//checks if either player has 3 in a row
bool win(char arr[][3]) {

    //x horizontal win
    if (arr[0][0] == 'X' && arr[0][1] == 'X' && arr[0][2] == 'X') {
        return true;
    }
    else if (arr[1][0] == 'X' && arr[1][1] == 'X' && arr[1][2] == 'X') {
        return true;
    }
    else if (arr[2][0] == 'X' && arr[2][1] == 'X' && arr[2][2] == 'X') {
        return true;
    }

    //o horizontal win
    if (arr[0][0] == 'O' && arr[0][1] == 'O' && arr[0][2] == 'O') {
        return true;
    }
    else if (arr[1][0] == 'O' && arr[1][1] == 'O' && arr[1][2] == 'O') {
        return true;
    }
    else if (arr[2][0] == 'O' && arr[2][1] == 'O' && arr[2][2] == 'O') {
        return true;
    }

    //x vertical win
    if (arr[0][0] == 'X' && arr[1][0] == 'X' && arr[2][0] == 'X') {
        return true;
    }
    else if (arr[0][1] == 'X' && arr[1][1] == 'X' && arr[2][1] == 'X') {
        return true;
    }
    else if (arr[0][2] == 'X' && arr[1][2] == 'X' && arr[2][2] == 'X') {
        return true;
    }

    //o vertical win
    if (arr[0][0] == 'O' && arr[1][0] == 'O' && arr[2][0] == 'O') {
        return true;
    }
    else if (arr[0][1] == 'O' && arr[1][1] == 'O' && arr[2][1] == 'O') {
        return true;
    }
    else if (arr[0][2] == 'O' && arr[1][2] == 'O' && arr[2][2] == 'O') {
        return true;
    }

    //x diagonal win
    if (arr[0][0] == 'X' && arr[1][1] == 'X' && arr[2][2] == 'X') {
        return true;
    }
    else if (arr[0][2] == 'X' && arr[1][1] == 'X' && arr[2][0] == 'X') {
        return true;
    }

    //o diagonal win
    if (arr[0][0] == 'O' && arr[1][1] == 'O' && arr[2][2] == 'O') {
        return true;
    }
    else if (arr[0][2] == 'O' && arr[1][1] == 'O' && arr[2][0] == 'O') {
        return true;
    }

    return false;
}

//checks if the selected spot is open
bool open(char arr[][3], int pos1, int pos2) {
    if (pos1 <= 2 && pos1 >= 0 || pos2 <= 2 && pos2 >= 0) {
        if (arr[pos1][pos2] == ' ') {
            return true;
        }
        else {
            return false;
        }
    }
    else {
        return false;
    }
}

//prints board
void display(char arr[][3]) {
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            if (c != 2) {
                cout << arr[r][c] << " | ";
            }
            else {
                cout << arr[r][c];
            }
        }

        cout << endl;

        if (r != 2) {
            cout << "---------";
        }

        cout << endl;
    }
}

//checks if board is full
bool full(char arr[][3]) {
    int count = 0;

    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            if (arr[r][c] == ' ') {
                count++;
            }
        }
    }

    if (count == 0) {
        return true;
    }
    else {
        return false;
    }
}

//chooses computers position on easy mode
void easy_computer_move(char arr[][3]) {
    int pos1;
    int pos2;
    bool filled = false;

    srand(time(0));

    while (filled == false) {
        pos1 = rand() % 3;
        pos2 = rand() % 3;

        if (open(arr, pos1, pos2)) {
            filled = true;
            arr[pos1][pos2] = 'O';
        }
    }
}

//chooses computers position on hard mode
void hard_computer_move(char arr[][3]) {
    int pos1;
    int pos2;
    bool filled = false;

    srand(time(0));

    while(1) {
        //-----O win-----
        
        //first row
        if (arr[0][0] == 'O' && arr[0][1] == 'O') { // 02
            if (open(arr, 0, 2)) {
                arr[0][2] = 'O';
                filled = true;
                break;
            }
        }
        else if (arr[0][0] == 'O' && arr[0][2] == 'O') { // 01
            if (open(arr, 0, 1)) {
                arr[0][1] = 'O';
                filled = true;
                break;
            }
        }
        else if (arr[0][1] == 'O' && arr[0][2] == 'O') { // 00
            if (open(arr, 0, 0)) {
                arr[0][0] = 'O';
                filled = true;
                break;
            }
        }

        //second row
        if (arr[1][0] == 'O' && arr[1][1] == 'O') { // 12
            if (open(arr, 1, 2)) {
                arr[1][2] = 'O';
                filled = true;
                break;
            }
        }
        else if (arr[1][0] == 'O' && arr[1][2] == 'O') { // 11
            if (open(arr, 1, 1)) {
                arr[1][1] = 'O';
                filled = true;
                break;
            }
        }
        else if (arr[1][1] == 'O' && arr[1][2] == 'O') { // 10
            if (open(arr, 1, 0)) {
                arr[1][0] = 'O';
                filled = true;
                break;
            }
        }

        //third row
        if (arr[2][0] == 'O' && arr[2][1] == 'O') { // 22
            if (open(arr, 2, 2)) {
                arr[2][2] = 'O';
                filled = true;
                break;
            }
        }
        else if (arr[2][0] == 'O' && arr[2][2] == 'O') { // 21
            if (open(arr, 2, 1)) {
                arr[2][1] = 'O';
                filled = true;
                break;
            }
        }
        else if (arr[2][1] == 'O' && arr[2][2] == 'O') { // 20
            if (open(arr, 2, 0)) {
                arr[2][0] = 'O';
                filled = true;
                break;
            }
        }

        //first column
        if (arr[0][0] == 'O' && arr[1][0] == 'O') { // 20
            if (open(arr, 2, 0)) {
                arr[2][0] = 'O';
                filled = true;
                break;
            }
        }
        else if (arr[0][0] == 'O' && arr[2][0] == 'O') { // 10
            if (open(arr, 1, 0)) {
                arr[1][0] = 'O';
                filled = true;
                break;
            }
        }
        else if (arr[1][0] == 'O' && arr[2][0] == 'O') { // 00
            if (open(arr, 0, 0)) {
                arr[0][0] = 'O';
                filled = true;
                break;
            }
        }

        //second column
        if (arr[0][1] == 'O' && arr[1][1] == 'O') { // 21
           if (open(arr, 2, 1)) {
                arr[2][1] = 'O';
                filled = true;
                break;
            }
        }
        else if (arr[0][1] == 'O' && arr[2][1] == 'O') { // 11
            if (open(arr, 1, 1)) {
                arr[1][1] = 'O';
                filled = true;
                break;
            }
        }
        else if (arr[1][1] == 'O' && arr[2][1] == 'O') { // 01
            if (open(arr, 0, 1)) {
                arr[0][1] = 'O';
                filled = true;
                break;
            }
        }

        //third column
        if (arr[0][2] == 'O' && arr[1][2] == 'O') { // 22
            if (open(arr, 2, 2)) {
                arr[2][2] = 'O';
                filled = true;
                break;
            }
        }
        else if (arr[0][2] == 'O' && arr[2][2] == 'O') { // 12
            if (open(arr, 1, 2)) {
                arr[1][2] = 'O';
                filled = true;
                break;
            }
        }
        else if (arr[1][2] == 'O' && arr[2][2] == 'O') { // 02
            if (open(arr, 0, 2)) {
                arr[0][2] = 'O';
                filled = true;
                break;
            }
        }

        //first diagonal
        if (arr[0][0] == 'O' && arr[1][1] == 'O') { // 22
            if (open(arr, 2, 2)) {
                arr[2][2] = 'O';
                filled = true;
                break;
            }
        }
        else if (arr[0][0] == 'O' && arr[2][2] == 'O') { // 11
            if (open(arr, 1, 1)) {
                arr[1][1] = 'O';
                filled = true;
                break;
            }
        }
        else if (arr[2][2] == 'O' && arr[1][1] == 'O') { // 00
            if (open(arr, 0, 0)) {
                arr[0][0] = 'O';
                filled = true;
                break;
            }
        }

        //second diagonal 
        if (arr[0][2] == 'O' && arr[1][1] == 'O') { // 20
            if (open(arr, 2, 0)) {
                arr[2][0] = 'O';
                filled = true;
                break;
            }
        }
        else if (arr[2][0] == 'O' && arr[0][2] == 'O') { // 11
            if (open(arr, 1, 1)) {
                arr[1][1] = 'O';
                filled = true;
                break;
            }
        }
        else if (arr[1][1] == 'O' && arr[2][0] == 'O') { // 02
            if (open(arr, 0, 2)) {
                arr[0][2] = 'O';
                filled = true;
                break;
            }
        }

        //-----X win-----

        //first row
        if (arr[0][0] == 'X' && arr[0][1] == 'X') { // 02
            if (open(arr, 0, 2)) {
                arr[0][2] = 'O';
                filled = true;
                break;
            }
        }
        else if (arr[0][0] == 'X' && arr[0][2] == 'X') { // 01
            if (open(arr, 0, 1)) {
                arr[0][1] = 'O';
                filled = true;
                break;
            }
        }
        else if (arr[0][1] == 'X' && arr[0][2] == 'X') { // 00
            if (open(arr, 0, 0)) {
                arr[0][0] = 'O';
                filled = true;
                break;
            }
        }

        //second row
        if (arr[1][0] == 'X' && arr[1][1] == 'X') { // 12
            if (open(arr, 1, 2)) {
                arr[1][2] = 'O';
                filled = true;
                break;
            }
        }
        else if (arr[1][0] == 'X' && arr[1][2] == 'X') { // 11
            if (open(arr, 1, 1)) {
                arr[1][1] = 'O';
                filled = true;
                break;
            }
        }
        else if (arr[1][1] == 'X' && arr[1][2] == 'X') { // 10
            if (open(arr, 1, 0)) {
                arr[1][0] = 'O';
                filled = true;
                break;
            }
        }

        //third row
        if (arr[2][0] == 'X' && arr[2][1] == 'X') { // 22
            if (open(arr, 2, 2)) {
                arr[2][2] = 'O';
                filled = true;
                break;
            }
        }
        else if (arr[2][0] == 'X' && arr[2][2] == 'X') { // 21
            if (open(arr, 2, 1)) {
                arr[2][1] = 'O';
                filled = true;
                break;
            }
        }
        else if (arr[2][1] == 'X' && arr[2][2] == 'X') { // 20
            if (open(arr, 2, 0)) {
                arr[2][0] = 'O';
                filled = true;
                break;
            }
        }

        //first column
        if (arr[0][0] == 'X' && arr[1][0] == 'X') { // 20
            if (open(arr, 2, 0)) {
                arr[2][0] = 'O';
                filled = true;
                break;
            }
        }
        else if (arr[0][0] == 'X' && arr[2][0] == 'X') { // 10
            if (open(arr, 1, 0)) {
                arr[1][0] = 'O';
                filled = true;
                break;
            }
        }
        else if (arr[1][0] == 'X' && arr[2][0] == 'X') { // 00
            if (open(arr, 0, 0)) {
                arr[0][0] = 'O';
                filled = true;
                break;
            }
        }

        //second column
        if (arr[0][1] == 'X' && arr[1][1] == 'X') { // 21
           if (open(arr, 2, 1)) {
                arr[2][1] = 'O';
                filled = true;
                break;
            }
        }
        else if (arr[0][1] == 'X' && arr[2][1] == 'X') { // 11
            if (open(arr, 1, 1)) {
                arr[1][1] = 'O';
                filled = true;
                break;
            }
        }
        else if (arr[1][1] == 'X' && arr[2][1] == 'X') { // 01
            if (open(arr, 0, 1)) {
                arr[0][1] = 'O';
                filled = true;
                break;
            }
        }

        //third column
        if (arr[0][2] == 'X' && arr[1][2] == 'X') { // 22
            if (open(arr, 2, 2)) {
                arr[2][2] = 'O';
                filled = true;
                break;
            }
        }
        else if (arr[0][2] == 'X' && arr[2][2] == 'X') { // 12
            if (open(arr, 1, 2)) {
                arr[1][2] = 'O';
                filled = true;
                break;
            }
        }
        else if (arr[1][2] == 'X' && arr[2][2] == 'X') { // 02
            if (open(arr, 0, 2)) {
                arr[0][2] = 'O';
                filled = true;
                break;
            }
        }

        //first diagonal
        if (arr[0][0] == 'X' && arr[1][1] == 'X') { // 22
            if (open(arr, 2, 2)) {
                arr[2][2] = 'O';
                filled = true;
                break;
            }
        }
        else if (arr[0][0] == 'X' && arr[2][2] == 'X') { // 11
            if (open(arr, 1, 1)) {
                arr[1][1] = 'O';
                filled = true;
                break;
            }
        }
        else if (arr[2][2] == 'X' && arr[1][1] == 'X') { // 00
            if (open(arr, 0, 0)) {
                arr[0][0] = 'O';
                filled = true;
                break;
            }
        }

        //second diagonal 
        if (arr[0][2] == 'X' && arr[1][1] == 'X') { // 20
            if (open(arr, 2, 0)) {
                arr[2][0] = 'O';
                filled = true;
                break;
            }
        }
        else if (arr[2][0] == 'X' && arr[0][2] == 'X') { // 11
            if (open(arr, 1, 1)) {
                arr[1][1] = 'O';
                filled = true;
                break;
            }
        }
        else if (arr[1][1] == 'X' && arr[2][0] == 'X') { // 02
            if (open(arr, 0, 2)) {
                arr[0][2] = 'O';
                filled = true;
                break;
            }
        }

        break;
    }  

    if (filled == false) {
        while (filled == false) {
            pos1 = rand() % 3;
            pos2 = rand() % 3;

            if (open(arr, pos1, pos2)) {
                filled = true;
                arr[pos1][pos2] = 'O';
            }
        }
    }
}