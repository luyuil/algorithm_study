#ifndef ARRAY_H
#define ARRAY_H

typedef struct{
    int* data;
    int  size;
    int  cap;
}MyArrayList;

MyArrayList* create_array(int cap);

void destroy_array(MyArrayList* arr);
void array_resize(MyArrayList* arr, int new_cap);
void array_addLast(MyArrayList* arr, int val);

#endif