#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void printMatrix(char matrix[][3]){
       int i,j;
       
       for(i=0; i<3; i++){
        for(j=0; j<3; j++){
            printf("%c   ",matrix[i][j]);
            if(j<2){
                printf("|");
                printf("   ");
            }
        }
        if(i<2){
            printf("\n");
            printf("-----------------");
            printf("\n");
        }

    }
}


int draw(char matrix[][3]){

    int i,j;
    for(i=0;i<3;i++){
        for(j=0;j<3;j++){
            if(matrix[i][j] == ' '){
               return 1;
            }
        }
    }
    return 0;
}

void changingValue(char matrix[][3], char u_ch){

    int row,column;

        printf("enter position to inset %c: ",u_ch);
        scanf("%d%d",&row,&column);
    
        if(row < 1 || row > 3 || column < 1 || column > 3){
            printf("Invalid position!\n\n");
        }
        else if(matrix[row-1][column-1] == ' '){
            matrix[row-1][column-1] = u_ch;
            printf("Character inserted successfully!\n\n");
        }
        else{
            printf("This cell is already occupied! Choose another position.\n\n");
        }
    

    printMatrix(matrix);
    printf("\n");
}

void compChance(char matrix[][3], char u_ch){

    char c_ch;

    if(u_ch == 'X'){
         
        c_ch = 'O';
    }
    else{
        c_ch = 'X';
    }


    int row,col;
    row = rand() % 3;
    col = rand() % 3;

    while(matrix[row][col] != ' '){

        row = rand() % 3;
        col = rand() % 3;
    }

    matrix[row][col] = c_ch;

    printf("\n");
    printMatrix(matrix);
    

}

int checkWinner(char matrix[][3])
{

    for(int i = 0; i < 3; i++)
    {
        // Check row
        if(matrix[i][0] != ' ' &&
           matrix[i][0] == matrix[i][1] &&
           matrix[i][1] == matrix[i][2]){

            printf("Player with character %c won\n",  matrix[i][0]);
            return 1;
        }

        // Check column
        if(matrix[0][i] != ' ' &&
           matrix[0][i] == matrix[1][i] &&
           matrix[1][i] == matrix[2][i]){
        
            printf("Player with character %c won\n",  matrix[0][i]);
            return 1;
        }
    }

    // Check first diagonal
    if(matrix[0][0] != ' ' &&
       matrix[0][0] == matrix[1][1] &&
       matrix[1][1] == matrix[2][2]){

        printf("Player with character %c won\n",  matrix[0][0]);
        return 1;
    }

    // Check second diagonal
    if(matrix[0][2] != ' ' &&
       matrix[0][2] == matrix[1][1] &&
       matrix[1][1] == matrix[2][0]){
        
        printf("Player with character %c won\n",  matrix[0][2]);
        return 1;
    }

    // If Draw
    int res = draw(matrix);
    if(res == 0){
        printf("It's a Draw!!");
        return 2;
    }
    return 0;
}


int main(){
    
    char matrix[3][3] = {
        {' ', ' ', ' '},
        {' ', ' ', ' '},
        {' ', ' ', ' '}

    };

    char u_ch;
    printf("Select your character X or O: ");
    scanf("%c",&u_ch);
    srand(time(NULL));

    int flag = 1,res;

    while(flag == 1){
        changingValue(matrix, u_ch);
        printf("\n\n");
        res = checkWinner(matrix);
        if(res != 0){
            break;
        }
        flag = 0;
        if(flag == 0){
            compChance(matrix, u_ch);
            printf("\n\n");
            res = checkWinner(matrix);
            if(res != 1){
                break;
            }
            flag = 1;
        }
    }

}