#include<termios.h>
#include<sys/types.h>
#include<sys/stat.h>
#include<fcntl.h>
#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
int main(){
	int fd;
	fd=open("/dev/ttyUSB1",O_RDWR);
	if (fd<0)
	{
		printf("Fail to open device file\n");
		exit(1);
	}
	else{
		printf("Port open Successfully\n");
	}
}
