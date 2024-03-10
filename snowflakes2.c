
/**
 * Snowflake Identification System
 * 
 * Implements a system for identifying unique snowflakes based on 
 * their arm lengths. It uses a hash table to store snowflakes and identifies 
 * identical snowflakes by comparing their arm lengths, considering all 
 * rotations and mirrored orientations. The program reads a series of snowflakes 
 * from standard input, each represented by six integers denoting the length of 
 * its arms, and utilizes a hashing function to efficiently find identical 
 * snowflakes. If two identical snowflakes are found, the program outputs 
 * "Twin snowflakes found." Otherwise, otherwise "No two snowflakes are alike."
 * 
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

#define ARMS 6
#define PRIME 391939 // Primne number for  hashtable
#define MAXSNOWFLAKES 100000

/**
 * Holds information about a single snowflake, including its index in the 
 * input list and a pointer to the next snowflake in the hash table.
 */
struct snow_flake {
	int index;
	struct snow_flake *next;
};

/**
 * Compares two snowflakes to determine if they are identical, considering all 
 * rotations and mirrored orientations. Identical snowflakes have the same 
 * sequence of arm lengths either in the original order or mirrored, 
 * regardless of the starting point.
 *
 * @param idx1 The index of the first snowflake in the snowflake array.
 * @param idx2 The index of the second snowflake in the snowflake array.
 * @param snowflake A 2D array containing the arm lengths of the snowflakes.
 * @return True if the snowflakes are identical; false otherwise.
 */
bool compare(int idx1, int idx2, int snowflake[][ARMS]);

/**
 * Initializes the hash table used for storing snowflakes. Sets entries to NULL.
 *
 * @param hashTable An array of pointers to "struct snow_flake", representing 
 *                  the hash table.
 */
void initHash(struct snow_flake *hashTable[]);

/**
 * Reads the arm lengths of a single snowflake from standard input and stores 
 * them in the snowflake array. The snowflake is represented by six integers, 
 * each denoting the length of an arm.
 *
 * @param snowflake A 2D array where the snowflake's arm lengths will be stored.
 * @param n The index in the snowflake array where the arm lengths 
 *          should be stored.
 */
void input(int snowflake[][ARMS], int n);

/**
 * Computes the hash value for a snowflake based on the lengths of its arms. 
 * This function sums up the lengths of the arms modulo a prime number and then 
 * takes the result modulo the prime number again to ensure a hash value within 
 * the bounds of the hash table.
 *
 * @param snowflake A 2D array containing the arm lengths of the snowflakes.
 * @param n The index of the snowflake for which to compute the hash value.
 * @return The hash value of the snowflake, an integer between 0 and PRIME - 1.
 */
int hash(int snowflake[][ARMS], int n);

/**
 * Inserts a snowflake into the hash table. The function updates the hash table 
 * such that the newly inserted snowflake is now the head of the linked list at 
 * the position determined by its hash value, effectively implementing chaining 
 * to resolve collisions.
 *
 * @param hashTable An array of pointers to `struct snow_flake`, representing 
 *                  the hash table.
 * @param element An array of `struct snow_flake` elements, representing all 
*                 snowflakes processed so far.
 * @param n The index of the snowflake in the `element` array that is being 
 *          inserted into the hash table.
 * @param hvalue The hash value of the snowflake, used to determine its 
*                position in the hash table.
 */
void insertHash(struct snow_flake *hashTable[], struct snow_flake element[], 
                                                            int n, int hvalue);

/**
 * The main function of the program. It reads the total number of snowflakes 
 * from standard input, processes each snowflake to identify any pair of 
 * identical snowflakes, and prints an appropriate message to standard output. 
 * Identical snowflakes are defined as those having the same sequence of
 * arm lengths, either directly or in mirrored order.
 *
 * @param argc The number of command line arguments.
 * @param argv Array of command line arguments.
 * @return Returns 0 on successful execution and finding no identical 
 *         snowflakes, or returns early with 0 if a pair of identical 
 *         snowflakes is found.
 */
int main(int argc, char *argv[]) {
    int numberOfSnowflake, snowflake[MAXSNOWFLAKES][ARMS];
    struct snow_flake element[MAXSNOWFLAKES], *hashTable[PRIME], *i;

    initHash(hashTable);
    scanf("%d", &numberOfSnowflake);

    for (int n = 0; n < numberOfSnowflake; ++n) {
        input(snowflake, n);
        int hvalue = hash(snowflake, n);

        for (i = hashTable[hvalue]; i != NULL; i = i->next) {
            if (compare(i->index, n, snowflake)) {
                printf("Twin snowflakes found.\n");
                return 0;
            }
        }
        insertHash(hashTable, element, n, hvalue);
    }
    printf("No two snowflakes are alike.\n");
    return 0;
}

bool compare(int idx1, int idx2, int snowflake[][ARMS]) {
    for (int rotation = 0; rotation < ARMS; ++rotation) {
        bool isIdentical = true; //assume this rotaion is identical
        //check currect rotation
        for (int i = 0; i < ARMS; ++i) {
            if (snowflake[idx1][i] != snowflake[idx2][(i + rotation) % ARMS]) {
                isIdentical = false;
                break;
            }
        }
        if (isIdentical)  return true; 

        isIdentical = true;
        // Check the mirrored version
        for (int i = 0; i < ARMS; ++i) {
            if (snowflake[idx1][5 - i] != snowflake[idx2][(i + rotation) 
                                                            % ARMS]) {
                isIdentical = false; 
                break;
            }
        }
        if (isIdentical) return true;
    }
    return false;
}

void initHash(struct snow_flake *hashTable[]) {
    for (int i = 0; i < PRIME; ++i) 
        hashTable[i] = NULL;
}

void input(int snowflake[][ARMS], int n) {
    for (int i = 0; i < ARMS; ++i) 
        scanf("%d", &snowflake[n][i]);
     
}

int hash(int snowflake[][ARMS], int n) {
    int hvalue = 0;
    for (int i = 0; i < ARMS; ++i) 
        hvalue += snowflake[n][i] % PRIME;
    return hvalue % PRIME;
}

void insertHash(struct snow_flake *hashTable[], struct snow_flake element[], 
                                                        int n, int hvalue) {
    element[n].index = n;
    element[n].next = hashTable[hvalue];
    hashTable[hvalue] = &element[n];
}
