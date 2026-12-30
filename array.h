#ifndef ARRAY_H
#define ARRAY_H

#define INIT_CAP 1

typedef struct{
    int* data;      // 储存数据
    int  size;      // 当前数组大小
    int  cap;       // 当前数组容量
}MyArrayList;

MyArrayList* create_array(int cap);

bool isElementIndex(MyArrayList* arr, int index);
bool isPositionIndex(MyArrayList* arr, int index);

void destroy_array(MyArrayList* arr);
void array_resize(MyArrayList* arr, int new_cap);
void array_addLast(MyArrayList* arr, int val);
void array_addFirst(MyArrayList* arr, int val);
void array_add(MyArrayList* arr, int index, int val);
int array_removeLast(MyArrayList* arr);
int array_removeFirst(MyArrayList* arr);
int array_remove(MyArrayList* arr, int index);
void checkElementIndex(MyArrayList* arr, int index);
void checkPositionIndex(MyArrayList* arr, int index);
int get_index(MyArrayList* arr, int index);
int set_index(MyArrayList* arr, int index, int new_val);

#endif