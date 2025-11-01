#include <stdio.h>
void transpose(int a[2][2], int t[2][2]) {
    for(int i = 0; i < 2; i++)
        for(int j = 0; j < 2; j++)
            t[j][i] = a[i][j];
}
int main() {
    int a[2][2] = {{1, 2}, {3, 4}}, t[2][2];
    transpose(a, t);
    printf("Transpose:\n");
    for(int i = 0; i < 2; i++, printf("\n"))
        for(int j = 0; j < 2; j++)
            printf("%d ", t[i][j]);
    return 0;
}

