#include <string.h>
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>

typedef struct{
    char ** str;
    unsigned short len;
} SPLITRES;

SPLITRES split(char * str);
void wordSort(char **, unsigned short);
char * compare(char * str1, char * str2);
void swapWords(char **, unsigned short, unsigned short);
void printStr(char **);

int main(){
    char text[100];
    puts("Enter the string:");
    fgets(text, sizeof(text), stdin);
    SPLITRES list = split(text);
    wordSort(list.str, list.len);
    puts("Words sorted in alphabetical order: ");
    for(int i = 0; i < list.len; i++){
        printf("%s ", list.str[i]);
    }
    printf("\nTotal number of words: %hd\n", list.len);
    return 0;
}

SPLITRES split(char * str){
    short len = 0;
    SPLITRES res;
    char ** resstr = malloc(0);
    char * word = strtok(str, " \n");
    do{
        resstr = realloc(resstr, ++len * sizeof(char *));
        resstr[len-1] = word;
        word = strtok(NULL, " \n");
    }while(word != NULL);

    res.len = len;
    res.str = resstr;
    return res;
}

void swapWords(char ** list, unsigned short s1, unsigned short s2){
    char * temp = list[s1];
    list[s1] = list[s2];
    list[s2] = temp;
}

char * compare(char * str1, char * str2){
    if(strlen(str1) < strlen(str2)){
        char * temp = str1;
        str1 = str2;
        str2 = temp;
    }

    for(int i = 0; i < strlen(str2); i++){
        if(tolower(str1[i]) < tolower(str2[i])) return str1;
        else if(tolower(str1[i]) > tolower(str2[i])) return str2;
    }
    return str2;
}

void wordSort(char ** list, unsigned short len){
    for(int i = 0; i < len; i++){
        for(int k = 1; k < len - i; k++)
            swapWords(list, k-1, compare(list[k-1], list[k]) == list[k-1]? k-1: k);
    }
}