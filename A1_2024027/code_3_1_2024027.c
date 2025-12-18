#include <stdio.h>
int findFirst(int arr[], int n, int target) {
    int start = 0, end = n - 1, first = -1;
    while (start <= end) {
        int mid = start + (end - start) / 2;
        if (arr[mid] == target) {
            first = mid;
            end = mid - 1;
        } else if (arr[mid] < target) {
            start = mid + 1;
        } else {
            end = mid - 1;
        }
    }
    return first;
}
int findLast(int arr[], int n, int target) {
    int start = 0, end = n - 1, last = -1;
    while (start <= end) {
        int mid = start + (end - start) / 2;
        if (arr[mid] == target) {
            last = mid;
            start = mid + 1;
        } else if (arr[mid] < target) {
            start = mid + 1;
        } else {
            end = mid - 1;
        }
    }
    return last;
}

int main() {
    int n;
    printf("Enter the size of the array: ");
    scanf("%d", &n);
    int arr[n];
    printf("Enter the sorted array:\n");
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }
    int target;
    printf("Enter the identifier to search: ");
    scanf("%d", &target);
    int first = findFirst(arr, n, target);
    int last = findLast(arr, n, target);
    if (first == -1 || last == -1) {
        printf("Identifier not found: [-1, -1]\n");
    } else {
        printf("Identifier found at indices: [%d, %d]\n", first, last);
    }
    return 0;
}
