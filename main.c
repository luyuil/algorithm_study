#include "headfile.h"

int main()
{
    int cap;
    printf("Enter the capacity of the array: ");
    scanf("%d", &cap);
    MyArrayList* arr = create_array(cap);
    printf("Array created with capacity: %d\n", arr->cap);
    for(int i = 0; i < cap; i++){
        arr->data[i] = i;
    }
    for(int i = cap; i < cap+10; i++){
        array_addLast(arr, i);
        printf("the new element is added to the array: %d\n", arr->data[i]);
    }
    printf("Array created with capacity: %d\n", arr->cap);
    destroy_array(arr);
    printf("Array created with capacity: %d\n", arr->cap);
    return 0;
}
