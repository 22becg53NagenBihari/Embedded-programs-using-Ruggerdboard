#include <stdio.h>
int sumEven(int arr[], int n) {
    int sum = 0;
    for(int i = 0; i < n; i++)
        if(arr[i] % 2 == 0) sum += arr[i];
    return sum;
}
int main() {
    int a[] = {2, 5, 8, 3, 10};
    printf("Sum = %d\n", sumEven(a, 5));
    return 0;
}
