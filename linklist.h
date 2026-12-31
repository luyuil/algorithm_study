#ifndef LINKLIST_H
#define LINKLIST_H

// 创建单链表节点
typedef struct ListNode{
    int val;
    struct ListNode* next;
} ListNode;

void distroy_link(ListNode* head);
ListNode* array_to_list(int* arr, int arr_size);
void print_list(ListNode* head);
ListNode* add_in_head(ListNode* head, int val);
ListNode* add_in_tail(ListNode* head, int val);
ListNode* add_in_index(ListNode* head, int val, int index);
ListNode* remove_in_head(ListNode* head);
ListNode* remove_in_tail(ListNode* head);
ListNode* remove_in_index(ListNode* head, int index);

typedef struct DoublyListNode{
    int val;
    struct DoublyListNode* prev;
    struct DoublyListNode* next;
}DoublyListNode;


#endif