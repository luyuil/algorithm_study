// 定义一个大小为 10 的静态数组
int arr[10];

// 数组初始化
void array_init(void)
{
    // 使用索引赋值
    arr[0] = 1;
    arr[1] = 2;

    // 使用索引取值
    int a = arr[0];

    // 使用循环初始化数组
    for(int i = 0; i < 4; i ++)
    {
        arr[i] = i;
    }
}

/*
    数组的增操作要分情况讨论
*/

// 1.空间足够，尾部添加元素，直接添加即可
void array_add_tail(void)
{
    arr[2] = 3; // 在尾部添加元素
}

// 2.空间足够，在中间添加元素，需要将后面的元素向后移动一位
void array_add_middle(int number)
{
    for(int i = 4; i > 2; i --)
    {
        arr[i] = arr[i -1];
    }

    arr[2] = number; // 在中间添加元素
}

// 3.空间不够，需要扩容数组, 在扩容的数组里就可以进行如上的添加操作了
void expansion_array(void)
{
    int* new_ar = (int*)calloc(20, sizeof(int));
    for(int i = 0; i < 10; i ++)
    {
        new_ar[i] = arr[i];
    }
}

/*
    删除元素
*/

// 1.删除末尾元素
void array_delete_tail(void)
{
    for(int i = 0; i <5; i++)
    {
        arr[i] = i;
    }

    // 删除末尾元素，常用-1代表删除
    arr[4] = -1;
}

// 2.删除中间元素
void array_delete_middle(void)
{
    for(int i = 0; i <5; i++)
    {
        arr[i] = i;
    }

    // 将后面的元素向前移动一位
    for(int i = 2; i < 4; i ++)
    {
        arr[i] = arr[i + 1];
    }

    // 删除末尾元素
    arr[4] = -1;
}

/*
    动态数组
*/

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// 默认初始容量
#define INIT_CAP 1

typedef struct {
    // 真正存储数据的底层数组
    int* data;
    // 记录当前元素个数
    int size;
    // 当前数组容量
    int cap;
} MyArrayList;

// 函数声明
MyArrayList* myArrayListCreate(int initCapacity);
void myArrayListFree(MyArrayList* list);
void resize(MyArrayList* list, int newCap);
bool isElementIndex(MyArrayList* list, int index);
bool isPositionIndex(MyArrayList* list, int index);
void checkElementIndex(MyArrayList* list, int index);
void checkPositionIndex(MyArrayList* list, int index);
void addLast(MyArrayList* list, int e);
void add(MyArrayList* list, int index, int e);
void addFirst(MyArrayList* list, int e);
int removeLast(MyArrayList* list);
int removeAt(MyArrayList* list, int index);
int removeFirst(MyArrayList* list);
int get(MyArrayList* list, int index);
int set(MyArrayList* list, int index, int element);
int size(MyArrayList* list);
bool isEmpty(MyArrayList* list);
void display(MyArrayList* list);

MyArrayList* myArrayListCreate(int initCapacity) {
    MyArrayList* list = (MyArrayList*)malloc(sizeof(MyArrayList));
    list->data = (int*)calloc(initCapacity, sizeof(int));
    list->size = 0;
    list->cap = initCapacity;
    return list;
}

void myArrayListFree(MyArrayList* list) {
    free(list->data);
    free(list);
}

// 增
void addLast(MyArrayList* list, int e) {
    // 看 data 数组容量够不够
    if (list->size == list->cap) {
        resize(list, 2 * list->cap);
    }
    // 在尾部插入元素
    list->data[list->size] = e;
    list->size++;
}

void add(MyArrayList* list, int index, int e) {
    // 检查索引越界
    checkPositionIndex(list, index);

    // 看 data 数组容量够不够
    if (list->size == list->cap) {
        resize(list, 2 * list->cap);
    }

    // 搬移数据 data[index..] -> data[index+1..]
    // 给新元素腾出位置
    for (int i = list->size - 1; i >= index; i--) {
        list->data[i + 1] = list->data[i];
    }

    // 插入新元素
    list->data[index] = e;

    list->size++;
}

void addFirst(MyArrayList* list, int e) {
    add(list, 0, e);
}

// 删
int removeLast(MyArrayList* list) {
    if (list->size == 0) {
        fprintf(stderr, "NoSuchElement\n");
        exit(1);
    }
    // 可以缩容，节约空间
    if (list->size == list->cap / 4) {
        resize(list, list->cap / 2);
    }

    int deletedVal = list->data[list->size - 1];
    // 删除最后一个元素
    list->data[list->size - 1] = 0;
    list->size--;

    return deletedVal;
}

int removeAt(MyArrayList* list, int index) {
    // 检查索引越界
    checkElementIndex(list, index);

    // 可以缩容，节约空间
    if (list->size == list->cap / 4) {
        resize(list, list->cap / 2);
    }

    int deletedVal = list->data[index];

    // 搬移数据 data[index+1..] -> data[index..]
    for (int i = index + 1; i < list->size; i++) {
        list->data[i - 1] = list->data[i];
    }

    list->data[list->size - 1] = 0;
    list->size--;

    return deletedVal;
}

int removeFirst(MyArrayList* list) {
    return removeAt(list, 0);
}

// 查
int get(MyArrayList* list, int index) {
    // 检查索引越界
    checkElementIndex(list, index);

    return list->data[index];
}

// 改
int set(MyArrayList* list, int index, int element) {
    // 检查索引越界
    checkElementIndex(list, index);
    // 修改数据
    int oldVal = list->data[index];
    list->data[index] = element;
    return oldVal;
}

// 工具方法
int size(MyArrayList* list) {
    return list->size;
}

bool isEmpty(MyArrayList* list) {
    return list->size == 0;
}

// 将 data 的容量改为 newCap
void resize(MyArrayList* list, int newCap) {
    int* temp = (int*)calloc(newCap, sizeof(int));

    for (int i = 0; i < list->size; i++) {
        temp[i] = list->data[i];
    }

    free(list->data);
    list->data = temp;
    list->cap = newCap;
}

bool isElementIndex(MyArrayList* list, int index) {
    return index >= 0 && index < list->size;
}

bool isPositionIndex(MyArrayList* list, int index) {
    return index >= 0 && index <= list->size;
}

// 检查 index 索引位置是否可以存在元素
void checkElementIndex(MyArrayList* list, int index) {
    if (!isElementIndex(list, index)) {
        fprintf(stderr, "Index: %d, Size: %d\n", index, list->size);
        exit(1);
    }
}

// 检查 index 索引位置是否可以添加元素
void checkPositionIndex(MyArrayList* list, int index) {
    if (!isPositionIndex(list, index)) {
        fprintf(stderr, "Index: %d, Size: %d\n", index, list->size);
        exit(1);
    }
}

void display(MyArrayList* list) {
    printf("size = %d cap = %d\n", list->size, list->cap);
    printf("[");
    for (int i = 0; i < list->cap; i++) {
        if (i > 0) printf(", ");
        printf("%d", list->data[i]);
    }
    printf("]\n");
}


int main() {
    // 初始容量设置为 3
    MyArrayList* arr = myArrayListCreate(3);

    // 添加 5 个元素
    for (int i = 1; i <= 5; i++) {
        addLast(arr, i);
    }

    removeAt(arr, 3);
    add(arr, 1, 9);
    addFirst(arr, 100);
    int val = removeLast(arr);

    for (int i = 0; i < size(arr); i++) {
        printf("%d\n", get(arr, i));
    }

    myArrayListFree(arr);
    return 0;
}