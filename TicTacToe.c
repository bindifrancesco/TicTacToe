#include<unistd.h>
#include<termios.h>
#include<stdio.h>
#include<stdlib.h>
#include<ctype.h>


struct termios strutturaOriginaleTermios;

void disableRawMode(){
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &strutturaOriginaleTermios);
}

void enableRawMode(){
    tcgetattr(STDIN_FILENO, &strutturaOriginaleTermios);
    atexit(disableRawMode);                                         //atexit comes from stdlib.h, we use it to register atexit
    struct termios raw = strutturaOriginaleTermios;
    raw.c_lflag &= ~(ECHO | ICANON);                                //Doesnt show the printed characters.
                                                                    //c_lflag is miscellaneous or 'local' flag, other flags are c input, output and control flags
                                                                    //~ECHO = 11111111111111111111111111110111
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);                       //Apply to terminal. TCSAFLUSH specifies when to apply the changes.    
}


int main(){
    enableRawMode();
    char c;
    while(read(STDIN_FILENO, &c, 1)==1 && c != 'q'){
        if(iscntrl(c)){ //isctrl tests if a character is a control one so non printable
            printf("%d\n",c);
        }else{
            printf("%d ('%c')\n", c, c);
        }
    }
    
return 0;
}

//#TO DO Punto 9

    /*
     * We are asking read() to read 1 byte from the standard input into the variable c, 
	 *and to keep doing it until there are no more bytes to read. 
	 *read() returns the number of bytes that it read, and will return 0 when it reaches the end of a file.
     *What we want is raw mode. Unfortunately, there is no simple switch you can flip to set the terminal to raw mode. 
     *Raw mode is achieved by turning off a great many flags in the terminal.
     *The ECHO feature causes each key you type to be printed to the terminal, so you can see what you’re typing. 
     *This is useful in canonical mode, but really gets in the way when we are trying to carefully render a user interface in raw mode. 
     *So we turn it off. This program does the same thing as the one in the previous step, it just doesn’t print what you are typing. 
     *You may be familiar with this mode if you’ve ever had to type a password at the terminal, when using sudo for example.
     *
     * We’ll save a copy of the termios struct in its original state, and use tcsetattr() to apply it to the terminal when the program exits.
     */





