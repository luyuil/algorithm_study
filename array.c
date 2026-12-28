// 静态数组的内容相对简单，这里主要是动态数组的实现和封装
#include "headfile.h"

#define ININ_CAP 1

// 创建动态数组
MyArrayList* create_array(int cap){
    MyArrayList* arr = (MyArrayList*)malloc(sizeof(MyArrayList));
    arr->data = (int*)malloc(sizeof(int)*cap);
    arr->size = 0;
    arr->cap = cap;
    return arr;
}

// 销毁动态数组
void destroy_array(MyArrayList* arr){
    free(arr->data);
    free(arr);
}

// 数组扩容
void array_resize(MyArrayList* arr, int new_cap){
    if(new_cap <= arr->cap){
        return;
    }

    int* temp = (int*)malloc(sizeof(int)*new_cap);
    for(int i = 0; i < arr->size; i++){
        temp[i] = arr->data[i];
    }
    free(arr->data);
    arr->data = temp;
    arr->cap = new_cap;
}

// 增
void array_addLast(MyArrayList* arr, int val){
    if(arr->size == arr->cap){
        array_resize(arr, arr->cap * 2);
    }
    arr->data[arr->size++] = val;
    arr->size++;
}
