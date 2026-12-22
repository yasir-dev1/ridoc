#include <stdlib.h>
#include <stdio.h>
#include <errno.h>
#include <unistd.h>
#include <termios.h>


struct termios orig_termios;

void die(char *e){
	perror(e);
	exit(1);
}


void disableRawMode(){
	if (tcsetattr(STDIN_FILENO,TCSAFLUSH,&orig_termios) == -1)die("tcsetattr");
}

void enableRawMode(){
	if (tcgetattr(STDIN_FILENO,&orig_termios) == -1)die("tcgetattr");
	atexit(disableRawMode);

	struct termios raw = orig_termios;
	raw.c_iflag &= ~(ICRNL | IXON);
	raw.c_oflag &= ~(OPOST);
	raw.c_lflag &= ~(ECHO  | ICANON | ISIG);
	raw.c_cc[VMIN] = 0;
	raw.c_cc[VTIME] = 1;
	if(tcsetattr(STDIN_FILENO,TCSAFLUSH,&raw) == -1)die("tcsetattr");
}




int main(){
	enableRawMode();

	while(1){
		char c = '\0';
		if(read(STDIN_FILENO,&c,1) == -1 && errno != EAGAIN)die("read");
		if (c < 32 || c > 126) {
			printf("%d\r\n",c);
		}else {
			printf("%d ('%c')\r\n",c,c);
		}
		if (c == 'q')break;
	}
	
	return 0;
}
