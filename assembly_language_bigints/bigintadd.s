//--------------------------------------------------------------------
// bigintadd.s                                                        
// Author: Vikram Kakaria and Saurish Srivastava '27                  
//--------------------------------------------------------------------

    // In lieu of a boolean data type.
    .equ    FALSE, 0
    .equ    TRUE, 1

    // Constants used throughout program
    .equ    UNSIGNED_LONG, 8
    .equ    MAX_DIGITS, 32768

    .equ    AULDIGITS, 8
    .equ    LLENGTH, 0
//--------------------------------------------------------------------
    .section .text

    //----------------------------------------------------------------
    // Return the larger of lLength1 and lLength2
    // static long BigInt_larger(long lLength1, long lLength2)
    //----------------------------------------------------------------

    // Must be a multiple of 16
    .equ    BIGINT_LARGER_STACK_BYTECOUNT, 32

    // Local variable stack offsets:
    .equ    LLARGER, 8

    // Parameter stack offsets:
    .equ    LLENGTH2, 16
    .equ    LLENGTH1, 24

BigInt_larger:
    // Prolog
    sub     sp, sp, BIGINT_LARGER_STACK_BYTECOUNT
    str     x30, [sp]
    str     x0, [sp, LLENGTH1]
    str     x1, [sp, LLENGTH2]

    // long lLarger

ifStatement1:
    // if (lLength1 <= lLength2) goto else1
    ldr     x0, [sp, LLENGTH1]
    ldr     x1, [sp, LLENGTH2]
    cmp     x0, x1
    ble     else1

    // lLarger = lLength1
    ldr     x0, [sp, LLENGTH1]
    str     x0, [sp, LLARGER]

    // goto endIfStatement1
    b      endIfStatement1

else1:
    // lLarger = lLength2
    ldr     x0, [sp, LLENGTH2]
    str     x0, [sp, LLARGER]

endIfStatement1:
    // Epilog and return lLarger
    ldr     x0, [sp, LLARGER]
    ldr     x30, [sp]
    add     sp, sp, BIGINT_LARGER_STACK_BYTECOUNT
    ret

    .size   BigInt_larger, (. - BigInt_larger)

    //----------------------------------------------------------------
    // Assign the sum of oAddend1 and oAddend2 to oSum.  oSum should 
    // be distinct from oAddend1 and oAddend2.  Return 0 (FALSE) if 
    // an overflow occurred, and 1 (TRUE) otherwise.
    // int BigInt_add(BigInt_T oAddend1, BigInt_T oAddend2, 
    // BigInt_T oSum)
    //----------------------------------------------------------------

    // Must be a multiple of 16
    .equ    BIGINT_ADD_STACK_BYTECOUNT, 64

    // Local variable stack offsets:
    .equ    LSUMLENGTH, 8
    .equ    LINDEX, 16
    .equ    ULSUM, 24
    .equ    ULCARRY, 32

    // Parameter stack offsets:
    .equ    OSUM, 40
    .equ    OADDEND2, 48
    .equ    OADDEND1, 56

    // Call outside in optimization files
    .global BigInt_add

BigInt_add:
    // Prolog
    sub     sp, sp, BIGINT_ADD_STACK_BYTECOUNT
    str     x30, [sp]
    str     x0, [sp, OADDEND1]
    str     x1, [sp, OADDEND2]
    str     x2, [sp, OSUM]

   // Note: For unsigned longs, will need to use bls/bhs notation. 
   // unsigned long ulCarry
   // unsigned long ulSum
   // long lIndex
   // long lSumLength

   // assert(oAddend1 != NULL)
   // assert(oAddend2 != NULL)
   // assert(oSum != NULL)
   // assert(oSum != oAddend1)
   // assert(oSum != oAddend2)

   // Determine the larger length.
   // lSumLength = BigInt_larger(oAddend1->lLength, oAddend2->lLength)
   ldr      x0, [sp, OADDEND1]
   ldr      x0, [x0, LLENGTH]
   ldr      x1, [sp, OADDEND2]
   ldr      x1, [x1, LLENGTH]
   bl       BigInt_larger
   str      x0, [sp, LSUMLENGTH]

   // Clear oSum's array if necessary. 
   // if (oSum->lLength <= lSumLength) goto endIfStatement2
   ldr      x0, [sp, OSUM]
   ldr      x1, [x0, LLENGTH]
   ldr      x2, [sp, LSUMLENGTH]
   cmp      x1, x2
   ble      endIfStatement2


   // Use predefined number for AULDIGITS, since it is widely used.
   // memset(oSum->aulDigits, 0, MAX_DIGITS * sizeof(unsigned long))
   ldr      x0, [sp, OSUM]
   add      x0, x0, AULDIGITS
   mov      x1, 0
   mov      x2, MAX_DIGITS*UNSIGNED_LONG
   bl       memset

// When setting local variables, need to use the str command below.
endIfStatement2:
    // Perform the addition.
    // ulCarry = 0
    str     xzr, [sp, ULCARRY] 
    
    // lIndex = 0
    str     xzr, [sp, LINDEX]   

additionLoop:
    // if (lIndex >= lSumLength) goto endAdditionLoop
    ldr     x0, [sp, LINDEX]
    ldr     x1, [sp, LSUMLENGTH]
    cmp     x0, x1
    bge     endAdditionLoop

    // ulSum = ulCarry
    ldr     x0, [sp, ULCARRY]
    str     x0, [sp, ULSUM]

    // ulCarry = 0
    str     xzr, [sp, ULCARRY] 
    
    // ulSum += oAddend1->aulDigits[lIndex]
    ldr     x0, [sp, ULSUM]
    ldr     x1, [sp, OADDEND1]
    add     x1, x1, AULDIGITS
    ldr     x2, [sp, LINDEX]
    ldr     x1, [x1, x2, lsl 3]
    add     x2, x0, x1
    str     x2, [sp, ULSUM]

    // if (ulSum >= oAddend1->aulDigits[lIndex]) goto endIfStatement3
    // Check for overflow. 
    ldr     x0, [sp, ULSUM]
    ldr     x1, [sp, OADDEND1]
    add     x1, x1, AULDIGITS
    ldr     x2, [sp, LINDEX]
    ldr     x1, [x1, x2, lsl 3]
    cmp     x0, x1
    bhs     endIfStatement3     

    // ulCarry = 1
    mov     x0, 1
    str     x0, [sp, ULCARRY]

endIfStatement3:
    // ulSum += oAddend2->aulDigits[lIndex]
    ldr     x0, [sp, ULSUM]
    ldr     x1, [sp, OADDEND2]
    add     x1, x1, AULDIGITS
    ldr     x2, [sp, LINDEX]
    ldr     x1, [x1, x2, lsl 3]
    add     x2, x0, x1
    str     x2, [sp, ULSUM]

    // if (ulSum >= oAddend2->aulDigits[lIndex]) goto endIfStatement4
    // Check for overflow. 
    ldr     x0, [sp, ULSUM]
    ldr     x1, [sp, OADDEND2]
    add     x1, x1, AULDIGITS
    ldr     x2, [sp, LINDEX]
    ldr     x1, [x1, x2, lsl 3]
    cmp     x0, x1
    bhs     endIfStatement4     
    
    // ulCarry = 1
    mov     x0, 1
    str     x0, [sp, ULCARRY]

endIfStatement4:
    // oSum->aulDigits[lIndex] = ulSum
    ldr     x0, [sp, OSUM]
    add     x0, x0, AULDIGITS
    ldr     x1, [sp, LINDEX]
    ldr     x2, [sp, ULSUM]
    str     x2, [x0, x1, lsl 3]

    // lIndex++
    ldr     x0, [sp, LINDEX]
    add     x0, x0, 1
    str     x0, [sp, LINDEX]

    // goto additionLoop
    b       additionLoop

endAdditionLoop:
   // Check for a carry out of the last "column" of the addition. 
   // if (ulCarry != 1) goto endIfStatement5
   ldr      x0, [sp, ULCARRY]
   cmp      x0, 1
   bne      endIfStatement5

   // if (lSumLength != MAX_DIGITS) goto else5
   ldr      x0, [sp, LSUMLENGTH]
   mov      x1, MAX_DIGITS
   cmp      x0, x1
   bne      else5

    // Epilog and return FALSE
    mov     x0, FALSE
    ldr     x30, [sp]
    add     sp, sp, BIGINT_ADD_STACK_BYTECOUNT
    ret

else5:
    // oSum->aulDigits[lSumLength] = 1
    mov     x0, 1
    ldr     x1, [sp, OSUM]
    add     x1, x1, AULDIGITS
    ldr     x2, [sp, LSUMLENGTH]
    str     x0, [x1, x2, lsl 3]

    // lSumLength++
    ldr     x0, [sp, LSUMLENGTH]
    add     x0, x0, 1
    str     x0, [sp, LSUMLENGTH]

endIfStatement5:
    // Set the length of the sum. 
    // oSum->lLength = lSumLength
    ldr     x0, [sp, OSUM]
    ldr     x1, [sp, LSUMLENGTH]
    str     x1, [x0, LLENGTH]

    // Epilog and return TRUE
    mov     x0, TRUE
    ldr     x30, [sp]
    add     sp, sp, BIGINT_ADD_STACK_BYTECOUNT
    ret
    
    .size   BigInt_add, (. - BigInt_add)
