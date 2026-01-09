/*-------------------------------------------------------------------*/
/* stra.c                                                            */
/* Author: Vikram Kakaria                                            */
/*-------------------------------------------------------------------*/

#include "str.h"
#include <stddef.h>
#include <stdio.h>
#include <assert.h>

/* This function returns the length of the string (number of characters
not including the null character). */
size_t Str_getLength(const char str[]){
    size_t length=0;

    assert(str!=NULL);

    /* The '\0' (NULL) character  terminates a string. */
    while(str[length]!='\0'){
        length+=1;
    }

    return length;
}

/* This function copies the string pointed to by start to the string
pointed to by dest. Then, the function returns the pointer to the copy
string dest. */
char *Str_copy(char dest[], const char start[]){
    size_t position = 0;

    assert(dest!=NULL);
    assert(start!=NULL);

    while(start[position]!='\0'){
        dest[position]=start[position];
        position+=1;
    }

    /* Terminate string with a NULL character. */
    dest[position]='\0';

    return dest;
}

/* This function adds the string pointed to by add to the end of the
string pointed to by init. Then, the function returns the pointer to
the final/end string init. */
char *Str_concat(char init[], const char add[]){
    /* First want to reach end of init. */
    size_t initLength=Str_getLength(init);

    size_t position = 0;

    assert(init!=NULL);
    assert(add!=NULL);
    
    while(add[position]!='\0'){
        init[initLength+position]=add[position];
        position+=1;
    }

    /* Terminate string with a NULL character. */
    init[initLength+position]='\0';

    return init;
}

/* This function examines two strings and returns whether or not the
string pointed to by str1 is greater than, equal to, or less than the
string pointed to by str2. An integer value of 1 is returned if the
string pointed to by str1 is greater than the string pointed to by
str2, value of 0 is returned if they are equal, and value of -1 is
returned if the string pointed to by str2 is greater than the string
pointed to by str1. */
int Str_compare(const char str1[], const char str2[]){
    size_t position = 0;

    assert(str1!=NULL);
    assert(str2!=NULL);

    /* Want to keep going until a character that is not the same
    between the two strings is reached. */
    while((str1[position]!='\0')&&(str1[position]==str2[position])){
        position+=1;
    }

    /* Once a disparity is reached, test to return -1 or 1. */
    if(str1[position]>str2[position]){
        return 1;
    }
    else if(str1[position]<str2[position]){
        return -1;
    }

    return 0;
}

/* This function searches the string pointed to by str for the string
pointed to by sub (to see whether the latter  is contained in the 
former). Then, the function returns the pointer to the beginning of the
substring's first occurrence in the string pointed to by str, or, if
the substring is not present, the function returns NULL. */
char *Str_search(const char str[], const char sub[]){
    /* Create new variables to track the location within each 
       string. */
    size_t pos1=0;
    size_t pos2=0;

    /* Create a starting position variable. */
    size_t position = 0;
    
    assert(str!=NULL);
    assert(sub!=NULL);

    /* If substring has no non-null characters, return original 
       string, as it contains the \0 character. */
    if(sub[0]=='\0'){
        return (char*)str;
    }

    /* Want to initiate the string reading. */
    while(str[position]!='\0'){
        pos1=position;
        pos2=0;

        /* Continue reading while characters are equal and non-null. */
        while(str[pos1]!='\0' && sub[pos2]!='\0' &&
              str[pos1]==sub[pos2]){
            pos1+=1;
            pos2+=1;
        }
        
        /* Need to examine 3 cases, which are described below. 
        Note: Need to check substring termination first, since it is 
        possible for both the substring and the original string to end 
        at the same position. */

        /* Case 1: End of substring is reached, so the original string 
           does in fact contain the substring. Thus, a pointer to the 
           beginning of the substring is returned. */
        if(sub[pos2]=='\0'){
            return (char*)&str[position];
        }

        /* Case 2: End of original string is reached. This means that 
           no substring exists, as the end of the supposed substring 
           had not been reached, so NULL is returned. */
        else if(str[pos1]=='\0'){
            return NULL;
        }

        /* Case 3: The substring was not found, but characters still 
           remain, so keep searching. */
        position+=1;
    }

    return NULL;
}
