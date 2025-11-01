// WACP to write welcome to embedded world in myfile.txt
#include<stdio.h>
#include<stdlib.h>
int main(){
	char name[30],ch;
	FILE *fp;
	printf("\n Enter new file name:");
	scanf("%[^\n]",name);
	fp= fopen(name,"w");
	if (fp==NULL){
		printf("\n Fail to create A file\n");
		exit(1);
	}
	printf("\nFile Created Successfully");
	printf("\n Enter data into file & press \"ctrl+d\" to end\n");
	while((ch = getchar())!=EOF)
		fputc(ch,fp);
	fclose(fp);
}
