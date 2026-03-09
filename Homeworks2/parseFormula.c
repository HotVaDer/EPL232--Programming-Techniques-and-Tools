/**
* @file ~/LABS/Homeworks/ParseFormula
* @author Stylianos Kyriakou 1124084
* @version 1.0
*
* @section LICENSE
*
* This code is a C program designed to analyze chemical formulas and perform various operations based on user input. 
It reads data from a file containing information about elements, including their symbols and atomic numbers. 
The program accepts command-line arguments to specify the operation mode, which includes verifying balanced parentheses in chemical formulas, generating an extended form of the formulas, and potentially other tasks (indicated by the placeholder). 
If the balanced parentheses option is selected, the program checks that each formula in an input file has properly matched parentheses. 
For extended form generation, it expands formulas with parentheses by multiplying grouped elements according to given quantities and writes the results to a new file. 
The program uses a custom stack implementation for these operations, enabling the efficient processing of nested or grouped elements in chemical formulas.
*
* @section DESCRIPTION
*
*/
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include "Stack.h"
#include <ctype.h>
#define numOfElements 118

/**
 * @brief Structure representing a chemical element.
 */
typedef struct 
{
    char name[3];           /**< The symbol of the element (e.g., "H" for hydrogen) */
    int atomicNumber;       /**< Atomic number of the element */
} Element;

Element elements[numOfElements];

/**
 * @brief Validates the command-line arguments and determines the mode of operation.
 * 
 * @param argv Command-line arguments array.
 * @param argc Number of command-line arguments.
 * @param choice Pointer to an integer to store the user's choice based on the arguments.
 * @return true if the arguments are valid; false otherwise.
 */
bool validArguments(char* argv[], int argc, int* choice) {
    if (strcmp(argv[2], "-v") == 0) {
        if (argc == 4) {
            *choice = 1;
            return true;
        }
        else if (argc < 4) {
            printf("missing arguments\n");
        } else {
            printf("extra arguments\n");
        }
    } else if (strcmp(argv[2], "-ext") == 0) {
        if (argc == 5) { 
            *choice = 2;
            return true;
        }
        else if (argc < 5) {
            printf("missing arguments\n");
        } else {
            printf("extra arguments\n");
        }
    } else if (strcmp(argv[2], "-pn") == 0) {
        if (argc == 5) {
            *choice = 3;
            return true;
        }
        if (argc < 5) {
            printf("missing arguments\n");
        } else {
            printf("extra arguments\n");
        }
    } else {
        printf("wrong arguments\n");
    }
    return false;
}

/**
 * @brief Reads a file containing the periodic table data.
 * 
 * @param argv Command-line arguments array, where argv[1] contains the filename.
 */
void readTable(char* argv[]) {
    FILE *fp;
    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror("Unable to open file");
        exit(-1);
    }
    
    for (int i = 0; i < numOfElements; i++) {
        int result = fscanf(fp, "%3s", elements[i].name);
        if (result != 1) {
            fprintf(stderr, "Error reading from file\n");
        }
        int result2 = fscanf(fp, "%d", &elements[i].atomicNumber);
        if (result2 != 1) {
            fprintf(stderr, "Error reading from file\n");
        }
    }
    fclose(fp);
}

/**
 * @brief Checks if the parentheses in a given chemical formula are balanced.
 * 
 * @param str The chemical formula as a string.
 * @param stack Pointer to the stack used for checking balance.
 * @param line Line number of the formula for error reporting.
 * @return true if the parentheses are balanced; false otherwise.
 */
bool isBalanced(char str[20], STACK *stack, int *line) {
    initStack(&stack);
    if (initStack(&stack) == EXIT_FAILURE) {
        perror("unable to allocate stack\n");
    }
    int i = strlen(str) - 1;
    int c = 0;
    do {
        push(str[i], stack);
        if (stack->top->data == ')') {
            c++;
        } else if (stack->top->data == '(') {
            if (c > 0) {
                c--;
                while (stack->top->data != ')') {
                    pop2(stack);
                }
                pop2(stack);
            }
        } else if (c == 0) {
            pop2(stack);
        }
        i--; 
    } while (i >= 0);
    if (!isEmpty(stack)) {
        printf("Parentheses NOT balanced in line: %d\n", *line);
        return false;
    }
    return true;
}

/**
 * @brief Resets a character buffer by setting all elements to the null character.
 * 
 * @param buffer The character buffer to reset.
 */
void ResetBuffer(char buffer[20]) {     
    for (int i = 20; i >= 0; i--) buffer[i] = '\0'; 
}

/**
 * @brief Checks if the stack contains any digit.
 * 
 * @param stack Pointer to the stack to search for digits.
 * @return true if a digit is found; false otherwise.
 */
bool containsDigit(STACK *stack) {
    bool hasDigit = false;
    STACK *tempStack;
    char data;

    if (initStack(&tempStack) == EXIT_FAILURE) {
        perror("unable to allocate temporary stack\n");
        return false;
    }

    while (stack->top != NULL) {
        pop(stack, &data);

        if (isdigit(data)) {
            hasDigit = true;
            push(data, stack);  // Push back the found digit
            break;
        }

        push(data, tempStack);
    }

    while (tempStack->top != NULL) {
        pop(tempStack, &data);
        push(data, stack);
    }

    free(tempStack);
    return hasDigit;
}

/**
 * @brief Computes the extended form of a chemical formula and writes it to a file.
 * 
 * @param str The chemical formula as a string.
 * @param fp2 File pointer for writing the extended form of the formula.
 */
void ExtendedForm(char str[], FILE* fp2) {
    STACK *stack;
    int i = strlen(str) - 1, j = 0;
    int c = 0;
    char retval;
    char buffer[200];
    if (initStack(&stack) == EXIT_FAILURE) {
        perror("unable to allocate stack\n");
    }
    do {
        push(str[i], stack);
        if (stack->top->data == ')') {
            c++;
        } else if (stack->top->data == '(') {
            if (c > 0) {
                c--;
                j = 0;
                do {
                    pop(stack, &retval);
                    if (retval != ')' && retval != '(') {
                        buffer[j] = retval;
                        j++;
                    }
                } while (stack->top->data != ')');
                pop(stack, &retval);
                pop(stack, &retval);
                int N = retval - '0';
                if (stack->top != NULL && isdigit(stack->top->data)) {
                    pop(stack, &retval);
                    N = N * 10 + (retval - '0');
                }
                for (int k = 0; k < N; k++) {
                    for (int e = j - 1; e >= 0; e--) {
                        push(buffer[e], stack);
                    }
                }
            }
        }
        i--; 
    } while (i >= 0);
    j = 0;
    ResetBuffer(buffer);
    while (containsDigit(stack)) {
        while (stack->top != NULL && !isdigit(stack->top->data)) {
            pop(stack, &retval);
            buffer[j] = retval;
            j++;
        }
        int N = 1; 
        if (!isEmpty(stack)) {
            pop(stack, &retval);
            N = retval - '0';
            if (stack->top != NULL && isdigit(stack->top->data)) {
                pop(stack, &retval);   
                N = N * 10 + (retval - '0');
            }
        }
        int e;
        if (buffer[j-1] >= 'a' && buffer[j-1] <= 'z') {
            for (int k = 0; k < N; k++)
                for (e = j - 1; e >= j - 2; e--)
                    push(buffer[e], stack);
            for (e = j - 3; e >= 0; e--)
                push(buffer[e], stack);
        } else {
            for (int k = 0; k < N; k++)
                for (e = j - 1; e >= j - 1; e--)
                    push(buffer[e], stack);
            for (e = j - 2; e >= 0; e--)
                push(buffer[e], stack);
        }
        j = 0;
        ResetBuffer(buffer);
    }
    while (!isEmpty(stack)) {
        pop(stack, &retval);
        char retval2 = ' ';
        if (stack->top != NULL && islower(stack->top->data)) {
            pop(stack, &retval2);
        }
        fprintf(fp2, " %c", retval);
        fprintf(fp2, "%c", retval2);
    }
}

/**
 * @brief Searches for an element symbol in the periodic table.
 * 
 * @param str The symbol of the element to search for.
 * @return true if the element is found; false otherwise.
 */
bool searchPeriodicTable(char* str) {
    for (int i = 0; i < numOfElements; i++) {
        if (strcmp(str, elements[i].name) == 0) {
            return true;
        }
    }
    return false;
}

/**
 * @brief Main function to execute the chemical formula program.
 * 
 * @param argc Number of command-line arguments.
 * @param argv Command-line arguments array.
 * @return int Exit status.
 */
int main(int argc, char* argv[]) {
    int choice;
    STACK *stack = NULL;
    readTable(argv);
    if (initStack(&stack) == EXIT_FAILURE) {
        perror("unable to allocate stack\n");
    }
    
    if (validArguments(argv, argc, &choice)) { 
        FILE *fp = fopen(argv[3], "r");
        if (fp == NULL) {
            perror("Unable to open file\n");
            exit(-1);
        }
        if (choice == 1) { 
            char str[20];
            printf("Verify balanced parentheses in %s\n", argv[3]);
            int line = 0;
            bool validParentheses = true;
            while (fscanf(fp, "%s", str) != EOF) {
                line++;
                if (!isBalanced(str, stack, &line)) {
                    validParentheses = false;
                }
            }
            fclose(fp);
            if (validParentheses) {
                printf("Parentheses are balanced for all chemical formulas\n");
            }
        } else if (choice == 2) {
            FILE *fp2 = fopen(argv[4], "w");
            char str[20];
            while (fscanf(fp, "%s", str) != EOF) {
                ExtendedForm(str, fp2);
                fprintf(fp2, "%s", "\n");
            }
            printf("Compute extended version of formulas in %s\nWriting formulas to %s\n", argv[3], argv[4]);
        }
    } else {
        exit(-1);
    }
}
