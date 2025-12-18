#include <stdio.h>
#include <stdbool.h>

bool is_sorted_ascending(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        if (arr[i] > arr[i + 1]) {
            return false;
        }
    }
    return true;
}

bool is_sorted_descending(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        if (arr[i] < arr[i + 1]) {
            return false;
        }
    }
    return true;
}

void check_and_print(int arr[], int n) {
    printf("Array: { ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("}\n");

    bool asc = is_sorted_ascending(arr, n);
    bool desc = is_sorted_descending(arr, n);

    if (asc && desc) {
        printf("Status: Sorted (Constant values)\n");
    } else if (asc) {
        printf("Status: Sorted (Ascending)\n");
    } else if (desc) {
        printf("Status: Sorted (Descending)\n");
    } else {
        printf("Status: Unsorted\n");
    }
    printf("--------------------------------\n");
}

int main() {
    int arr1[] = {1, 2, 3, 4, 5};
    int arr2[] = {10, 8, 6, 4, 2};
    int arr3[] = {1, 3, 2, 4, 5};
    int arr4[] = {5, 5, 5, 5};
    int arr5[] = {42};

    check_and_print(arr1, 5);
    check_and_print(arr2, 5);
    check_and_print(arr3, 5);
    check_and_print(arr4, 4);
    check_and_print(arr5, 1);

    return 0;
}