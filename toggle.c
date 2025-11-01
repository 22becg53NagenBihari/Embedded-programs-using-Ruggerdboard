#include <stdio.h>
#include <ctype.h>
void toggleCase(char str[]) {
    for(int i = 0; str[i]; i++) {
        if(islower(str[i])) str[i] = toupper(str[i]);
        else if(isupper(str[i])) str[i] = tolower(str[i]);
    }
}
int main() {
    char str[100] = "HeLLo WoRLd";
    toggleCase(str);
    printf("Toggled: %s", str);
    return 0;
}
