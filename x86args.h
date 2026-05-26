/*
* x86args.h - Variable length arguments macro for IA32
*
*/

#ifndef x86ARGS
#define x86ARGS

/*
* Args :: Int* -> int*
*/

#define Args(arg) \
    __asm {       \
        lea eax, [ebp+12] \
        mov arg, eax      \
    }

 #endif

 //Grabs pointer to stack frame and advances it by 8 bytes to where the function arguments start and gives me a pointer to access that memory direcly
 // Helper to access variable arguments once i can figure out how many there are. 
 // Skips the first 8 bytes that contain the return address and old ebp
 // Lets me impelemt variable number of argument functions by manually accessing each argument in the list when i don't know the number of args in the list