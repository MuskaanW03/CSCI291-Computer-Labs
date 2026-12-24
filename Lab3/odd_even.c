#include <stdio.h>
#define MAX_SIZE 100

// Prints the array on one line
void print_array(const char *label, const int arr[], int size)
{
    printf("%s[", label);
    for (int i = 0; i < size; i++)
    {
        printf("%d", arr[i]);
        if (i < size - 1)
            printf(", ");
    }
    printf("]\n");
}

// Iterative single-pass partition
void partition_iterative(int arr[], int size)
{
    int left = 0;          /* moves right, looking for an even number   */
    int right = size - 1;  /* moves left, looking for an odd number     */
    int temp;

    while (left < right) {
        // arr[left] % 2 != 0 -> odd (also true for negative odds)
        while (left < right && arr[left] % 2 != 0)
            left++;

        // arr[right] % 2 == 0 -> even
        while (left < right && arr[right] % 2 == 0)
            right--;

        if (left < right){
            temp = arr[left];
            arr[left] = arr[right];
            arr[right] = temp;
            left++;
            right--;
        }
    }
}

// Recursive single-pass partition
void partition_recursive(int arr[], int left, int right) {
    int temp;

    // Base case
    if (left >= right)
        return;

    //Reduction 1: arr[left] is already odd -> advance left.
    if (arr[left] % 2 != 0) {
        partition_recursive(arr, left + 1, right);
        return;
    }

    // Reduction 2: arr[right] is already even -> retreat right
    if (arr[right] % 2 == 0) {
        partition_recursive(arr, left, right - 1);
        return;
    }

    // arr[left] is even and arr[right] is odd -> swap, then shrink both.
    temp = arr[left];
    arr[left] = arr[right];
    arr[right] = temp;
    partition_recursive(arr, left + 1, right - 1);
}

int main(void)
{
    // Test case 1: mixed values
    int a1[] = {12, 7, 4, 9, 2, 15, 8, 3};
    int n1 = sizeof(a1) / sizeof(a1[0]);

    // Test case 2: already partitioned
    int a2[] = {1, 3, 5, 2, 4, 6};
    int n2 = sizeof(a2) / sizeof(a2[0]);

    // Test case 3: all odd
    int a3[] = {1,3,5,7,9};
    int n3 = sizeof(a3) / sizeof(a3[0]);

    // Test case 4: all even
    int a4[] = {2,4,6,8,10};
    int n4 = sizeof(a4) / sizeof(a4[0]);

    // Test case 5: negatives/zero
    int a5[] = {-9,2,1,0,3};
    int n5 = sizeof(a5) / sizeof(a5[0]);

    // Test case 6: single element
    int a6[] = {1};
    int n6 = sizeof(a6) / sizeof(a6[0]);

    // Copies of the same inputs for the recursive version
    int r1[] = {12, 7, 4, 9, 2, 15, 8, 3};
    int r2[] = {1, 3, 5, 2, 4, 6};
    int r3[] = {1,3,5,7,9};
    int r4[] = {2,4,6,8,10};
    int r5[] = {-9,2,1,0,3};
    int r6[] = {1};

    printf("--- Test 1 : Mixed Elements ---\n");
    print_array("Original  : ", a1, n1);
    partition_iterative(a1, n1);
    print_array("Iterative : ", a1, n1);
    partition_recursive(r1, 0, n1 - 1);
    print_array("Recursive : ", r1, n1);
    printf("\n");

    printf("--- Test 2: Already Partitioned ---\n");
    print_array("Original  : ", a2, n2);
    partition_iterative(a2, n2);
    print_array("Iterative : ", a2, n2);
    partition_recursive(r2, 0, n2 - 1);
    print_array("Recursive : ", r2, n2);
    printf("\n");

    printf("--- Test 3 : All Odd ---\n");
    print_array("Original  : ", a3, n3);
    partition_iterative(a3, n3);
    print_array("Iterative : ", a3, n3);
    partition_recursive(r3, 0, n3 - 1);
    print_array("Recursive : ", r3, n3);
    printf("\n");

    printf("--- Test 4 : All Even ---\n");
    print_array("Original  : ", a4, n4);
    partition_iterative(a4, n4);
    print_array("Iterative : ", a4, n4);
    partition_recursive(r4, 0, n4 - 1);
    print_array("Recursive : ", r4, n4);
    printf("\n");

    printf("--- Test 5 : Negative / Zero Elements ---\n");
    print_array("Original  : ", a5, n5);
    partition_iterative(a5, n5);
    print_array("Iterative : ", a5, n5);
    partition_recursive(r5, 0, n5 - 1);
    print_array("Recursive : ", r5, n5);
    printf("\n");

    printf("--- Test 6 : Single Element ---\n");
    print_array("Original  : ", a6, n6);
    partition_iterative(a6, n6);
    print_array("Iterative : ", a6, n6);
    partition_recursive(r6, 0, n6 - 1);
    print_array("Recursive : ", r6, n6);
    printf("\n");

    return 0;
}