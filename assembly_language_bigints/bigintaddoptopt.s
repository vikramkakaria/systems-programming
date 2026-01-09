//--------------------------------------------------------------------
// bigintaddoptopt.s                                                      
// Author: Vikram Kakaria and Saurish Srivastava '27                  
//--------------------------------------------------------------------

.equ    TRUE, 1
.equ    FALSE, 0
.equ    MAX_DIGITS, 32768

.equ    LLENGTH, 0
.equ    AULDIGITS, 8
.equ    UNSIGNED_LONG, 8        

//--------------------------------------------------------------------
.section .text

// has to be a multiple of 16: save x30, x19-x26 => 8 regs *8 =64
// pad this to 80 in case (next multiple of 16)
.equ    BIGINT_ADD_STACK_BYTECOUNT, 80

// parameter registers
OADDEND1   .req x19
OADDEND2   .req x20
OSUM       .req x21

// local temporaries
ULCARRY    .req x22    // carry flag
ULSUM      .req x23    // temp sum
LINDEX     .req x24    // byte-index
LSUMLENGTH .req x25    // sum length
LBACKWARD  .req x26    // backward loop counter

.global BigInt_add

BigInt_add:
    // allocate stack and save regs
    sub     sp, sp, BIGINT_ADD_STACK_BYTECOUNT

    // save x30, x19-x26
    str     x30, [sp, #0]
    str     x19, [sp, #8]
    str     x20, [sp, #16]
    str     x21, [sp, #24]
    str     x22, [sp, #32]
    str     x23, [sp, #40]
    str     x24, [sp, #48]
    str     x25, [sp, #56]
    str     x26, [sp, #64]

    // move parameters
    mov     OADDEND1, x0
    mov     OADDEND2, x1
    mov     OSUM,     x2

    // inline BigInt_larger: LSUMLENGTH = max(len1, len2)
    ldr     x0, [OADDEND1, #LLENGTH]
    ldr     x1, [OADDEND2, #LLENGTH]
    cmp     x0, x1
    bge     else1
    mov     LSUMLENGTH, x1
    b       endif1

else1:
    mov     LSUMLENGTH, x0

endif1:
    ldr     x0, [OSUM, #LLENGTH]
    cmp     x0, LSUMLENGTH
    ble     endif2
    add     x0, OSUM, #AULDIGITS
    mov     w1, #0
    mov     x2, #(MAX_DIGITS * UNSIGNED_LONG)
    bl      memset

endif2:
    // shift pointers to digit arrays
    add     OADDEND1, OADDEND1, #AULDIGITS
    add     OADDEND2, OADDEND2, #AULDIGITS
    add     OSUM,     OSUM,     #AULDIGITS

    // setup backward loop counter & index
    mov     LBACKWARD, LSUMLENGTH
    add     LBACKWARD, LBACKWARD, #1
    mov     LINDEX, #0

    // clear carry flag
    adds    x0, x0, #0

    // guarded backward loop from ch5
    b       runLoop

loop1:
    ldr     x0, [OADDEND1, LINDEX]
    ldr     x1, [OADDEND2, LINDEX]
    adcs    x0, x0, x1
    str     x0, [OSUM, LINDEX]
    add     LINDEX, LINDEX, #UNSIGNED_LONG

runLoop:
    sub    LBACKWARD, LBACKWARD, #1        
    cbnz   LBACKWARD, loop1    

    // restore pointers
    sub     OADDEND1, OADDEND1, #AULDIGITS
    sub     OADDEND2, OADDEND2, #AULDIGITS
    sub     OSUM,     OSUM,     #AULDIGITS

    // carry-out handling
    bcc     endif3                  // if no carry
    cmp     LSUMLENGTH, #MAX_DIGITS
    beq     maxDigCond             // if at max digits

    // append carry
    mov     x0, #1
    add     x1, OSUM, #AULDIGITS
    str     x0, [x1, LSUMLENGTH, lsl #3]
    add     LSUMLENGTH, LSUMLENGTH, #1
    b       endif3

maxDigCond:
    // overflow -> return FALSE
    mov     x0, #FALSE
    b       epilog

endif3:
    // write new length and return TRUE
    str     LSUMLENGTH, [OSUM, #LLENGTH]
    mov     x0, #TRUE

epilog:
    // restore regs and stack
    ldr     x30, [sp, #0]
    ldr     x19, [sp, #8]
    ldr     x20, [sp, #16]
    ldr     x21, [sp, #24]
    ldr     x22, [sp, #32]
    ldr     x23, [sp, #40]
    ldr     x24, [sp, #48]
    ldr     x25, [sp, #56]
    ldr     x26, [sp, #64]
    add     sp, sp, BIGINT_ADD_STACK_BYTECOUNT
    ret

    .size   BigInt_add, .-BigInt_add
    
