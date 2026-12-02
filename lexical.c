/*
Name: Swathi Ajay Kumar
Date:31/08/2026 
Project: Lexical Analyzer
Description : This project is a simple lexical analyzer designed to examine a C source program and identify different types of tokens. It reads the code from input.txt and checks for common lexical and bracket-related errors. The program recognizes different number formats and ensures that variable names and brackets are used correctly.
              The program validates:
                1.Variable names should not start with a number.
                2.Binary number format.
                3.Octal number format.
                4.Hexadecimal number format.
                5.Decimal number format.
                6.Matching of curly braces { }.
                7.Matching of parentheses ( ).
                8.Matching of square brackets [ ].
*/

#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define WORD_SIZE 100

//Check whether the given word is a C keyword
int checkKeyword(char word[])
{
    //List of keywords
    char keywords[][15] =
    {
        "auto", "break", "case", "char", "const","continue", "default", "do", "double", "else","float", "for", "if", "int", "long",
        "return", "short", "signed", "sizeof", "static","struct", "switch", "typedef", "unsigned","void", "while"
    };
    int i;
    //Find the total number of keywords
    int size = sizeof(keywords) / sizeof(keywords[0]);
    //compare the given word with each keyword
    for(i = 0; i < size; i++)
    {
        //check if the word matches the current keyword
        if(strcmp(word, keywords[i]) == 0)
        {
            return 1;//word is a keyword
        }
    }
    return 0;//word is not a keyword
}
// Check whether the given number is a valid binary number
int checkBinary(char number[])
{
    int position;
    // Check whether the number starts with 0b or 0B
    if(number[0] != '0' ||(number[1] != 'b' && number[1] != 'B'))
    {
        return 0;    // Invalid binary number
    }
    // Check if at least one digit is present
    if(number[2] == '\0')
    {
        return 0;    // No binary digits found
    }
    // Check each digit after 0b or 0B
    for(position = 2; number[position] != '\0'; position++)
    {
        // Only 0 and 1 are allowed
        if(number[position] != '0' && number[position] != '1')
        {
            return 0;    // Invalid binary number
        }
    }
    return 1;    // Valid binary number
}
//Check whether the given number is a valid hexadecimal number.
int checkHexadecimal(char number[])
{
    int position;
    //check whether the number starts with 0x or 0X
    if(number[0] != '0' || (number[1] != 'x' && number[1] != 'X'))
    {
        return 0;//Invalid hexadecimal number
    }
    //Check if at least one hexadecimal digit is present
    if(number[2] == '\0')
    {
        return 0;//No digits found
    }
    //check each character after 0x or 0X
    for(position = 2; number[position] != '\0'; position++)
    {
        //Check if the character is a valid hexadecimal digit
        if(!isxdigit(number[position]))
        {
            return 0;//Invalid hexadecimal number
        }
    }
    return 1;//Valid hexadecimal
}
// Check whether the given number is a valid octal number.
int checkOctal(char number[])
{
    int position;
    // Check whether the number starts with 0
    if(number[0] != '0')
    {
        return 0;    // Invalid octal number
    }
    // Check each digit after the first 0
    for(position = 1; number[position] != '\0'; position++)
    {
        // Check if the digit is between 0 and 7
        if(number[position] < '0' || number[position] > '7')
        {
            return 0;    // Invalid octal number
        }
    }
    return 1;    // Valid octal number
}
//Check whether the given number contains only decimal digits.
int checkDecimal(char number[])
{
    int position;
    // Check each character in the number
    for(position = 0; number[position] != '\0'; position++)
    {
        // Check whether the character is a decimal digit
        if(!isdigit(number[position]))
        {
            return 0;    // Invalid decimal number
        }
    }
    return 1;    // Valid decimal number
}


int main()
{
    FILE *sourceFile;
    char currentChar;
    char token[WORD_SIZE];
    int position;
    int lineNumber = 1;
    //Keep track of the opening curly braces
    int curlyOpen = 0;
    //Keep track of the opening parentheses
    int roundOpen = 0;
    //Keep track of the square bracket and its starting line
    int squareOpen = 0;
    //Open the C source file for reading
    sourceFile = fopen("input.txt", "r");
    //check wheether the file was opened successfully
    if(sourceFile == NULL)
    {
        printf("Unable to open input.txt\n");
        return 1;
    }
    printf("\n========== MY LEXICAL ANALYZER ==========\n\n");
    //Read the file character by character until EOF
    while((currentChar = fgetc(sourceFile)) != EOF)
    {
        //Move to the next line when newline is found
        if(currentChar == '\n')
        {
            lineNumber++;
            continue;
        }
        //Ignore space and tabs
        if(currentChar == ' ' || currentChar == '\t')
        {
            continue;
        }
        //Read a complere word starting with an alphabet or underscore
        if(isalpha(currentChar) || currentChar == '_')
        {
            position = 0;
            //Store the first characters of the word
            token[position++] = currentChar;
            //Read the remaining characters of the word
            while((currentChar = fgetc(sourceFile)) != EOF && (isalnum(currentChar) || currentChar == '_'))
            {
                token[position++] = currentChar;
            }
            //Add the null character at the end of the word
            token[position] = '\0';
            //Check whether the word is a C keyword
            if(checkKeyword(token))
            {
                printf("Line %-3d : KEYWORD\t\t: %s\n",lineNumber, token);
            }
            else
            {
                //If not a keyword, it is treated as an identifier
                printf("Line %-3d : IDENTIFIER\t\t: %s\n",lineNumber, token);
            }
            //Put the last read character back for the next token
            if(currentChar != EOF)
            {
                ungetc(currentChar, sourceFile);
            }
            continue;
        }
         // Check for string literal
        if(currentChar == '"')
        {
            position = 0;

            //Store opening double quote
            token[position++] = currentChar;

            //Read characters until closing double quote or EOF
            while((currentChar = fgetc(sourceFile)) != EOF && currentChar != '"')
            {
                token[position++] = currentChar;
            }

            //Check whether closing double quote is found
            if(currentChar == '"')
            {
                token[position++] = currentChar;
                token[position] = '\0';

                printf("Line %-3d : STRING\t\t: %s\n",lineNumber, token);
            }
            else
            {
                token[position] = '\0';

                printf("Line %-3d : ERROR\t\t: Unterminated string -> %s\n",lineNumber, token);
            }
            continue;
        }
        //Read a complete number or number-like token
        if(isdigit(currentChar))
        {
            position = 0;
            //Store the first digit
            token[position++] = currentChar;
            //Read the remaining characters of the number
            while((currentChar = fgetc(sourceFile)) != EOF && (isalnum(currentChar) || currentChar == '.'))
            {
                token[position++] = currentChar;
            }
            //Add the null character at the end
            token[position] = '\0';
            //Check whether a variable name starts with a number
            if(isalpha(token[1]) || token[1]=='_')
            {
                printf("Line %-3d : ERROR\t\t: Variable should not start with a number -> %s\n",lineNumber, token);
            }
            //Check for a binary number
            else if(token[0] == '0' && (token[1] == 'b' || token[1] == 'B'))
            {
                if(checkBinary(token))
                {
                    printf("Line %-3d : BINARY\t\t: %s\n",lineNumber, token);
                }
                else
                {
                    printf("Line %-3d : ERROR\t\t: Invalid binary number -> %s\n",lineNumber, token);
                }
            }
            //Check for a hexadecimal number
            else if(token[0] == '0' && (token[1] == 'x' || token[1] == 'X'))
            {
                if(checkHexadecimal(token))
                {
                    printf("Line %-3d : HEXADECIMAL\t\t: %s\n",lineNumber, token);
                }
                else
                {
                    printf("Line %-3d : ERROR\t\t: Invalid hexadecimal number -> %s\n",lineNumber, token);
                }
            }
            //Check for an octal number
            else if(token[0] == '0' && token[1] != '\0')
            {
                if(checkOctal(token))
                {
                    printf("Line %-3d : OCTAL\t\t: %s\n",lineNumber, token);
                }
                else
                {
                    printf("Line %-3d : ERROR\t\t: Invalid octal number -> %s\n",lineNumber, token);
                }
            }
            //Check for a normal decimal number
            else
            {
                if(checkDecimal(token))
                {
                    printf("Line %-3d : CONSTANT\t\t: %s\n",lineNumber, token);
                }
                else
                {
                    printf("Line %-3d : ERROR\t\t: Decimal number should not contain alphabets -> %s\n",lineNumber, token);
                }
            }
            //Put the last read character back into the file
            if(currentChar != EOF)
            {
                ungetc(currentChar, sourceFile);
            }
            continue;
        }
        //Count an opening curly brace
        if(currentChar == '{')
        {
            curlyOpen++;
            printf("Line %-3d : CURLY BRACKET\t: {\n",lineNumber);
            continue;
        }
        //Check a closing curly brace
        if(currentChar == '}')
        {
            if(curlyOpen == 0)
            {
                //Closing brace found without an opering brace
                printf("Line %-3d : ERROR\t\t:Extra closing curly bracket -> }\n",lineNumber);
            }
            else
            {
                //Match the closing brace with an opening brace
                curlyOpen--;

                printf("Line %-3d : CURLY BRACKET\t: }\n",lineNumber);
            }
            continue;
        }
        //Count an opening paraenthesis
        if(currentChar == '(')
        {
            roundOpen++;

            printf("Line %-3d : PARENTHESIS\t\t: (\n",lineNumber);

            continue;
        }
        //Check a closing parenthesis
        if(currentChar == ')')
        {
            if(roundOpen == 0)
            {
                //Closing parenthesis found without an opening one
                printf("Line %-3d : ERROR\t\t:Extra closing parenthesis -> )\n",lineNumber);
            }
            else
            {
                //Match the closing parenthesis
                roundOpen--;
                printf("Line %-3d : PARENTHESIS\t\t: )\n",lineNumber);
            }
            continue;
        }
        //Remember when an opening square bracket is found
        if(currentChar == '[')
        {
            squareOpen++;
            printf("Line %-3d : SQUARE BRACKET\t: [\n",lineNumber);
            continue;
        }
        //Check a closing square bracket
        if(currentChar == ']')
        {
            if(squareOpen == 0)
            {
                //Closing bracket found without an opening bracket
                printf("Line %-3d : ERROR\t\t:Closing square bracket without opening bracket\n",lineNumber);
            }
            else
            {
                //Match the closing square bracket
                squareOpen--;
                printf("Line %-3d : SQUARE BRACKET\t: ]\n",lineNumber);
            }
            continue;
        }
        //Check for supported operators
        if(currentChar == '+' || currentChar == '-' || currentChar == '*' || currentChar == '/' || currentChar == '%' || currentChar == '=' || currentChar == '<' || currentChar == '>' || currentChar == '!')
        {
            printf("Line %-3d : OPERATOR\t\t: %c\n",lineNumber, currentChar);
            continue;
        }
        //Check for common delimiters
        if(currentChar == ';' || currentChar == ',' || currentChar == ':' || currentChar == '.')
         { 
            printf("Line %-3d : DELIMITER\t\t: %c\n",lineNumber, currentChar); 
            continue; 
        } 
        //Check for preprocessor symbol
         if(currentChar == '#') 
         { 
            printf("Line %-3d : PREPROCESSOR\t\t: %c\n",lineNumber, currentChar);
             continue; 
         } 
         //Display any character that is not recognized 
         printf("Line %-3d : INVALID CHARACTER\t: %c\n",lineNumber, currentChar);
         }
    //Check for any unclosed curly braces
    if(curlyOpen != 0)
    {
        printf("\nERROR\t\t: Curly braces are not properly closed\n");
    }
    //Check for any unclosed parentheses
    if(roundOpen != 0)
    {
        printf("ERROR\t\t: Parentheses are not properly closed\n");
    }
    //Check for any unclosed square brackets
    if(squareOpen != 0)
    {
        printf("ERROR\t\t: Square brackets are not properly closed\n");
    }
    //Close the input file
    fclose(sourceFile);
    //Display the completion message
    printf("\n========== ANALYSIS FINISHED ==========\n");
    return 0;
}