/*
* AniPang:
* This is a basic graphical interface of AniPang game.
* 20200224 이원형
*/
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <Windows.h>
#include "anipang.h"
#include "draw.h"

bool animation = false;

void mkBoard(Board* board, int xsize, int ysize, int nitems)
{
    int i, j;
    int n1, n2;
    board->xsize = xsize;
    board->ysize = ysize;
    board->nitems = nitems;
    board->timeout = 300;  // in seconds
    board->time = board->timeout;
    board->score = 0;


    for (i = 0; i < ysize; i++){
        for (j = 0; j < xsize; j++)
        {
            // n1(y축 위 두개가 같을때)과 n2(x축 왼쪽 두개가 같을때)를 제외함
            n1 = 0;
            n2 = 0;
            if (i >= 2) {
                if (board->tiles[i - 1][j] == board->tiles[i - 2][j]) {
                    n1 = board->tiles[i - 1][j];
                }
            }
            if (j >= 2) {
                if (board->tiles[i][j - 1] == board->tiles[i][j - 2]) {
                    n2 = board->tiles[i][j - 1];
                }
            }
            
            board->tiles[i][j] = rand() % nitems + 1;
            while (board->tiles[i][j] == n1 || board->tiles[i][j] == n2) {
                board->tiles[i][j] = rand() % nitems + 1;
            }
        }
    }
    // TEST
    if (false) {
        board->tiles[0][3] = 2;
        board->tiles[1][3] = 4;
        board->tiles[2][3] = 4;
        board->tiles[3][3] = 3;
        board->tiles[4][3] = 3;
        board->tiles[5][3] = 4;
        board->tiles[5][2] = 3;
        board->tiles[5][4] = 4;
        board->tiles[6][3] = 4;
    }
    
	// 생성된 보드에서 3개 이상 연속된 값이 없도록 만들어야 한다

    


}


void gameInit(Board *board)
{
    srand((unsigned)time(0));
    mkBoard(board, XSIZE, YSIZE, NUM_ITEM);
}

void bombBoard(Board* board, int x, int y) {
    int k = board->tiles[y][x];
    if (k != 0) {
        board->tiles[y][x] = 0;
        board->score = board->score + 1;
    }
}

bool checkBoard(Board* board) {
    int i, j;
    bool check = false;
    for (i = 0; i < YSIZE; i++) {
        for (j = 0; j < (XSIZE-2); j++){
            if (board->tiles[i][j] == board->tiles[i][j + 1] && board->tiles[i][j] == board->tiles[i][j + 2]) {
                check = true;
            }
        }
    }
    for (i = 0; i < (YSIZE-2); i++) {
        for (j = 0; j < XSIZE; j++){
            if (board->tiles[i][j] == board->tiles[i+1][j] && board->tiles[i][j] == board->tiles[i+2][j]) {
                check = true;
            }
        }
    }
    return check;
}

void removeBoard(Board* board) {
    int i, j;
    int x, y, k, num, tx, ty;
    bool check[YSIZE * XSIZE] = { false, };
    int xline[(YSIZE * XSIZE/3)+1][3]; // x coord, y coord, num;
    int yline[(YSIZE * XSIZE/3)+1][3]; 
    int xline_num = 0;
    int yline_num = 0;
    //printf("MAX : %d\n", YSIZE * XSIZE);
    for (i = 0; i < (YSIZE * XSIZE); i++) {
        if (check[i]) continue;
        y = i / XSIZE;
        x = i % XSIZE;
        printf("(%d, %d) : %d\n", x, y, board->tiles[y][x]);
        k = board->tiles[y][x];
        num = 1;
        tx = x +1;
        while ( tx < XSIZE) {
            if (k == board->tiles[y][tx]) {
                num++;
                tx++;
            }
            else {
                break;
            }
        } 
       
        if (num > 2) {
            for (j = 0; j < num; j++) {
                int temp = (y * XSIZE) + x + j;
                check[temp] = true;
            }
            xline[xline_num][0] = x;
            xline[xline_num][1] = y;
            xline[xline_num][2] = num;
            xline_num++;
        }   
    }
    for (i = 0; i < (YSIZE * XSIZE); i++) {
        check[i] = false;
    }
    for (i = 0; i < (YSIZE * XSIZE); i++) {
        if (check[i]) continue;
        y = i / XSIZE;
        x = i % XSIZE;
        printf("(%d, %d): %d\n", x, y, board->tiles[y][x]);
        k = board->tiles[y][x];
        num = 1;
        ty = y +1;
        while (ty < YSIZE) {
            if (k == board->tiles[ty][x]) {
                num++;
                ty++;
            }
            else {
                break;
            }
        }        
        if (num > 2) {
            for (j = 0; j < num; j++) {
                int temp = ((y + j) * XSIZE) + x;
                check[temp] = true;
            }
            yline[yline_num][0] = x;
            yline[yline_num][1] = y;
            yline[yline_num][2] = num;
            yline_num++;
        }

    }

    printf("x, y lines : %d, %d\n", xline_num, yline_num);
    // 가로줄 5이상, 4, 3개 연속
    for (i = 0; i < xline_num; i++) {
        x = xline[i][0];
        y = xline[i][1];
        printf("from (%d, %d), %d EA xline\n", x, y, xline[i][2]);
        if (xline[i][2] >= 5) {
            k = board->tiles[y][x];
            for (int m = 0; m < YSIZE; m++) {
                for (int n = 0; n < XSIZE; n++) {
                    if (board->tiles[m][n] == k) {
                        //board->tiles[m][n] = 0;
                        bombBoard(board, n, m);
                    }
                }
            }            
        }
        if (xline[i][2] >= 4) {
            for (j = 0; j < XSIZE; j++) {
                //board->tiles[y][j] = 0;
                bombBoard(board, j, y);
            }
        }
        else if (xline[i][2] == 3) {
            for (j = 0; j < 3; j++) {
                //board->tiles[y][x + j] = 0;
                bombBoard(board, x+j, y);
            }
        }
    }

    // 세로줄 5이상, 4, 3개 연속
    for (i = 0; i < yline_num; i++) {        
        x = yline[i][0];
        y = yline[i][1];
        printf("from (%d, %d), %d EA yline\n", x, y, yline[i][2]);
        if (yline[i][2] >= 5) {
            k = board->tiles[y][x];
            for (int m = 0; m < YSIZE; m++) {
                for (int n = 0; n < XSIZE; n++) {
                    if (board->tiles[m][n] == k) {
                        //board->tiles[m][n] = 0;
                        bombBoard(board, n, m);
                    }
                }
            }
        }
        if (yline[i][2] >= 4) {
            for (j = 0; j < YSIZE; j++) {
                //board->tiles[j][x] = 0;
                bombBoard(board, x, j);
            }
        }
        else if (yline[i][2] == 3) {
            for (j = 0; j < 3; j++) {
                //board->tiles[y+j][x] = 0;
                bombBoard(board, x, y+j);
            }
        }
    }

    // 가로 세로줄 만났을때, 직사각형
    int x1, x2, y1, y2, num1, num2;
    for (i = 0; i < xline_num; i++) {
        x1 = xline[i][0];
        y1 = xline[i][1];
        num1 = xline[i][2];
        for (j = 0; j < yline_num; j++) {
            x2 = yline[j][0];
            y2 = yline[j][1];
            num2 = yline[j][2];
            if (x1 <= x2 && x2 <= (x1 + num1 - 1) && y2 <= y1 && y1 <= (y2 + num2 - 1)) {
                printf("********* WOW RECTANGLE!! ********\n");
                printf("xline : (%d, %d) + %d, yline : (%d, %d) + %d\n", x1, y1, num1, x2, y2, num2);
                for (int m = x1; m < (x1+num1); m++) {
                    for (int n = y2; n < (y2+num2); n++) {
                        //board->tiles[n][m] = 0;
                        bombBoard(board, m, n);
                    }
                }
            }            
        }
    }
}

void fillBoard(Board* board) {
    int i, j;
    bool check = false;
    for (i = 0; i < YSIZE; i++) {
        check = false;
        for (j = 0; j < XSIZE; j++) {
            if (board->tiles[i][j] == 0) {
                check = true;
                for (int k = i; k > 0; k--) {
                    board->tiles[k][j] = board->tiles[k - 1][j];                   
                }
                board->tiles[0][j] =  rand() % board->nitems + 1;                
            }
        }
        if (check) {
            display();
            Sleep(500);
        }
    }
}

// curr: 마우스가 클릭된 타일 위치를 알려준다.
// move: 마우스가 움직인 방향을 알려준다. (0, 1), (0, -1), (1, 0), (-1, 0) 중의 하나이다.
void mouseMotion(Board *board, int tile[2], int move[2])
{
    
	// 마우스를 이용하여 타일을 움직였을 때 해당 내용을 구현해야 한다
	printf("(%d, %d) move by (%d, %d)\n", tile[0], tile[1], move[0], move[1]); // 디버깅 코드. 지워도 됩니다.
    if (!animation) {
        animation = true;
        // SWAP
        int k = board->tiles[tile[1]][tile[0]];
        board->tiles[tile[1]][tile[0]] = board->tiles[tile[1] + move[1]][tile[0] + move[0]];
        board->tiles[tile[1] + move[1]][tile[0] + move[0]] = k;
        bool check = false;
        while (checkBoard(board)) {
            check = true;
            removeBoard(board);
            display();
            Sleep(1000);
            fillBoard(board);
        }
        if (!check) {
            k = board->tiles[tile[1]][tile[0]];
            board->tiles[tile[1]][tile[0]] = board->tiles[tile[1] + move[1]][tile[0] + move[0]];
            board->tiles[tile[1] + move[1]][tile[0] + move[0]] = k;
        }
        animation = false;
    }
    
}


// 보드를 변화시키고 화면에 반영하는 예제 코드
void testRemove(Board *board)
{
    int i, k, n = 3;

    for (k = 0; k < n; k++)
        board->tiles[5 - k][5] = 0;  // 타일 값이 0일 경우 폭발 그림이 출력된다
    display();  // 화면에 변화된 보드를 그린다
    Sleep(300); // 너무 빠르면 과정이 안보이므로 적당한 시간동안 기다린다
    for (i = 0; i < n; i++) {
        for (k = 5; k > 0; k--) {
            board->tiles[k][5] = board->tiles[k - 1][5];
        }
        board->tiles[0][5] = rand() % board->nitems + 1;
        display();  // 화면에 변화된 보드를 그린다. 이 함수를 호출하지 않으면 
		            // 내용이 변화되어도 화면에 나타나지 않는다.
        Sleep(100); // 너무 빠르면 과정이 안보이므로 적당한 시간동안 기다린다
    }
}



int main(int argc, char** argv)
{
    Board board;

    gameInit(&board);
    gameStart(&board);


    return 0;
}
