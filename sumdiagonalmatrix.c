#include <stdio.h>
int sumAboveDiagonal(int mat[3][3]) {
    int sum = 0;
    for(int i = 0; i < 3; i++)
        for(int j = i + 1; j < 3; j++)
            sum += mat[i][j];
    return sum;
}
int main() {
    int mat[3][3] = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}
    };
    printf("Sum = %d", sumAboveDiagonal(mat));
    return 0;
}
