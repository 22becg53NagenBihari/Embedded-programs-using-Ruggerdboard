#include<stdio.h>
#include<stdlib.h>
int main(){
	char name[30];
	FILE *fp;
	printf("\n Enter new file name:");
	scanf("%[^\n]",name);
	fp= fopen(name,"w");
	if (fp==NULL){
		printf("\n Fail to create A file\n");
		exit(1);
	}
	printf("\nFile Created Successfully");
}
