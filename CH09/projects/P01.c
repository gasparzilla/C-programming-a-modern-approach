#include <stdio.h>

// prototypes
void selection_sort(int [], int);
void print_arr(int [], int);

// selection sort
void selection_sort(int array[], int len){
    if (len == 1) return;

    int max_i = 0;
    for(int i = 1; i < len; i++){
        if (array[max_i] < array[i]) max_i = i;
    }
    int temp = array[len-1];
    array[len-1] = array[max_i];
    array[max_i] = temp;

    selection_sort(array, len-1);
}

// printing formatted arrays
void print_arr(int array[], int len){
    printf("array = [");
    for (int i = 0; i < len-1; i++){
        printf("%d, ", array[i]);
    }
    printf("%d]\n", array[len-1]);
}

int main(){
    char x = ' ';
    int len = 0;
    int arr[99];

    // read integers until a newline
    printf("Enter integers for an array:");
    scanf("%d", &arr[len]);
    len++;
    while(((x = getchar()) != '\n') && (len < 99)){
        scanf("%d", &arr[len]);
        len++;
    }

    printf("You entered the following array:\n");
    print_arr(arr, len);

    printf("The sorted array is:\n");
    selection_sort(arr, len);
    print_arr(arr, len);

    return 0;
}
