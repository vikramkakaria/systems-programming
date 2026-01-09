//--------------------------------------------------------------------
// mywc.s                                                             
// Author: Vikram Kakaria and Saurish Srivastava '27                 
//--------------------------------------------------------------------
    .equ EOF, -1
    .equ FALSE, 0
    .equ TRUE, 1

//--------------------------------------------------------------------
    .section .rodata

lineWordCharStr:
    .string "%7ld %7ld %7ld\n"

//--------------------------------------------------------------------
    .section .data

lLineCount:
    .quad   0

lWordCount:
    .quad   0

lCharCount:
    .quad   0

iInWord:
    .word   FALSE

//--------------------------------------------------------------------
    .section .bss

iChar:
    .skip   4

//--------------------------------------------------------------------
    .section .text
    
    //----------------------------------------------------------------
    Write to stdout counts of how many lines, words, and characters 
    are in stdin. A word is a sequence of non-whitespace characters. 
    Whitespace is defined by the isspace() function. Return 0.

    // The main function will then print this in the respective order 
    // given above.
    //----------------------------------------------------------------
    
    // Must be a multiple of 16
    .equ    MAIN_STACK_BYTECOUNT, 16

    // Call outside
    .global main
    
main:
    // Prolog
    sub     sp, sp, MAIN_STACK_BYTECOUNT
    str     x30, [sp]

readLoop:
   // if ((iChar = getchar()) == EOF) goto endReadLoop
   bl      getchar
   adr     x0, iChar
   str     w0, [x0]     
   cmp     w0, EOF
   beq     endReadLoop
   
   // lCharCount++
   adr     x0, lCharCount
   ldr     x1, [x0]
   add     x1, x1, 1
   str     x1, [x0]
   
ifStatement1:
   // if (isspace(iChar) == FALSE) goto else1
   adr     x0, iChar
   ldr     w0, [x0]
   cmp     w0, FALSE
   beq     else1

ifStatement2:
   // if (iInWord == FALSE) goto endIfStatement2
   adr     x0, iInWord
   ldr     w0, [x0]
   cmp     w0, FALSE
   beq     endIfStatement2

   // lWordCount++
   adr     x0, lWordCount
   ldr     x1, [x0]
   add     x1, x1, 1
   str     x1, [x0]

   // iInWord = FALSE
   mov     w0, FALSE
   adr     x0, iInWord
   str     w0, [x0]

endIfStatement2:
    // goto endIfStatement1
    b      endIfStatement1

else1:

ifStatement3:
   // if (iInWord == TRUE) goto endIfStatement3
   adr     x0, iInWord
   ldr     w0, [x0]
   cmp     w0, TRUE
   beq     endIfStatement3


   // iInWord = TRUE
   mov     w0, TRUE
   adr     x0, iInWord
   str     w0, [x0]

endIfStatement3:

endIfStatement1:

ifStatement4:
   // if (iChar != '\n') goto endIfStatement4
   adr     x0, iChar 
   ldr     w0, [x0]
   cmp     w0, '\n'
   bne     endIfStatement4

   // lLineCount++
   adr     x0, lLineCount
   ldr     x1, [x0]
   add     x1, x1, 1
   str     x1, [x0]

endIfStatement4:
    // goto readLoop
    b      readLoop

endReadLoop:

ifStatement5:
    // if (iInWord == FALSE) goto endIfStatement5
    adr    x0, iInWord
    ldr    w0, [x0]
    cmp    w0, FALSE
    bne    endIfStatement5

    // lWordCount++
    adr     x0, lWordCount
    ldr     x1, [x0]
    add     x1, x1, 1
    str     x1, [x0]

endIfStatement5:
    // printf("%7ld %7ld %7ld\n", lLineCount, lWordCount, lCharCount);
    adr     x0, lineWordCharStr
    adr     x1, lLineCount
    ldr     x1, [x1]
    adr     x2, lWordCount
    ldr     x2, [x2]
    adr     x3, lCharCount
    ldr     x3, [x3]
    bl      printf

    // Epilog and return 0
    mov     w0, 0
    ldr     x30, [sp]
    add     sp, sp, MAIN_STACK_BYTECOUNT
    ret

    .size   main, (. - main)
