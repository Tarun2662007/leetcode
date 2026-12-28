#include <stdlib.h>

#define SIZE 20011

typedef struct {
    int key;
    int index;
    int used;
} HashEntry;

int hash(int key) {
    return ((unsigned int)key) % SIZE;
}

int* twoSum(int* nums, int numsSize, int target, int* returnSize) {

    HashEntry table[SIZE] = {0};

    int* result = malloc(2 * sizeof(int));

    for (int i = 0; i < numsSize; i++) {

        long long complement = (long long)target - nums[i];

        if (complement >= -1000000000LL &&
            complement <= 1000000000LL) {

            int pos = hash((int)complement);

            while (table[pos].used) {

                if (table[pos].key == complement) {

                    result[0] = table[pos].index;
                    result[1] = i;

                    *returnSize = 2;
                    return result;
                }

                pos = (pos + 1) % SIZE;
            }
        }

        int pos = hash(nums[i]);

        while (table[pos].used) {
            pos = (pos + 1) % SIZE;
        }

        table[pos].key = nums[i];
        table[pos].index = i;
        table[pos].used = 1;
    }

    *returnSize = 0;
    free(result);
    return NULL;
}