// WACP to write welcome to embedded world in myfile.txt
#include<stdio.h>
#include<stdlib.h>
int main(){
	char name[30],ch;
	FILE *fp;
	printf("\n Enter new file name:");
	scanf("%[^\n]",name);
	fp= fopen(name,"r");
	if (fp==NULL){
		printf("\n Fail to create A file\n");
		exit(1);
	}
	printf("\nFile Created Successfully");
	printf("\n Data in %s File \n",name);
	while((ch = getc(fp))!=EOF)
		putchar(ch);
	fclose(fp);
}
