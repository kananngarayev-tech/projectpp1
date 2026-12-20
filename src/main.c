#include <stdio.h>
#include <stdbool.h>

#define TRUE 1
#define FALSE 0

#define N 5

typedef char BOOL;

BOOL isCoolMatrix(int  [N][N]);

/* NO CHANGES to be done on main!!! */
int main(void)
{
    int matrix1 [N][N] = {
        {4, 4, 3, 1, 2},
        {2, 5, 4, 7, 5},
        {7, 8, 5, 6, 8},
        {4, 2, 6, 5, 6},
        {7, 3, 2, 1, 4}
    };

    int matrix2 [N][N] = {
        {0, 5, 9, 7, 3},
        {1, 5, 6, 8, 3},
        {4, 7, 5, 9, 3},
        {3, 2, 1, 6, 0},
        {4, 2, 6, 7, 9}
    };

    printf("%s\n", isCoolMatrix(matrix1) ? "true" : "false"); // true
    printf("%s\n", isCoolMatrix(matrix2) ? "true" : "false"); // false

    return 0;
}


// You fill in here
BOOL isCoolMatrix(int arr [N][N]){
    int sum_left = 0;
    int sum_right = 0;

    for(int i = 0; i<N; i++){
        sum_left += arr[i][i]; // Left diagonal
        sum_right += arr[i][N-1-i];  // Right diagonal
    }
    
    if(sum_left == sum_right){//if sums are equal, avgs also equal
        return TRUE;
    }
    else return FALSE;
}
