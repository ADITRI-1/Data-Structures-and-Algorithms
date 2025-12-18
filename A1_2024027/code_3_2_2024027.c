#include <stdio.h>
int lastRemainingRecursive(int n, int diff, int direction, int start) {
    if (n == 1) {
        return start;
    }
    if (n % 2 == 1 || direction == 0) {
        start += diff;
    }
    return lastRemainingRecursive(n / 2, diff * 2, !direction, start);
}
int lastRemaining(int n) {
    return lastRemainingRecursive(n, 1, 0, 1);
}
int main() {
    int n;
    printf("Enter the number of citizens: ");
    scanf("%d", &n);
    int lastPosition = lastRemaining(n);
    printf("The position of the last remaining citizen is: %d\n", lastPosition);
    return 0;
}