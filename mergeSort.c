
#include <stdio.h>

// Merge two sorted halves
void merge(int arr[], int low, int mid, int high) {

    int temp[100];
    int i = low;
    int j = mid + 1;
    int k = 0;

    // Compare and merge elements
    while (i <= mid && j <= high) {

        if (arr[i] <= arr[j]) {
            temp[k++] = arr[i++];
        }
        else {
            temp[k++] = arr[j++];
        }
    }

    // Copy remaining left elements
    while (i <= mid) {
        temp[k++] = arr[i++];
    }

    // Copy remaining right elements
    while (j <= high) {
        temp[k++] = arr[j++];
    }

    // Copy back to original array
    for (i = 0; i < k; i++) {
        arr[low + i] = temp[i];
    }
}

// Merge Sort function
void mergeSort(int arr[], int low, int high) {

    if (low < high) {

        int mid = (low + high) / 2;

        // Divide left half
        mergeSort(arr, low, mid);

        // Divide right half
        mergeSort(arr, mid + 1, high);

        // Merge both halves
        merge(arr, low, mid, high);
    }
}

int main() {

    int n;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    if (n <= 0 || n > 100) {
        printf("Invalid number of elements.");
        return 0;
    }

    int arr[100];

    printf("Enter elements: ");

    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    mergeSort(arr, 0, n - 1);

    printf("Sorted array: ");

    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }

    return 0;
}
