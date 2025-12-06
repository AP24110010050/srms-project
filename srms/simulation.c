#include <stdio.h>

void show(int arr[], int n) {
    printf("Array Elements: ");
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

int insert(int arr[], int n) {
    int p, val;
    printf("Enter position to insert: ");
    scanf("%d", &p);
    printf("Enter value: ");
    scanf("%d", &val);

    if (p < 1 || p > n + 1) {
        printf("Invalid position!\n");
        return n;
    }

    for (int i = n; i >= p; i--)
        arr[i] = arr[i - 1];

    arr[p - 1] = val;
    printf("Inserted successfully.\n");
    return n + 1;
}

int removeElement(int arr[], int n) {
    int p;
    printf("Enter position to delete: ");
    scanf("%d", &p);

    if (p < 1 || p > n) {
        printf("Invalid position!\n");
        return n;
    }

    for (int i = p - 1; i < n - 1; i++)
        arr[i] = arr[i + 1];

    printf("Deleted successfully.\n");
    return n - 1;
}

void find(int arr[], int n) {
    int x, flag = 0;
    printf("Enter value to search: ");
    scanf("%d", &x);

    for (int i = 0; i < n; i++) {
        if (arr[i] == x) {
            printf("Found at position %d\n", i + 1);
            flag = 1;
            break;
        }
    }

    if (!flag)
        printf("Value not found.\n");
}

void modify(int arr[], int n) {
    int p, v;
    printf("Enter position to update: ");
    scanf("%d", &p);

    if (p < 1 || p > n) {
        printf("Invalid position!\n");
        return;
    }

    printf("Enter new value: ");
    scanf("%d", &v);

    arr[p - 1] = v;
    printf("Updated successfully.\n");
}

void sortArray(int arr[], int n) {
    int tmp;
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (arr[i] > arr[j]) {
                tmp = arr[i];
                arr[i] = arr[j];
                arr[j] = tmp;
            }
        }
    }
    printf("Array sorted.\n");
}

int main() {
    int arr[100], n, c;

    printf("How many elements? ");
    scanf("%d", &n);

    printf("Enter %d values:\n", n);
    for (int i = 0; i < n; i++)
        scanf("%d", &arr[i]);

    do {
        printf("\n=== ARRAY MENU ===\n");
        printf("1. Display\n");
        printf("2. Insert\n");
        printf("3. Delete\n");
        printf("4. Search\n");
        printf("5. Update\n");
        printf("6. Sort\n");
        printf("7. Exit\n");
        printf("Choose option: ");
        scanf("%d", &c);

        switch (c) {
            case 1: show(arr, n); break;
            case 2: n = insert(arr, n); break;
            case 3: n = removeElement(arr, n); break;
            case 4: find(arr, n); break;
            case 5: modify(arr, n); break;
            case 6: sortArray(arr, n); break;
            case 7: printf("Closing program...\n"); break;
            default: printf("Invalid input.\n");
        }

    } while (c != 7);

    return 0;
}