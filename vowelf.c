#include <stdio.h>
int countVowels(char str[]) {
    int count = 0;
    for(int i = 0; str[i]; i++) {
        char ch = str[i] | 32; // convert to lowercase
        if(ch == 'a' || ch == 'e' || ch == 'i' || ch == 'o' || ch == 'u')
            count++;
    }
    return count;
}
int main() {
    char s[] = "Beautiful";
    printf("Vowels = %d\n", countVowels(s));
    return 0;
}
