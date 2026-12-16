#include <stdio.h>
#include <windows.h>
#include <string.h>
#include <ctype.h>
extern "C" char* gets(char* str);

int main() {
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    char s[256];
    char digits_str[256] = "";
    char letters_str[256] = "";
    char mixed_str[256] = "";
    char result[256] = "";

    printf("Введите строку:\n");

    gets(s); 

    int len = strlen(s);
    if (len > 0 && s[len - 1] == '.') 
    {
        s[len - 1] = '\0';
    }

    char *word = strtok(s, " ");

    while (word != NULL) {
        int has_digit = 0;
        int has_letter = 0;

        for (int i = 0; word[i] != '\0'; i++) 
        {
            if (isdigit(word[i])) 
            {
                has_digit = 1;
            } 
            else if (isalpha(word[i])) 
            {
                has_letter = 1;
            } 
        }

        if (has_digit && !has_letter) 
        {
            strcat(digits_str, word);
            strcat(digits_str, " ");
        } 
        else if (!has_digit && has_letter) 
        {
            strcat(letters_str, word);
            strcat(letters_str, " ");
        } 
        else 
        {
            strcat(mixed_str, word);
            strcat(mixed_str, " ");
        }


        word = strtok(NULL, " ");
    }

   
    strcpy(result, digits_str); 
    strcat(result, letters_str);
    strcat(result, mixed_str); 

    len = strlen(result);
    if (len > 0 && result[len - 1] == ' ') 
    {
        result[len - 1] = '.';
    } 
    else 
    {
        strcat(result, ".");
    }

    printf("\nПреобразованная строка:\n%s\n", result);

    return 0;
}
