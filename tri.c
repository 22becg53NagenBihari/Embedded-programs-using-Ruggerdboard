#include <stdio.h>
float areaTriangle(float b, float h) {
    return 0.5 * b * h;
}
int main() {
    printf("Area = %.2f", areaTriangle(10, 4));
    return 0;
}
