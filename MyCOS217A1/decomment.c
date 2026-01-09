#include <stdlib.h>
#include <stdio.h>

/* Declaring the values representing all states present in the DFA */
enum Statetype {START, SLASH, STAR, COMMENT, STRING, CHAR,
   ESCAPE_STRING, ESCAPE_CHAR};

/* Declaring all state handler functions before any functions */
enum Statetype handleStartState(int c);
enum Statetype handleSlashState(int c);
enum Statetype handleCommentState(int c);
enum Statetype handleStarState(int c);
enum Statetype handleStringState(int c);
enum Statetype handleCharState(int c);
enum Statetype handleEscapeStringState(int c);
enum Statetype handleEscapeCharState(int c);

/* Main function runs through every character in the file, calling
handler functions as appropriate.  */
int main(void){
   int c;
   int line=1;
   int commentLine=0;
   enum Statetype state = START;

   /* Goes until the end of the file */
   while((c=getchar()) !=EOF){
      /* Calls the appropriate state handler function for each state */
      switch(state){
         case START:
            state = handleStartState(c);
            break;
         case SLASH:
            state = handleSlashState(c);
            /* Assigns commenting line to the current line */
            if(state==COMMENT){
               commentLine=line;
            }
            break;
         case COMMENT:
            state = handleCommentState(c);
            break;
         case STAR:
            state = handleStarState(c);
            break;
         case STRING:
            state = handleStringState(c);
            break;
         case CHAR:
            state = handleCharState(c);
            break;
         case ESCAPE_STRING:
            state = handleEscapeStringState(c);
            break;
         case ESCAPE_CHAR:
            state = handleEscapeCharState(c);
            break;
      }
      
      /* Keep track of new lines */
      if(c=='\n'){
         line++;
      }
   }

   /* If file ends in a / character, then write it to the output */
   if(state==SLASH){
      putchar('/');
   }
      
   /* Writes to standard error if comment is unterminated */
   else if(state==COMMENT || state==STAR){
      fprintf(stderr, "Error: line %d: unterminated comment\n",
              commentLine);
      exit(EXIT_FAILURE);
   }
   
   return 0;
}

/* All handler state functions return a state value among the values
   given at the beginning of the program */

/* Handles the starting state and redirects to any subsequent states
   if appropriate (based on the input character) */
enum Statetype handleStartState(int c){
   enum Statetype state;
   
   if(c=='/'){
      state=SLASH;
   }
   else if(c=='"'){
      putchar(c);
      state=STRING;
   }
   else if(c=='\''){
      putchar(c);
      state=CHAR;
   }
   else{
      putchar(c);
      state=START;
   }
   return state;
}

/* Handles the state in which a slash character is present
   and returns the next state value based on the character c */
enum Statetype handleSlashState(int c){
   enum Statetype state;

   if(c=='*'){
      putchar(' ');
      state=COMMENT;
   }
   else{
      putchar('/');
      
      if(c=='/'){
         state=SLASH;
      }
      else if(c=='"'){
         putchar(c);
         state=STRING;
      }
      else if(c=='\''){
         putchar(c);
         state=CHAR;
      }
      else{
         putchar(c);
         state=START;
      }
   }
   return state;
}

/* Handles the comment state and either remains in or moves to the
   next DFA state based on character c */
enum Statetype handleCommentState(int c){
   enum Statetype state;

   if(c=='\n'){
      putchar('\n');
      state=COMMENT;
   }
   else if(c=='*'){
      state=STAR;
   }
   else{
      state=COMMENT;
   }
   return state;
}

/* Handles the state in which a * character has been read, resulting
in a case in which a comment could continue or end, or the current
DFA state could be repeated */
enum Statetype handleStarState(int c){
   enum Statetype state;

   if(c=='/'){
      state=START;
   }
   else if(c=='\n'){
      putchar(c);
      state=COMMENT;
   }
   else if(c=='*'){
      state=STAR;
   }
   else{
      state=COMMENT;
   }
   return state;
}

/* Handles the state in which a " character has been entered,
indicating the beginning of a string; the next DFA state is 
determined based on the value of the current character c */
enum Statetype handleStringState(int c){
   enum Statetype state;

   if(c=='"'){
      putchar(c);
      state=START;
   }
   else if(c=='\\'){
      putchar(c);
      state=ESCAPE_STRING;
   }
   else{
      putchar(c);
      state=STRING;
   }
   return state;
}

/* Handles the state in which a ' character has been entered,
indicating the beginning of a char literal; the next DFA state is
determined based on the value of the current character c */
enum Statetype handleCharState(int c){
   enum Statetype state;

   if(c=='\''){
      putchar(c);
      state=START;
   }
   else if(c=='\\'){
      putchar(c);
      state=ESCAPE_CHAR;
   }
   else{
      putchar(c);
      state=CHAR;
   }
   return state;
}

/* Handles an escape sequence state, in which the backslash (\) has
   been entered within a string */
enum Statetype handleEscapeStringState(int c){
   putchar(c);
   return STRING;
}

/* Handles an escape sequence state, in which the backslash (\) has
   been entered within a char literal */
enum Statetype handleEscapeCharState(int c){
   putchar(c);
   return CHAR;
}
