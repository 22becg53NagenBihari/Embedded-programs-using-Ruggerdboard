#include <stdio.h>
int sumSquareDigits(int n) {
    int sum = 0;
    while(n) {
        int d = n % 10;
        sum += d * d;
        n /= 10;
    }
    return sum;
}
int main() {
    printf("Sum = %d", sumSquareDigits(123));
    return 0;
}
