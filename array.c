// 静态数组的内容相对简单，这里主要是动态数组的实现和封装
#include "headfile.h"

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

// 数组容量改变
void array_resize(MyArrayList* arr, int new_cap){
    if(new_cap <= 0 || new_cap < arr->size){
        fprintf(stderr, "error new_cap\n");
        exit(1);
    }

    if(new_cap == arr->cap){
        return;
    }

    int* temp = (int*)malloc(sizeof(int) * new_cap);
    if(temp == NULL){
        fprintf(stderr, "Out of memory\n");
        exit(1);
    }

    for(int i = 0; i < arr->size; i++){
        temp[i] = arr->data[i];
    }
    free(arr->data);
    arr->data = temp;
    arr->cap = new_cap;
}

// 缩容
static void array_shrinkIfNeeded(MyArrayList* arr){
    if(arr->cap > INIT_CAP && arr->size <= arr->cap / 4){
        int new_cap = arr->cap / 2;
        if(new_cap < INIT_CAP){
            new_cap = INIT_CAP;
        }
        array_resize(arr, new_cap);
    }
}

// 在数组末尾添加新元素
void array_addLast(MyArrayList* arr, int val){
    if(arr->size == arr->cap){
        int new_cap = (arr->cap == 0) ? INIT_CAP : arr->cap * 2;
        array_resize(arr, new_cap);
    }
    arr->data[arr->size] = val;
    arr->size++;
}

// 在数组开头添加新元素
void array_addFirst(MyArrayList* arr, int val){
    array_add(arr, 0, val);
}

// 指定位置插入新元素
void array_add(MyArrayList* arr, int index, int val){
    checkPositionIndex(arr, index);

    if(arr->size == arr->cap){
        int new_cap = (arr->cap == 0) ? INIT_CAP : arr->cap * 2;
        array_resize(arr, new_cap);
    }

    for(int i = arr->size - 1; i >= index; i --){
        arr->data[i+1] = arr->data[i];
    }

    arr->data[index] = val;
    arr->size ++;
}

// 删去数组里的最后一个元素
int array_removeLast(MyArrayList* arr){
    if(arr->size == 0){
        fprintf(stderr, "NoSuchElement\n");
        exit(1);
    }

    int del_val = arr->data[arr->size-1];
    arr->data[arr->size-1] = 0;
    arr->size --;

    array_shrinkIfNeeded(arr);

    return del_val;
}

// 删去数组里的第一个元素
int array_removeFirst(MyArrayList* arr){
    return array_remove(arr, 0);
}

// 删去指定位置里的元素
int array_remove(MyArrayList* arr, int index){
    checkElementIndex(arr, index);

    int del_val = arr->data[index];
    for(int i = index; i < arr->size - 1; i++){
        arr->data[i] = arr->data[i + 1];
    }
    arr->size--;
    arr->data[arr->size] = 0;

    array_shrinkIfNeeded(arr);

    return del_val;
}

// 得到指定索引的数据内容
int get_index(MyArrayList* arr, int index){
    checkElementIndex(arr, index);

    return arr->data[index];
}

// 修改指定索引的数据内容，并返回旧数据
int set_index(MyArrayList* arr, int index, int new_val){
    checkElementIndex(arr, index);

    int old_val = arr->data[index];
    arr->data[index] = new_val;

    return old_val; 
}

bool isElementIndex(MyArrayList* arr, int index){
    return index >= 0 && index < arr->size;
}

bool isPositionIndex(MyArrayList* arr, int index){
    return index >= 0 && index <= arr->size;
}

// 检查索引index的位置是否可以存放元素
void checkElementIndex(MyArrayList* arr, int index){
    if(! isElementIndex(arr, index)){
        fprintf(stderr, "Index: %d, Size: %d\n", index, arr->size);
        exit(1);
    }
}

// 检查索引index的位置是否可以添加元素
void checkPositionIndex(MyArrayList* arr, int index){
    if(! isPositionIndex(arr, index)){
        fprintf(stderr, "Index: %d, Size: %d\n", index, arr->size);
        exit(1);
    }
}