#ifndef LINKLIST_H
#define LINKLIST_H

// 创建单链表节点
typedef struct ListNode{
    int val;
    struct ListNode* next;
} ListNode;

typedef struct{
    ListNode* head;   // 指向第一个节点；空链表为 NULL
    int size;         // 节点个数
} SLinkedList;

SLinkedList* create_singlelink(void);
void distroy_link(SLinkedList* list);
ListNode* array_to_list(int* arr, int arr_size);
void print_list(ListNode* head);
ListNode* add_in_head(ListNode* head, int val);
ListNode* add_in_tail(ListNode* head, int val);
ListNode* add_in_index(ListNode* head, int val, int index);
ListNode* remove_in_head(ListNode* head);
ListNode* remove_in_tail(ListNode* head);
ListNode* remove_in_index(ListNode* head, int index);


#endif