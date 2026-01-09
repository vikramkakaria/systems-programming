/*-------------------------------------------------------------------*/
/* strp.c                                                            */
/* Author: Vikram Kakaria                                            */
/*-------------------------------------------------------------------*/

#include "str.h"
#include <stddef.h>
#include <stdio.h>
#include <assert.h>

/* This function returns the length of the string (number of characters
not including the null character). */
size_t Str_getLength(const char *str){
    const char *start;

    assert(str!=NULL);

    /* Want to initialize start pointer to memory address of
    starting location of str string. */
    start = str;

    /* The '\0' (NULL) character  terminates a string. 
    Want to follow through the rest of the string. */
    while(*str!='\0'){
        str+=1;
    }

    /* Subtract starting point from ending point to get length. */
    return (size_t)(str-start);
}

/* This function copies the string pointed to by start to the string
pointed to by dest. Then, the function returns the pointer to the copy
string dest. */
char *Str_copy(char *dest, const char *start){
    char *copy;

    assert(dest!=NULL);
    assert(start!=NULL);

    /* Want to initialize copy pointer to memory address of 
    beginning of dest string. */
    copy = dest;

    /* Follow through entire string to copy each character. */
    while(*start!='\0'){
        *dest = *start;
        start+=1;
        dest+=1;
    }

    /* Terminate string with a NULL character to complete copying. */
    *dest ='\0';

    return copy;
}

/* This function adds the string pointed to by add to the end of the
string pointed to by init. Then, the function returns the pointer to
the final/end string init. */
char *Str_concat(char *init, const char *add){
    char *final;

    /* Want length of init. */
    size_t length = Str_getLength(init);

    /* Declare variable loc to iterate through init. */
    size_t loc;

    assert(init!=NULL);
    assert(add!=NULL);

    /* Want to initialize final pointer to memory address of 
    beginning of the concatenated init string. */
    final = init;

    /* First want to reach end of init. */
    for(loc=0; loc<length; loc++){
        init+=1;
    }

    while(*add!='\0'){
        *init = *add;
        add+=1;
        init+=1;
    }

    /* Terminate string with a NULL character. */
    *init='\0';

    return final;
}

/* This function examines two strings and returns whether or not the
string pointed to by str1 is greater than, equal to, or less than the
string pointed to by str2. An integer value of 1 is returned if the
string pointed to by str1 is greater than the string pointed to by
str2, value of 0 is returned if they are equal, and value of -1 is
returned if the string pointed to by str2 is greater than the string
pointed to by str1. */
int Str_compare(const char *str1, const char *str2){
    assert(str1!=NULL);
    assert(str2!=NULL);

    /* Want to keep going until a character that is not the same
    between the two strings is reached. */
    while((*str1!='\0')&&(*str1==*str2)){
        str1+=1;
        str2+=1;
    }

    /* Once a disparity is reached, test to return -1 or 1. */
    if(*str1>*str2){
        return 1;
    }
    else if(*str1<*str2){
        return -1;
    }

    return 0;
}

/* This function searches the string pointed to by str for the string
pointed to by sub (to see whether the latter  is contained in the 
former). Then, the function returns the pointer to the beginning of the
substring's first occurrence in the string pointed to by str, or, if
the substring is not present, the function returns NULL. */
char *Str_search(const char *str, const char *sub){
    /* Create pointers to track the location within each string. */
    const char *pos1=str;
    const char *pos2=sub;
    
    assert(str!=NULL);
    assert(sub!=NULL);

    /* If substring has no non-null characters, return original 
       string, as it contains the \0 character. */
    if(*sub=='\0'){
        return (char*)str;
    }

    /* Want to initiate the string reading. */
    while(*pos1!='\0'){
        str=pos1;
        pos2=sub;

        /* Continue reading while characters are equal and non-null. */
        while(*str!='\0' && *pos2!='\0' && *str==*pos2){
            str+=1;
            pos2+=1;
        }
        
        /* Need to examine 3 cases, which are described below. 
        Note: Need to check substring termination first, since 
        it is possible for both the substring and the original 
        string to end at the same position. */

        /* Case 1: End of substring is reached, so the original string 
           does in fact contain the substring. Thus, a pointer to the 
           beginning of the substring is returned. */
        if(*pos2=='\0'){
            return (char*)pos1;
        }

        /* Case 2: End of original string is reached. This means that 
           no substring exists, as the end of the supposed substring 
           had not been reached, so NULL is returned. */
        else if(*str=='\0'){
            return NULL;
        }

        /* Case 3: The substring was not found, but characters still 
           remain, so keep searching. */
        pos1+=1;
    }

    return NULL;
}
