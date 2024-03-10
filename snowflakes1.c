/**
 * Snowflake Identification System
 * 
 * This program is designed to identify pairs of identical snowflakes from a 
 * list of snowflakes entered through standard input. Each snowflake is 
 * represented by six integers, corresponding to the lengths of its arms. The
 * program compares all pairs of snowflakes for identical patterns, considering
 * all possible rotations and reflections.
 * 
 * Usage:
 * Compile with standard C compiler flags and run. Input the number of 
 * snowflakes followed by the arm lengths for each snowflake.
 * 
 * Example:
 * 3
 * 1 2 3 4 5 6
 * 4 5 6 1 2 3
 * 1 3 5 2 4 6
 * 
 * @author c18eno, ens22nei, ens22ebr
 * @since 2024-03-10
 */

#include <stdio.h>
#include <stdbool.h>

/**
 * Compares two snowflakes to determine if they are identical.
 *
 * This function checks if two snowflakes, represented as arrays of six integers 
 * each (where each integer represents the length of one arm of the snowflake), 
 * are  identical. It considers all possible rotations and reflections of the 
 * snowflakes for comparison. The comparison process involves rotating one 
 * snowflake and checking if all arms align with the other snowflake's arms 
 * in any rotation or reflection position.
 *
 * @param a Pointer to the first integer array representing first snowflake.
 * @param b Pointer to the second integer array representing second snowflake.
 * @return Returns true if the snowflakes are identical, false otherwise.
 */
bool compare(int* a, int* b);

/**
 * Main function to find twin snowflakes.
 *
 * Reads a number of snowflakes from standard input, each snowflake defined by 
 * six integers representing the lengths of its arms. The program checks 
 * all pairs of snowflakes to determine if there are any identical pairs. 
 * If an identical pair is found, it prints "Twin snowflakes found." and exits. 
 * If no identical pairs are found after checking all possible combinations, 
 * it prints "No two snowflakes are alike.".
 *
 * @return Returns 0 upon successful completion.
 */
int main() {
    int n;
    scanf("%d", &n);

    int snowflakes[n][6];
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < 6; j++) {
            scanf("%d", &snowflakes[i][j]);
        }
    }

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (compare(snowflakes[i], snowflakes[j])) {
                printf("Twin snowflakes found.\n");
                return 0;
            }
        }
    }

    printf("No two snowflakes are alike.\n");
    return 0;
}

bool compare(int* a, int* b) {
    for (int ratation = 0; ratation < 6; ratation++) {
        bool isIdentical = 1;
        for (int i = 0; i < 6; i++) {
            if (a[(ratation + i) % 6] != b[i]) {
                isIdentical = false;
                break;
            }
        }
        if (!isIdentical) {
            isIdentical = true;
            for (int i = 0; i < 6; i++) {
                if (a[(ratation + i) % 6] != b[6 - 1 - i]) {
                    isIdentical = false;
                    break;
                }
            }
        }

        if (isIdentical) return true;
    }
    return false;
}
