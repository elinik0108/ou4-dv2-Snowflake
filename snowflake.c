#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SNOWFLAKES 100000
#define ARMS 6

// Function to rotate the snowflake so that the smallest arm is first.
// This function also considers the reverse order starting with the smallest arm.
void normalize_snowflake(int* arms, int* normalized) {
    int i, j, min_index = 0;
    // Find the starting point (index of smallest arm)
    for (i = 1; i < ARMS; i++) {
        if (arms[i] < arms[min_index]) {
            min_index = i;
        }
    }

    // Normalize in forward direction
    for (i = 0; i < ARMS; i++) {
        normalized[i] = arms[(min_index + i) % ARMS];
    }

    // Check if reverse normalization is smaller
    for (i = 0; i < ARMS; i++) {
        int reverse = arms[(min_index - i + ARMS) % ARMS];
        if (reverse < normalized[i]) {
            // Reverse is smaller, update normalized
            for (j = 0; j < ARMS; j++) {
                normalized[j] = arms[(min_index - j + ARMS) % ARMS];
            }
            break;
        } else if (reverse > normalized[i]) {
            break;
        }
    }
}

// Comparator function for qsort
int compare_snowflakes(const void* a, const void* b) {
    return memcmp(a, b, sizeof(int) * ARMS);
}

int main() {
    int n, i, j;
    scanf("%d", &n);

    int snowflakes[MAX_SNOWFLAKES][ARMS], normalized[ARMS];
    for (i = 0; i < n; i++) {
        for (j = 0; j < ARMS; j++) {
            scanf("%d", &snowflakes[i][j]);
        }
        normalize_snowflake(snowflakes[i], normalized);
        memcpy(snowflakes[i], normalized, sizeof(int) * ARMS);
    }

    qsort(snowflakes, n, sizeof(int) * ARMS, compare_snowflakes);

    for (i = 1; i < n; i++) {
        if (compare_snowflakes(snowflakes[i - 1], snowflakes[i]) == 0) {
            printf("Twin snowflakes found.\n");
            return 0;
        }
    }

    printf("No two snowflakes are alike.\n");
    return 0;
}
