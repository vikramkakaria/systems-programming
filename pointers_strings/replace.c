/*-------------------------------------------------------------------*/
/* replace.c                                                         */
/* Author: Vikram Kakaria                                            */
/*-------------------------------------------------------------------*/

#include "str.h"
#include <stdio.h>
#include <assert.h>
#include <stdlib.h>

/*-------------------------------------------------------------------*/

/* If pcFrom is the empty string, then write string pcLine to stdout
   and return 0.  Otherwise write string pcLine to stdout with each
   distinct occurrence of string pcFrom replaced with string pcTo,
   and return a count of how many replacements were made.  Make no
   assumptions about the maximum number of replacements or the
   maximum number of characters in strings pcLine, pcFrom, or pcTo. */

static size_t replaceAndWrite(const char *pcLine,
                              const char *pcFrom, const char *pcTo)
{
   /* Create a pointer to track potential substring. */
   char *pcSub;
   size_t replacements = 0;

   assert(pcLine!=NULL);
   assert(pcFrom!=NULL);
   assert(pcTo!=NULL);

   if(*pcFrom=='\0'){
      printf(pcLine);
      return 0;
   }

   /* Set the potential substring pointer equal to the substring 
      pointer if found. */
   pcSub = Str_search(pcLine, pcFrom);

   /* Start going through string pcLine to test for substring 
      occurrences of pcFrom. Then, replace these with pcTo. */
   while(pcSub!=NULL){
      /* The memory address of the first instance of the substring has 
         not yet been reached, so continue printing through the 
         string. */
      while(pcLine != pcSub){
         /* Use putchar method to print each individual character to 
            standard output, and continue to next character of string 
            pointed to by pcLine. */
         putchar(*pcLine);
         pcLine+=1;
      }
      /* Increment the number of replacements by 1, and print the 
         replaced string, which is pointed to by pcTo. */
      replacements+=1;
      printf(pcTo);

      /* Want to go to memory address immediately after end of current 
         occurrence of substring, so add length of string pointed to 
         by pcFrom. */
      pcLine+=Str_getLength(pcFrom);

      /* Reset pcSub to memory location of next occurrence of 
         substring. */
      pcSub = Str_search(pcLine, pcFrom);
   }
   /* Now, all replacements are complete, so finish printing the 
      remainder of the string pointed to by pcLine, as this is free of 
      pcFrom substrings. */
   printf(pcLine);

   return replacements;
}

/*-------------------------------------------------------------------*/

/* If argc is unequal to 3, then write an error message to stderr and
   return EXIT_FAILURE.  Otherwise...
   If argv[1] is the empty string, then write each line of stdin to
   stdout, write a message to stderr indicating that 0 replacements
   were made, and return 0.  Otherwise...
   Write each line of stdin to stdout with each distinct occurrence of
   argv[1] replaced with argv[2], write a message to stderr indicating
   how many replacements were made, and return 0.
   Assume that no line of stdin consists of more than MAX_LINE_SIZE-1
   characters. */

int main(int argc, char *argv[])
{
   enum {MAX_LINE_SIZE = 4096};
   enum {PROPER_ARG_COUNT = 3};

   char acLine[MAX_LINE_SIZE];
   char *pcFrom;
   char *pcTo;
   size_t uReplaceCount = 0;

   if (argc != PROPER_ARG_COUNT)
   {
      fprintf(stderr, "usage: %s fromstring tostring\n", argv[0]);
      return EXIT_FAILURE;
   }

   pcFrom = argv[1];
   pcTo = argv[2];

   while (fgets(acLine, MAX_LINE_SIZE, stdin) != NULL){
      /* Increment number of replacements by each function call until
      null is reached. */
      uReplaceCount+= replaceAndWrite(acLine, pcFrom, pcTo);
   }

   fprintf(stderr, "%lu replacements\n", (unsigned long)uReplaceCount);
   return 0;
}
