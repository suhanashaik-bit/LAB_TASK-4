#include <stdio.h>
#include <stdlib.h>

#define N 10  
void insertionSort(float arr[], int n) {
    for (int i = 1; i < n; i++) {
        float key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}
void bucketSort(float arr[], int n) {
    int i, j, index;
    int bucketCount = n;
    float** buckets = (float**)malloc(bucketCount * sizeof(float*));
    int* bucketSizes = (int*)calloc(bucketCount, sizeof(int));

    for (i = 0; i < bucketCount; i++) {
        buckets[i] = (float*)malloc(n * sizeof(float)); // max size = n
    }

    for (i = 0; i < n; i++) {
        index = (int)(arr[i] * bucketCount);
        buckets[index][bucketSizes[index]++] = arr[i];
    }

  
    for (i = 0; i < bucketCount; i++) {
        insertionSort(buckets[i], bucketSizes[i]);
    }

   
    int k = 0;
    for (i = 0; i < bucketCount; i++) {
        for (j = 0; j < bucketSizes[i]; j++) {
            arr[k++] = buckets[i][j];
        }
    }

    // Free memory
    for (i = 0; i < bucketCount; i++) {
        free(buckets[i]);
    }
    free(buckets);
    free(bucketSizes);
}


int main() {
    float arr[N] = {0.23, 0.45, 0.12, 0.9, 0.34, 0.87, 0.5, 0.76, 0.11, 0.67};
    
    printf("Original array:\n");
    for (int i = 0; i < N; i++) {
        printf("%.2f ", arr[i]);
    }

    bucketSort(arr, N);

    printf("\n\nSorted array:\n");
    for (int i = 0; i < N; i++) {
        printf("%.2f ", arr[i]);
    }

    return 0;
}
