#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUCKET_SIZE 64
#define MAX_NUM_LEN 20
#define NUM_BUCKETS 32
#define NUM_DIGITS 16
#define NUM_LINES 1000

typedef struct buckets_t {
    int *arr;
    int *cur;
    int *end;
    int digit;
} buckets_t;

void radix_sort(buckets_t *buckets, int *arr) {
    int i, shift, digit, index, len;

    /* Keep track of bucket for each digit */
    int digitToBucketMap[NUM_DIGITS];
    int firstEmptyBucket = NUM_DIGITS;

    for (shift = 0; shift < MAX_NUM_LEN; shift += 4) {
        firstEmptyBucket = NUM_DIGITS;

        for (i = 0; i < NUM_BUCKETS; i++) {
            buckets[i].cur = buckets[i].arr;
        }

        for (i = 0; i < NUM_DIGITS; i++) {
            buckets[i].digit = i;
            digitToBucketMap[i] = i;
        }

        for (i = 0; i < NUM_LINES; i++) {
            digit = (arr[i] >> shift) & 0xF;
            index = digitToBucketMap[digit];

            *(buckets[index].cur)++ = arr[i];

            if (buckets[index].cur == buckets[index].end) {
                buckets[firstEmptyBucket].digit = digit;
                digitToBucketMap[digit] = firstEmptyBucket++;
            }
        }

        index = 0;

        for (digit = 0; digit < NUM_DIGITS; digit++) {
            for (i = 0; i < NUM_BUCKETS; i++) {
                if (buckets[i].digit != digit) {
                    continue;
                }

                len = (int)(buckets[i].cur - buckets[i].arr);
                memcpy(arr + index, buckets[i].arr, len * sizeof(int));
                index += len;
            }
        }
    }
}

int main() {
    FILE *file;
    int *lArr, *rArr;
    int lNum, rNum, i, diff, res;
    buckets_t *buckets;

    file = fopen("1a.txt", "r");

    if (file == NULL) {
        fprintf(stderr, "Couldn't open 1a.txt\n");
        return EXIT_FAILURE;
    }

    lArr = malloc(NUM_LINES * sizeof(int));

    if (lArr == NULL) {
        fprintf(stderr, "Couldn't initialize array for left numbers\n");
        goto close_file;
    }

    rArr = malloc(NUM_LINES * sizeof(int));

    if (rArr == NULL) {
        fprintf(stderr, "Couldn't initialize array for right numbers\n");
        goto free_lArr;
    }

    for (i = 0; i < NUM_LINES; i++) {
        if (fscanf(file, "%d %d", &lNum, &rNum) == 2) {
            lArr[i] = lNum;
            rArr[i] = rNum;
        } else {
            fprintf(stderr, "Couldn't parse both numbers from line %d\n", i);
            goto free_rArr;
        }
    }

    buckets = malloc(NUM_BUCKETS * sizeof(buckets_t));

    if (buckets == NULL) {
        fprintf(stderr, "Couldn't allocate buckets\n");
        goto free_rArr;
    }

    for (i = 0; i < NUM_BUCKETS; i++) {
        buckets[i].arr = malloc(BUCKET_SIZE * sizeof(int));
        buckets[i].end = buckets[i].arr + BUCKET_SIZE;

        if (buckets[i].arr == NULL) {
            fprintf(stderr, "Couldn't allocate bucket array %d\n", i);
            goto free_buckets;
        }
    }

    /* Do actual sorting and difference calculating */
    radix_sort(buckets, lArr);
    radix_sort(buckets, rArr);

    for (i = 0; i < NUM_LINES; i++) {
        diff = lArr[i] - rArr[i];

        if (diff < 0) {
            diff = -diff;
        }

        res += diff;
    }

    printf("Final result: %d\n", res);

free_buckets:
    for (i = 0; i < NUM_BUCKETS; i++) {
        free(buckets[i].arr);
    }

    free(buckets);

free_rArr:
    free(rArr);
free_lArr:
    free(lArr);
close_file:
    fclose(file);

    return EXIT_SUCCESS;
}
