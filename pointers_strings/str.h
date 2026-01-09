/*-------------------------------------------------------------------*/
/* stra.c                                                            */
/* Author: Vikram Kakaria                                            */
/*-------------------------------------------------------------------*/

#ifndef STR_H
#define STR_H
#include <stddef.h>

/* This function returns the length of the string (number of characters
not including the null character). */
size_t Str_getLength(const char *str);

/* This function copies the string pointed to by start to the string
pointed to by dest. Then, the function returns the pointer to the copy
string dest. */
char *Str_copy(char *dest, const char *start);

/* This function adds the string pointed to by add to the end of the
string pointed to by init. Then, the function returns the pointer to
the final/end string init. */
char *Str_concat(char *init, const char *add);

/* This function examines two strings and returns whether or not the
string pointed to by str1 is greater than, equal to, or less than the
string pointed to by str2. An integer value of 1 is returned if the
string pointed to by str1 is greater than the string pointed to by
str2, value of 0 is returned if they are equal, and value of -1 is
returned if the string pointed to by str2 is greater than the string
pointed to by str1. */
int Str_compare(const char *str1, const char *str2);

/* This function searches the string pointed to by str for the string
pointed to by sub (to see whether the latter  is contained in the 
former). Then, the function returns the pointer to the beginning of the
substring's first occurrence in the string pointed to by str, or, if
the substring is not present, the function returns NULL. */
char *Str_search(const char *str, const char *sub);

#endif
