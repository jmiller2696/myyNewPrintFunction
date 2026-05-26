// Attempt at recreating printf in C
// %s, %c, $d - string, char, int
// No libraries except system calls
// Using _Write() Linked from the C Runtime Library via MSVC

/*
MEMORY RULES _write()
    //0 - standard Input
    //1 - standard Output
    //2 - standard error*/
/*

UTILITY FUNCTIONS
strlength() - length of string
puts() - 1 string to screen
putchar() - print a single char
chardup() - take one argument - turns single char into null terminated string
*/


#include <windows.h>
//#include "x86args.h" (Included Inline in printF()) 

#define putchar(x)  _write(1, chardup(x), 1);


// turn single char into null-terminated String
// takes char - creates a buffer 
char *chardup (const char c) { 
    static char buf[2];
    char *p;
    p = buf;

    //buf has 2 bytes - POSTFIX INCREMENT/DECREMENTING - Assigns first -> Then increments/decrements
    *p++ = c; // looks to where p is currently pointing (buf[0]) - writes value of c to buf[0] - increments p to point at [buf[1]]
    *p-- = 0; // p is pointing to buf[1] - writes 0 (NULL Terminator) to buf[1] - decrements p to point at buf[0]

    return buf;
}

unsigned int strlength(const char *str) {
    unsigned int n;
    const char *p;

    //*p will hit the NULL Terminating 0 - *p == 0 making *p false - Ending loop
    for (p=str, n=0; *p; p++, n++);
    return n;
}

int puts(const char* str) {
    unsigned int n;
    n = strlength(str);
    if (n < 1) return -1;
    
    //0 - standard Input
    //1 - standard Output
    //2 - standard error
    return _write(1, str, n);
}

// Variable length Argument Function (...), 1st is format scpecification - Own version of va_arg kinda

void __cdecl printf(const char *fmt, ...) {
    const char **p;
    unsigned int _x;

    // ASSEMBLY - gets address of the fmt paramter on the stack - Moves 4 bytes to the first variadic argument - stores it into a C variable '_x'
    __asm {
        lea eax, fmt     ;
        add eax, 4       ; 
        mov _x, eax    ; 
    }

    // typecast _x into Char** - p behaves as an array of string pointers
    p = (const char **)_x;

    //Grabbing the first argument and runnig it thru puts - then the second. WOrks rn because i know how many args im giving it - must find a way to get # of args before calling
    puts(p[0]);
    puts(p[1]);
}



int main () {
    printf("%s\n%s\n", "Arg 2\n", "arg 3\n");
    return 0;
}