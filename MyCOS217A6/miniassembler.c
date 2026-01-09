/*--------------------------------------------------------------------*/
/* miniassembler.c                                                    */
/* Author: Bob Dondero, Donna Gabai                                   */
/* Modified by: Vikram Kakaria and Saurish Srivastava '27 (new function
code) */
/*--------------------------------------------------------------------*/

#include "miniassembler.h"
#include <assert.h>
#include <stddef.h>

/*--------------------------------------------------------------------*/
/* Modify *puiDest in place,
   setting uiNumBits starting at uiDestStartBit (where 0 indicates
   the least significant bit) with bits taken from uiSrc,
   starting at uiSrcStartBit.
   uiSrcStartBit indicates the rightmost bit in the field.
   setField sets the appropriate bits in *puiDest to 1.
   setField never unsets any bits in *puiDest.                        */
static void setField(unsigned int uiSrc, unsigned int uiSrcStartBit,
                     unsigned int *puiDest, unsigned int uiDestStartBit,
                     unsigned int uiNumBits)
{
   /* all the declarations */
   unsigned int modifiedSrc;
   unsigned int bitsTaken;
   unsigned int shiftedDest;
   unsigned int x;
   unsigned int i;

   assert(puiDest != NULL);

   /* Start uiSrc at the start bit */
   modifiedSrc = uiSrc >> uiSrcStartBit;

   /* Initialize bitsTaken to 0 */
   bitsTaken = 0;

   /* Iterate through all indices */
   for (i = 0; i < uiNumBits; i++)
   {
      /* Do & 1 trick to get rightmost bit
      (declare new variable inside loop to do so, it's easier) */
      x = modifiedSrc & 1u;

      /* Put new bit into bitsTaken's specific bit location i */
      bitsTaken = bitsTaken | (x << i);

      /* Shift by 1 to continue process*/
      modifiedSrc = modifiedSrc >> 1;
   }

   /* Set all final bits in *puiDest, with appropriate ones being 1,
   with rest being 0. OR is appropriate, since x|0 = x (unchanged) */
   shiftedDest = bitsTaken << uiDestStartBit;
   *puiDest = *puiDest | shiftedDest;
}

/*--------------------------------------------------------------------*/

unsigned int MiniAssembler_mov(unsigned int uiReg, int iImmed)
{
   unsigned int uiInstr;
   unsigned int uiImmed;

   /* Base Instruction Code
   Binary: 0 10 100101 00 0000000000000000 00000
   Grouped: 0101 0010 1000 0000 0000 0000 0000 0000 base 2
   Hex: 0x52000000 */

   uiInstr = 0x52800000;

   /* 16-bit immediate value to be inserted in instruction */
   uiImmed = (unsigned int)(iImmed);

   /* register to be inserted in instruction */
   setField(uiReg, 0, &uiInstr, 0, 5);

   /* calling setField function to insert 16-bit immediate value */
   setField(uiImmed, 0, &uiInstr, 5, 16);

   return uiInstr;
}

/*--------------------------------------------------------------------*/

unsigned int MiniAssembler_adr(unsigned int uiReg, unsigned long ulAddr,
                               unsigned long ulAddrOfThisInstr)
{
   unsigned int uiInstr;
   unsigned int uiDisp;

   /* Base Instruction Code */
   uiInstr = 0x10000000;

   /* register to be inserted in instruction */
   setField(uiReg, 0, &uiInstr, 0, 5);

   /* displacement to be split into immlo and immhi and inserted */
   uiDisp = (unsigned int)(ulAddr - ulAddrOfThisInstr);

   setField(uiDisp, 0, &uiInstr, 29, 2);
   setField(uiDisp, 2, &uiInstr, 5, 19);

   return uiInstr;
}

/*--------------------------------------------------------------------*/

unsigned int MiniAssembler_strb(unsigned int uiFromReg,
                                unsigned int uiToReg)
{
   /* No need for additional unsigned integers */
   unsigned int uiInstr;

   /* Base Instruction Code
   Binary: 00 111 0 01 00 000000000000 00000 00000
   Grouped: 0011 1001 0000 0000 0000 0000 0000 0000 base 2
   Hex: 0x39000000 */

   uiInstr = 0x39000000;

   /* reading from this register for writing to memory */
   setField(uiFromReg, 0, &uiInstr, 0, 5);

   /* memory address that is being written to */
   setField(uiToReg, 0, &uiInstr, 5, 5);

   return uiInstr;
}

/*--------------------------------------------------------------------*/

unsigned int MiniAssembler_b(unsigned long ulAddr,
                             unsigned long ulAddrOfThisInstr)
{
   /* Similar in structure to MiniAssembler_adr function code */
   unsigned int uiInstr;
   unsigned int uiDisp;

   /* Base Instruction Code
   Binary: 0 00101 00000000000000000000000000
   Grouped: 0001 0100 0000 0000 0000 0000 0000 0000 base 2
   Hex: 0x14000000 */

   uiInstr = 0x14000000;

   /* displacement to be used for imm26 */
   uiDisp = (unsigned int)(ulAddr - ulAddrOfThisInstr);

   setField(uiDisp, 2, &uiInstr, 0, 26);

   return uiInstr;
}

/*--------------------------------------------------------------------*/
/*       adding this for the challenge to be able to do the A+        */
/*--------------------------------------------------------------------*/

/* Assemble a "bl address" instruction address
   addrOfThisInstr is the address of the "bl" instruction itself
   Return the 32-bit instruction */

unsigned int MiniAssembler_bl(unsigned long ulAddr,
                              unsigned long ulAddrOfThisInstr)
{
   unsigned int uiInstr;
   unsigned long ulDisp;
   unsigned int uiImm26;

   /* Base Instruction Code BL label */
   uiInstr = 0x94000000;

   /* Displacement in bytes */
   ulDisp = ulAddr - ulAddrOfThisInstr;

   /* imm26 (field at bits 0-25) */
   uiImm26 = (unsigned int)(ulDisp >> 2);

   /* Use setField to place the 26-bit immediate value.
      uiImm26 (at 0) -> uiInstr (at 0) */
   setField(uiImm26, 0, &uiInstr, 0, 26);

   return uiInstr;
}
