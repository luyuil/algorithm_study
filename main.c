#include "headfile.h"

int main()
{
    int cap;
    printf("Enter the capacity of the array: ");
    scanf("%d", &cap);

    MyArrayList* arr = create_array(cap);
    printf("Array created with capacity: %d\n", arr->cap);

    

    destroy_array(arr);
    return 0;
}
