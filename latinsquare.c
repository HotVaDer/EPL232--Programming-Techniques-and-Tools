/**
* @file ~/LABS/Homeworks/latinsquare
* @author Stylianos Kyriakou 1124084
* @version 1.0
*
* @section LICENSE
*
* This C program implements a simple interactive game for playing a Latin square puzzle, 
which is a grid where each number appears exactly once in each row and column. 
The code begins by defining constants and includes functions for reading the Latin square from a file, 
validating user inputs, displaying the current state of the square, 
and writing the final square back to a file. 
The main game loop allows users to input values into the grid, 
clear existing values, or save their progress and exit the game. 
The program employs rigorous validation checks to ensure that user inputs comply with the rules of the Latin square, 
such as ensuring that values are within the allowed range and that no row or column contains duplicate numbers. 
The user interface guides players through the input process, providing feedback on the legality of their moves, 
thus enhancing the overall user experience.
*
* @section DESCRIPTION
*
*/
#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>

// Define the maximum allowed size of the Latin square
#define N 9  

/**
 * @brief Reads the Latin square from a file and checks for validity.
 * 
 * This function reads a Latin square from a file, validates its size, 
 * and ensures all entries are within the expected range. It returns the size 
 * of the square upon successful validation.
 * 
 * @param square 2D array to store the Latin square.
 * @param fileName Name of the file to read the Latin square from.
 * @return int Size of the Latin square.
 */
int readLatinSquare(int square[][N], char fileName[]) {
    int size, i = 0, j = 0, c = 0;  // Variables for size, row/column indices, and count
    FILE *fp = NULL;  // File pointer to read the input file

    // Attempt to open the file for reading
    fp = fopen(fileName, "r");
    if (fp == NULL) {  // Check if the file was successfully opened
        perror("Unable to open file");  // Display error message if file can't be opened
        exit(-1);
    }

    // Read the size of the Latin square
    fscanf(fp, "%d", &size);
    if (size > N || size <= 2) {  // Validate if the size is within allowed limits
        printf("Size exceeds maximum value or is too small\n");
        exit(-1);  // Exit if the size is invalid
    }

    // Read the Latin square values from the file
    while (fscanf(fp, "%d", &square[i][j]) != EOF) {
        c++;  // Count the number of elements read

        // Ensure that values are within the valid range of [-size, size]
        if (square[i][j] > size || square[i][j] < -size) {
            printf("File contains invalid values!\n");
            exit(-1);
        }

        // Move to the next row if the current row is complete
        if (j == size - 1) {
            i++;
            j = 0;
        } else {
            j++;
        }

        // Check if the file contains more data than expected
        if (c > size * size) {
            printf("File contains more data than expected!\n");
            exit(-1);
        }
    }

    // Check if the file contains less data than expected
    if (c < size * size) {
        printf("File contains less data than expected!\n");
        exit(-1);
    }

    return size;  // Return the valid size of the Latin square
}

/**
 * @brief Displays the current state of the Latin square.
 * 
 * This function prints the Latin square in a grid format with proper formatting.
 * Negative numbers are shown in parentheses.
 * 
 * @param square The Latin square to display.
 * @param size The size of the Latin square.
 */
void displayLatinSquare(int square[][N], int size) {
    int i, j;

    for (i = 0; i < size; i++) {
        printf("\n");
        
        // Print the top border of each row
        for (int k = 0; k < size; k++) {
            printf("+ - - - - - ");
            if (k == size - 1)
                printf("+");
        }
        
        printf("\n");

        // Print the contents of the current row
        for (j = 0; j < size; j++) {
            if (square[i][j] >= 0)
                printf("|     %d     ", square[i][j]);  // Positive numbers
            else
                printf("|    (%d)    ", -square[i][j]);  // Negative numbers in parentheses

            if (j == size - 1)
                printf("|");
        }

        // Print the bottom border for the last row
        if (i == size - 1) {
            printf("\n");
            for (int k = 0; k < size; k++) {
                printf("+ - - - - - ");
                if (k == size - 1)
                    printf("+\n");
            }
        }
    }
}

/**
 * @brief Checks if the Latin square has been completely filled.
 * 
 * This function checks if all cells in the Latin square are non-zero,
 * indicating that the game has been completed.
 * 
 * @param square The Latin square.
 * @param size The size of the square.
 * @return true If the square is completely filled.
 * @return false If there are any empty cells (i.e., cells with value 0).
 */
bool isSolved(int square[][N], int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (square[i][j] == 0)  // If any cell is 0, the puzzle is not solved
                return false;
        }
    }
    return true;  // If no empty cells are found, the puzzle is solved
}

/**
 * @brief Checks if placing a value in a cell is valid based on Latin square rules.
 * 
 * This function validates whether a given value can be placed in the specified
 * row and column, ensuring that it does not violate the Latin square constraints.
 * 
 * @param square The Latin square.
 * @param size The size of the square.
 * @param i Row index (1-based).
 * @param j Column index (1-based).
 * @param val The value to insert.
 * @return true If the insertion is valid.
 * @return false If the insertion violates the Latin square rules.
 */
bool isValid(int square[][N], int size, int i, int j, int val) {
    // Check if 'val' already exists in the same row or column
    for (int k = 0; k < size; k++) {
        if (val == abs(square[i-1][k]) || val == abs(square[k][j-1]))  // Compare with absolute values
            return false;
    }
    return true;
}

/**
 * @brief Writes the Latin square to a file.
 * 
 * This function outputs the current state of the Latin square to a file in
 * a formatted way, appending the results to the specified file.
 * 
 * @param square The Latin square to write.
 * @param size The size of the square.
 */
void writeLatinSquare(int square[][N], int size) {
    FILE *fp;
    
    // Open the file in append mode
    fp = fopen("out-file.txt", "a");
    
    // Write the Latin square to the file
    for (int i = 0; i < size; i++) {
        fprintf(fp, "\n");
        for (int k = 0; k < size; k++) {
            fprintf(fp, "+ - - - - - ");
            if (k == size - 1)
                fprintf(fp, "+");
        }
        fprintf(fp, "\n");
        
        for (int j = 0; j < size; j++) {
            if (square[i][j] >= 0)
                fprintf(fp, "|     %d     ", square[i][j]);  // Positive numbers
            else
                fprintf(fp, "|    (%d)    ", -square[i][j]);  // Negative numbers in parentheses

            if (j == size - 1)
                fprintf(fp, "|");
        }
        
        // Print the final row borders
        if (i == size - 1) {
            fprintf(fp, "\n");
            for (int k = 0; k < size; k++) {
                fprintf(fp, "+ - - - - - ");
                if (k == size - 1)
                    fprintf(fp, "+\n");
            }
        }
    }

    fclose(fp);  // Close the file after writing
}

/**
 * @brief Main game loop for playing the Latin square puzzle.
 * 
 * This function allows the user to interact with the Latin square, inserting or
 * clearing values and validating the moves until the puzzle is solved or the user quits.
 * 
 * @param square The Latin square being played.
 * @param size The size of the square.
 */
void play(int square[][N], int size) {
    int i, j, val;

    // Continue the game until the square is solved
    while (!(isSolved(square, size))) {
        printf("Enter your command in the following format:\n");
        printf(">i,j=val: for entering val at position (i,j)\n");
        printf(">i,j=0 : for clearing cell (i,j)\n");
        printf(">0,0=0 : for saving and ending the game\n");
        printf("Notice: i,j,val numbering is from [1..4]\n");

        // Read the user's command input
        if (scanf("%d,%d=%d", &i, &j, &val) != 3) {
            while (getchar() != '\n') {};  // Clear the input buffer
            printf("Wrong format of command\n");
        } else if ((i < 0 || i > size) || (j < 0 || j > size) || val > size) {
            printf("Error: i,j or val are outside the allowed range [1..4]!\n");
        } else if (square[i-1][j-1] > 0 && val != 0) {
            printf("Error: cell is already occupied!\n");
        } else if (val == 0 && square[i-1][j-1] < 0) {
            printf("Error: illegal to clear cell!\n");
        } else if (i == 0 && j == 0 && val == 0) {
            // Save the game and exit if the user enters 0,0=0
            writeLatinSquare(square, size);
            exit(0);
        } else if (val == 0) {
            // Clear the value in the cell
            square[i-1][j-1] = 0;
            printf("Value cleared!\n");
        } else {
            // Insert the value into the cell if valid
            if (isValid(square, size, i, j, val)) {
                square[i-1][j-1] = val;
                printf("Value inserted!\n");
            } else {
                printf("Error: Illegal value insertion!\n");
            }
        }

        displayLatinSquare(square, size);  // Display the updated Latin square
    }

    // If the game is completed, write the final state to the file
    printf("Game completed!!!\n");
    writeLatinSquare(square, size);
}

/**
 * @brief Main function to initialize and start the game.
 * 
 * @param argc Number of command-line arguments.
 * @param argv Array of command-line arguments.
 * @return int Exit status of the program.
 */
int main(int argc, char* argv[]) {
    int square[N][N], size;

    // Check if the file name is provided as a command-line argument
    if (argc < 2) {
        printf("Missing arguments\n");
        exit(-1);
    }

    // Read the Latin square from the input file
    size = readLatinSquare(square, argv[1]);
    
    // Display the initial state of the Latin square
    displayLatinSquare(square, size);
    
    // Start the game loop
    play(square, size);
}
