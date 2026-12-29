#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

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
    if(player==1){
        x=end%10-start%10;
        y=end/10-start/10;
    }
    else{
        x=start%10-end%10;
        y=start/10-end/10;
    } 
    return abs(x)*x+abs(y)*y;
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

int ai_player_1155233275 ( int player , const int * board ){
    int beststep=0,score=-99;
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
                        if(moveBoard[m*10+k]!=0&&scorecnt_1155233275(start,m*10+k,player)>score){
                            score=scorecnt_1155233275(start,m*10+k,player);
                            beststep=start*100+m*10+k;
                        }
                        if(moveBoard[m*10+k]!=0&&scorecnt_1155233275(start,m*10+k,player)==score){
                            int startold=beststep/100;
                            if(player==1){
                                if((startold/10+startold%10)>(i+j))
                                    beststep=start*100+m*10+k; 
                            }else{
                                if((startold/10+startold%10)<(i+j))
                                    beststep=start*100+m*10+k; 
                            }
                        }
                    }
                }
            }
        }
    }
    return beststep;
}