#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>


double f(double x) {
    return x * x * x - x - 2;
}

void print_array(int arr[], int n) {
    for (int i = 0; i < n; i++) printf("%d ", arr[i]);
    printf("\n");
}

void swap(int* a, int* b) {
    int t = *a; *a = *b; *b = t;
}

void generate_array(int arr[], int n) {
    for(int i=0; i<n; i++) arr[i] = rand() % 100;
    printf("Generated array: ");
    print_array(arr, n);
}


long long fib_tail(int n, long long a, long long b) {
    if (n == 0) return a;
    return fib_tail(n - 1, b, a + b);
}

void insertion_sort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = key;
    }
}

void selection_sort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++)
            if (arr[j] < arr[min_idx]) min_idx = j;
        swap(&arr[min_idx], &arr[i]);
    }
}

int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = (low - 1);
    for (int j = low; j <= high - 1; j++) {
        if (arr[j] < pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return (i + 1);
}

void quick_sort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quick_sort(arr, low, pi - 1);
        quick_sort(arr, pi + 1, high);
    }
}

void quick_sort_tail(int arr[], int low, int high) {
    while (low < high) {
        int pi = partition(arr, low, high);

        if (pi - low < high - pi) {
            quick_sort_tail(arr, low, pi - 1);
            low = pi + 1;
        } else {
            quick_sort_tail(arr, pi + 1, high);
            high = pi - 1;
        }
    }
}


void merge(int arr[], int l, int m, int r) {
    int i, j, k;
    int n1 = m - l + 1;
    int n2 = r - m;
    int L[n1], R[n2];

    for (i = 0; i < n1; i++) L[i] = arr[l + i];
    for (j = 0; j < n2; j++) R[j] = arr[m + 1 + j];

    i = 0; j = 0; k = l;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) arr[k++] = L[i++];
        else arr[k++] = R[j++];
    }
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
}

void merge_sort(int arr[], int l, int r) {
    if (l < r) {
        int m = l + (r - l) / 2;
        merge_sort(arr, l, m);
        merge_sort(arr, m + 1, r);
        merge(arr, l, m, r);
    }
}


void merge_two_arrays() {
    int n1 = 5, n2 = 5;
    int a1[] = {1, 3, 5, 7, 9};
    int a2[] = {2, 4, 6, 8, 10};
    int res[10];

    printf("Array 1: "); print_array(a1, n1);
    printf("Array 2: "); print_array(a2, n2);

    int i = 0, j = 0, k = 0;
    while(i < n1 && j < n2) {
        if(a1[i] < a2[j]) res[k++] = a1[i++];
        else res[k++] = a2[j++];
    }
    while(i < n1) res[k++] = a1[i++];
    while(j < n2) res[k++] = a2[j++];

    printf("Merged: "); print_array(res, n1+n2);
}


void bisection_iter(double a, double b, double eps) {
    double x;
    if (f(a) * f(b) >= 0) { printf("Invalid interval\n"); return; }

    int step = 0;
    do {
        x = (a + b) / 2.0;
        if (f(x) == 0.0) break;

        if (f(a) * f(x) < 0) b = x;
        else a = x;
        step++;
    } while (fabs(b - a) > eps);
    printf("[Iterative] Root: %lf (steps: %d)\n", x, step);
}

void bisection_rec(double a, double b, double eps, int step) {
    double x = (a + b) / 2.0;
    if (fabs(b - a) <= eps || f(x) == 0.0) {
        printf("[Recursive] Root: %lf (steps: %d)\n", x, step);
        return;
    }
    if (f(a) * f(x) < 0) bisection_rec(a, x, eps, step + 1);
    else bisection_rec(x, b, eps, step + 1);
}


void secant_iter(double a, double b, double eps) {
    double x1 = a, x2 = b, x, x0;
    int step = 0;


    do {
        x0 = x2;
        if (fabs(f(x2) - f(x1)) < 1e-9) break;

        x = x1 - f(x1) * (x2 - x1) / (f(x2) - f(x1));

        if (f(x1) * f(x) < 0) x2 = x;
        else x1 = x;

        step++;
    } while (fabs(x - x0) > eps && step < 1000);

    printf("[Iterative] Root: %lf (steps: %d)\n", x, step);
}

void secant_rec(double x1, double x2, double eps, int step) {
    if (fabs(f(x2) - f(x1)) < 1e-9) {
         printf("[Recursive] Error: Division by zero\n"); return;
    }

    double x = x1 - f(x1) * (x2 - x1) / (f(x2) - f(x1));

    if (fabs(x - x2) <= eps || f(x) == 0.0) {
        printf("[Recursive] Root: %lf (steps: %d)\n", x, step);
        return;
    }

    if (step > 1000) return;

    if (f(x1) * f(x) < 0) secant_rec(x1, x, eps, step + 1);
    else secant_rec(x, x2, eps, step + 1);
}

int main() {
    srand(time(NULL));
    int choice;
    int n, *arr;
    double a, b, eps = 0.0001;

    while (1) {
        printf("\n================ MENU ================\n");
        printf("1. Fibonacci (Tail Recursion)\n");
        printf("2. Quick Sort (Direct vs Tail)\n");
        printf("3. Insertion Sort\n");
        printf("4. Selection Sort\n");
        printf("5. Merge two sorted arrays\n");
        printf("6. Merge Sort\n");
        printf("7. Bisection Method (Roots)\n");
        printf("8. Secant Method (Roots) - Fig 5.13\n");
        printf("0. Exit\n");
        printf("Select task: ");
        scanf("%d", &choice);

        if (choice == 0) break;

        if (choice == 2 || choice == 3 || choice == 4 || choice == 6) {
            printf("Enter array size: ");
            scanf("%d", &n);
            arr = (int*)malloc(n * sizeof(int));
            generate_array(arr, n);
        }

        switch (choice) {
            case 1:
                printf("Enter N for Fibonacci: ");
                scanf("%d", &n);
                printf("Fib(%d) = %lld\n", n, fib_tail(n, 0, 1));
                break;
            case 2:
                {
                    int *arr2 = (int*)malloc(n * sizeof(int));
                    for(int i=0; i<n; i++) arr2[i] = arr[i];

                    printf("\n--- Direct Recursion ---\n");
                    quick_sort(arr, 0, n - 1);
                    print_array(arr, n);

                    printf("\n--- Tail Recursion Opt ---\n");
                    quick_sort_tail(arr2, 0, n - 1);
                    print_array(arr2, n);
                    free(arr2);
                }
                break;
            case 3:
                insertion_sort(arr, n);
                printf("Sorted: "); print_array(arr, n);
                break;
            case 4:
                selection_sort(arr, n);
                printf("Sorted: "); print_array(arr, n);
                break;
            case 5:
                merge_two_arrays();
                break;
            case 6:
                merge_sort(arr, 0, n - 1);
                printf("Sorted: "); print_array(arr, n);
                break;
            case 7:
                printf("Eq: x^3 - x - 2 = 0. Enter interval [a, b] (e.g., 1 2): ");
                scanf("%lf %lf", &a, &b);
                bisection_iter(a, b, eps);
                if (f(a)*f(b) < 0) bisection_rec(a, b, eps, 0);
                break;
            case 8:
                printf("Eq: x^3 - x - 2 = 0. Enter interval [a, b] (e.g., 1 2): ");
                scanf("%lf %lf", &a, &b);
                secant_iter(a, b, eps);
                secant_rec(a, b, eps, 0);
                break;
            default:
                printf("Invalid choice!\n");
        }

        if (choice == 2 || choice == 3 || choice == 4 || choice == 6) {
            free(arr);
        }

        printf("\nPress Enter to continue...");
        getchar(); getchar();
    }
    return 0;
}
