//--------------------------------------------------------------------
// bigintaddopt.s                                                      
// Author: Vikram Kakaria and Saurish Srivastava '27                  
//--------------------------------------------------------------------

    .equ    FALSE,          0
    .equ    TRUE,           1
    .equ    UNSIGNED_LONG,  8
    .equ    MAX_DIGITS,     32768
    .equ    AULDIGITS,      8
    .equ    LLENGTH,        0

 //--------------------------------------------------------------------
    .section .text

    //----------------------------------------------------------------
    // This function takes in longs lLength1 and lLength2 and returns the 
    // larger of the two numbers.
    // BigInt_larger: static long BigInt_larger(long lLength1, 
    // long lLength2)
    //----------------------------------------------------------------

// Must be a multiple of 16
.equ    BIGINT_LARGER_STACK_BYTECOUNT, 32

// Register assignments
LLENGTH1    .req    x19    // holds lLength1
LLENGTH2    .req    x20    // holds lLength2
LLARGER     .req    x21    // holds the larger length to return

BigInt_larger:
    // Prolog
    sub     sp, sp, BIGINT_LARGER_STACK_BYTECOUNT
    str     x30, [sp, 0]
    str     x19, [sp, 8]
    str     x20, [sp, 16]
    str     x21, [sp, 24]

    // move incoming args into our regs
    mov     LLENGTH1, x0
    mov     LLENGTH2, x1

    // if (lLength1 <= lLength2) goto else1
    cmp     LLENGTH1, LLENGTH2
    ble     else1
    
    // then lLarger = lLength1, goto endIf1
    mov     LLARGER, LLENGTH1
    b       endIf1

else1:
    // else lLarger = lLength2
    mov     LLARGER, LLENGTH2

endIf1:
    // return lLarger in x0
    mov     x0, LLARGER

    // Epilog: restore callee‑saved and return
    ldr     x30, [sp, 0]
    ldr     x19, [sp, 8]
    ldr     x20, [sp, 16]
    ldr     x21, [sp, 24]
    add     sp, sp, BIGINT_LARGER_STACK_BYTECOUNT
    ret

    .size   BigInt_larger, .-BigInt_larger


    //----------------------------------------------------------------
    // Compute the sum of oAddend1 and oAddend2 and then store this 
    // into oSum. Overflow would result in returning 0 for false, 
    // but otherwise 1 is returned (for true).
    // BigInt_add: int BigInt_add(BigInt_T oAddend1, BigInt_T oAddend2, 
    // BigInt_T oSum)
    //----------------------------------------------------------------
    
    // Must be a multiple of 16
    .equ    BIGINT_ADD_STACK_BYTECOUNT, 64
    
    // Register assignments
    OADDEND1     .req    x19    // oAddend1 pointer
    OADDEND2     .req    x20    // oAddend2 pointer
    OSUM         .req    x21    // oSum pointer
    LSUMLENGTH   .req    x22    // lSumLength
    LINDEX       .req    x23    // lIndex
    ULSUM        .req    x24    // ulSum
    ULCARRY      .req    x25    // ulCarry

    .global BigInt_add

BigInt_add:
    // Prolog
    sub     sp, sp, BIGINT_ADD_STACK_BYTECOUNT
    str     x30, [sp, 0]
    str     x19, [sp, 8]  
    str     x20, [sp, 16]
    str     x21, [sp, 24]
    str     x22, [sp, 32]
    str     x23, [sp, 40]
    str     x24, [sp, 48]
    str     x25, [sp, 56]

    // stash incoming args
    mov     OADDEND1, x0
    mov     OADDEND2, x1
    mov     OSUM,     x2

    // lSumLength = BigInt_larger(oAddend1->lLength, oAddend2->lLength)
    ldr     x0, [OADDEND1, LLENGTH]
    ldr     x1, [OADDEND2, LLENGTH]
    bl      BigInt_larger
    mov     LSUMLENGTH, x0

    // if (oSum->lLength <= lSumLength) goto endIf2
    ldr     x1, [OSUM, LLENGTH]
    cmp     x1, LSUMLENGTH
    ble     endIf2
    
    // else memset(aulDigits,0,MAX_DIGITS*sizeof(unsigned long))
    add      x0, OSUM, AULDIGITS
    mov      w1, 0
    mov      x2, MAX_DIGITS*UNSIGNED_LONG
    bl       memset

endIf2:
    // ulCarry = 0; lIndex = 0
    mov     ULCARRY, 0
    mov     LINDEX, 0

additionLoop:
    // if (lIndex >= lSumLength) break
    cmp     LINDEX, LSUMLENGTH
    bge     endAdditionLoop

    // ulSum = ulCarry; ulCarry = 0
    mov     ULSUM, ULCARRY
    mov     ULCARRY, 0

    // ulSum += oAddend1->aulDigits[lIndex]
    add     x0, OADDEND1, AULDIGITS
    ldr     x0, [x0, LINDEX, lsl 3]
    add     ULSUM, ULSUM, x0
    
    // if (oAddend1->aulDigits[lIndex] <= ulSum) goto endIf3
    cmp     x0, ULSUM
    bls     endIf3

    // ulCarry = 1
    mov     ULCARRY, 1
    
endIf3:
    // ulSum += oAddend2->aulDigits[lIndex]
    add     x0, OADDEND2, AULDIGITS
    ldr     x0, [x0, LINDEX, lsl 3]
    add     ULSUM, ULSUM, x0

    // if (oAddend1->aulDigits[lIndex] <= ulSum) goto endIf4
    cmp     x0, ULSUM
    bls     endIf4

    // ulCarry = 1
    mov     ULCARRY, 1

endIf4:
    // store digit
    add     x0, OSUM, AULDIGITS
    mov     x1, LINDEX
    str     ULSUM, [x0, x1, lsl 3]
    
    // lIndex++
    add     LINDEX, LINDEX, 1
    b       additionLoop

endAdditionLoop:
    // if carry out of last column goto endIf5
    cmp     ULCARRY, 1
    bne     endIf5

    // if (lSumLength != MAX_DIGITS) goto else2
    cmp     LSUMLENGTH, MAX_DIGITS
    bne     else2
    
    // if at max digits, return FALSE
    mov     x0, FALSE
    ldr     x30, [sp]
    ldr     x19, [sp, 8]
    ldr     x20, [sp, 16]
    ldr     x21, [sp, 24]
    ldr     x22, [sp, 32]
    ldr     x23, [sp, 40]
    ldr     x24, [sp, 48]
    ldr     x25, [sp, 56]
    add     sp, sp, BIGINT_ADD_STACK_BYTECOUNT
    ret

else2:
    // append carry
    mov     x0, 1
    add     x1, OSUM, AULDIGITS
    mov     x2, LSUMLENGTH
    str     x0, [x1, x2, lsl 3]
    
    // lSumLength++
    add     LSUMLENGTH, LSUMLENGTH, 1

endIf5:
    // update length and return TRUE
    str     LSUMLENGTH, [OSUM, LLENGTH]
    
    // Epilog
    mov     x0, TRUE
    ldr     x30, [sp]
    ldr     x19, [sp, 8]
    ldr     x20, [sp, 16]
    ldr     x21, [sp, 24]
    ldr     x22, [sp, 32]
    ldr     x23, [sp, 40]
    ldr     x24, [sp, 48]
    ldr     x25, [sp, 56]
    add     sp, sp, BIGINT_ADD_STACK_BYTECOUNT
    ret

    .size   BigInt_add, .-BigInt_add
