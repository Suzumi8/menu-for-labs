#pragma once

#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>
#include "alg1.h"

#define MAX_CODE_LENGTH 10000

bool is_start_name_char(char c){
    return (isalpha(c) || c == '_');
}
bool is_name_char(char c) {
    return (isalnum(c) || c == '_');
}

void highlight_function_head(const char *input_code) {
    char output_code[MAX_CODE_LENGTH] = "";
    int index = 0; int start_index = 0;
    char state = 'S'; // S - START, T - TYPE, F - FUNCTION, A - ARGUMENTS, E - END, C - SINGLE_LINE_COMMENT, M - MULTI_LINE_COMMENT, L - STRING_LITERAL, H - CHAR_LITERAL, P - SPASE
    int deep = 0;

    while (input_code[index] != '\0') {
        char c = input_code[index];
        switch(state){
            case 'S':
                if (c == '{'){
                    deep++;
                }else if (c == '}'){
                    deep--;
                }

                if (c == '#'){
                    state = '#';
                    strncat(output_code, &c, 1);
                }
                else if(c == '/' && input_code[index+1] == '/'){
                    state = 'C';
                    strncat(output_code, &input_code[index], 2);
                    index++;
                }else if(c == '/' && input_code[index+1] == '*'){
                    state = 'M';
                    strncat(output_code, &input_code[index], 2);
                    index++;
                }else if (c == '"'){
                    state = 'L';
                    strncat(output_code, &c, 1);
                }else if (c == '\''){
                    state = 'H';
                    strncat(output_code, &c, 1);
                }else if(deep == 0 && is_start_name_char(c)){
                    state = 'T';
                    start_index = index;
                }else{
                    strncat(output_code, &c, 1);
                } 
                break;

            case '#':
                if (c == '\n'){
                    state = 'S';
                }
                strncat(output_code, &c, 1);
                break;
                
            case 'C':
                if (c == '\n'){
                    state = 'S';
                }
                strncat(output_code, &c, 1);
                break;
                
            case 'M':
                if(c == '*' && input_code[index+1] == '/'){
                    state = 'S';
                    strncat(output_code, &input_code[index], 2);
                }else {
                strncat(output_code, &c, 1);
                }
                break;

            case 'L':
                if (c == '\\'){
                    strncat(output_code, &input_code[index], 2);
                    index++;
                }else{
                    if (c == '"'){
                        state = 'S';
                    }
                    strncat(output_code, &c, 1);
                }
                break;

            case 'H':
                if (c == '\\'){
                    strncat(output_code, &input_code[index], 2);
                    index++;
                }else{
                    if (c == '\''){
                        state = 'S';
                    }
                    strncat(output_code, &c, 1);
                }
                break;
                
            case 'T':
                if (isspace(c)){
                    state = 'P';
                }else if(!is_name_char(c)){
                    strncat(output_code, &input_code[start_index], index - start_index + 1);
                    start_index = 0;
                    state = 'S';
                }
                break;
            
            case 'P':
                if (is_start_name_char(c)){
                    state = 'F';
                }else if (!isspace(c)){
                    strncat(output_code, &input_code[start_index], index - start_index + 1);
                    start_index = 0;
                    state = 'S';
                }
                break;

            case 'F':
                if (c == '('){
                    state = 'A';
                }else if (!(is_name_char(c) || isspace(c))){
                    strncat(output_code, &input_code[start_index], index - start_index + 1);
                    start_index = 0;
                    state = 'S';
                }
                break;
            
            case 'A':
                if (c == ')'){
                    strcat(output_code,"\033[93m");
                    strncat(output_code, &input_code[start_index], index - start_index + 1);
                    strcat(output_code, "\033[0m");
                    start_index = 0;
                    state = 'S';
                }
                break;
        }
        index++;
    }

    printf("%s\n", output_code);
}

int run_alg1( char* filename) {

    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    char input_code[MAX_CODE_LENGTH];
    size_t read_size = fread(input_code, sizeof(char), MAX_CODE_LENGTH - 1, file);
    input_code[read_size] = '\0'; 

    fclose(file);

    highlight_function_head(input_code);
    return 0;
}
