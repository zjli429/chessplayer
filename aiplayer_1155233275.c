#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <time.h>
#include <string.h>

int laststep_1155233275=0;
int directions_1155233275[8][2] = {
    {1, 0}, {-1, 0},   // vertical 
    {0, 1}, {0, -1},   // horizontal
    {1, 1}, {-1, -1},  
    {1, -1}, {-1, 1}   // diagonal 
};
int win_1155233275(int board[]){
    int flag=1;
        for(int i=68;i<=88;i++){
            if(i==68||i==78||i==77||i>=86){
               flag=flag*board[i];
            }
        }
    if(flag>=1&&flag<64)
        return 1;
    flag=1;
    for(int i=11;i<=31;i++){
        if(i<=13||i==21||i==22||i==31){
            flag=flag*board[i];
        }
    }
    if(flag>1&&flag<=64)
        return 2;
    return 0;
}

int scorecnt_1155233275(int start, int end,int player){//give score for each box
    int x, y;
    x=end%10-start%10;
    y=end/10-start/10;
    if(player==1)
    {
        return x+y;
    }
    else
        return -x-y;
    /*int val= (end%10)*(end/10)-(start%10)*(start/10);
    if(player==1)
    {
        return val;
    }
    else
        return -val;*/

    // if(player==1){
    //     x=end%10-start%10;
    //     y=end/10-start/10;
    // }
    // else{
    //     x=start%10-end%10;
    //     y=start/10-end/10;
    // } 
    // return abs(x)*x+abs(y)*y;
}

int findmove_1155233275(int board[], int moveBoard[], int start,int stp){//all possible moves given starting point
    int row=start / 10, col = start % 10;
    for (int d = 0; d < 8; d++) {
        int rowd = directions_1155233275[d][0];
        int cold = directions_1155233275[d][1];
        int flg=0;
        for(int i=1;i<=8;i++){
            int step = start + rowd * 10*i + cold*i;
            if(step<0||step>88||board[step]==-1){
                break;
            }
            if(i==1&&board[step]==0&&stp==0){
                moveBoard[step]=2;
            }
            if(board[step]==2||board[step]==1){
                if(flg==0)
                    flg=i;
                else
                    break;
            }
            if(i==flg*2&&board[step]==0){
                if(moveBoard[step]==1)
                    break;
                moveBoard[step]=1;
                findmove_1155233275(board,moveBoard,step,stp+1);
                break;
            }
        }
    }

    return 0;
}

int minimax_1155233275(int board[], int depth, int alpha, int beta, int player,int curplayer,int curvalue) {
    if (depth == 0) {
        return curvalue; 
    }
    int winner = win_1155233275(board);
    if (winner == player) return 100000;  
    if (winner == 3 - player) return -100000;  
    int moveBoard[89];
    int bestValue; 
    if (curplayer==player) {
        bestValue = -10000;
        for (int i = 11; i <= 88; i++) {
            if (board[i] == curplayer) {
                 /*for (int m = 0; m < 89; m++) {
                    moveBoard[m] = 0;
                }*/
                memset(moveBoard,0,89*sizeof(int));
                findmove_1155233275(board, moveBoard, i, 0);
                for (int j = 11; j <= 88; j++) {
                    if (moveBoard[j] != 0) {
                        // move
                        board[i] = 0;
                        board[j] = player;
                        curvalue=curvalue+scorecnt_1155233275(i, j,player);
                        int value = minimax_1155233275(board, depth - 1, alpha, beta, player, 3-curplayer,curvalue);
                        // undo the move
                        curvalue=curvalue-scorecnt_1155233275(i,j,player);
                        board[j] = 0;
                        board[i] = player;
                        if (value > bestValue) {
                            bestValue = value;
                        }
                        if (bestValue > alpha) {
                            alpha = bestValue;
                        }
                        if (alpha >= beta) {
                            // prune
                            return bestValue;
                        }
                    }
                }
            }
        }
    } else {
        // opponent's turn
        bestValue = 10000;
        for (int i = 11; i <= 88; i++) {
            if (board[i] == curplayer) {
                /*for (int m = 0; m < 89; m++) {
                    moveBoard[m] = 0;
                }*/
                memset(moveBoard,0,89*sizeof(int));
                findmove_1155233275(board, moveBoard, i, 0);
                for (int j = 11; j <= 88; j++) {
                    if (moveBoard[j] != 0) {
                        board[i] = 0;
                        board[j] = curplayer;
                        curvalue=curvalue-scorecnt_1155233275(i, j,curplayer);
                        int value = minimax_1155233275(board, depth - 1, alpha, beta, player,3-curplayer,curvalue);
                        // undo the move
                        board[j] = 0;
                        board[i] = curplayer;
                        curvalue=curvalue+scorecnt_1155233275(i, j,curplayer);
                        if (value < bestValue) {
                            bestValue = value;
                        }
                        if (bestValue < beta) {
                            beta = bestValue;
                        }
                        if (alpha >= beta) {
                            // prune
                            return bestValue;
                        }
                    }
                }
            }
        }
    }
    return bestValue;
}

int ai_player_1155233275 ( int player , const int * board ){
    clock_t start_t, end_t;
    start_t = clock();
    int beststep=0,score=-10000;
    int alpha = -10000, beta = 10000;
    for(int i=1;i<=8;i++){
        for(int j=1;j<=8;j++){
            int start=i*10+j;
            if(board[start]==player){
                int moveBoard[89],boardrep[89];
                for (int i = 0; i < 89; i++) {
                    moveBoard[i] = 0;
                    boardrep[i]=board[i];
                }
                boardrep[start]=0;
                findmove_1155233275(boardrep,moveBoard, start,0);
                moveBoard[start]=0;
                for(int m=1;m<=8;m++){
                    for(int k=1;k<=8;k++){
                        if(start*100+m*10+k==laststep_1155233275) continue;
                        if(moveBoard[m*10+k]!=0){
                            boardrep[m*10+k]=player;
                            int moveValue = minimax_1155233275(boardrep, 4, alpha, beta, player,3-player,scorecnt_1155233275(start,m*10+k,player));
                            if(moveValue>score){
                                score=moveValue;
                                beststep=start*100+m*10+k;
                            }
                            boardrep[m*10+k]=0;
                        }
                    }
                }
            }
        }
    }
    end_t = clock();
    double total_t = (double)(end_t - start_t) / CLOCKS_PER_SEC;
    printf("time:%f\n", total_t  );    
    laststep_1155233275=(beststep%100)*100+beststep/100;
    return beststep;
}