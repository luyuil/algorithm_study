// 单链表和双链表以及部分操作
// 单链表就是ListNode 双链表是DoublyListNode
#include "headfile.h"

// 销毁链表
ListNode* destroy_link(ListNode* head){
    ListNode* cur = head;
    while(cur != NULL){
        ListNode* next = cur->next;
        free(cur);
        cur = next;
    }
    return NULL;
}

// 数组转换链表
ListNode* array_to_list(int* arr, int arr_size){
    if(arr == NULL || arr_size == 0){
        return NULL;
    }

    ListNode* head = (ListNode*)malloc(sizeof(ListNode));
    head->val = arr[0];
    head->next = NULL;
    ListNode* cur = head;
    for(int i = 1; i < arr_size; i ++){
        cur->next = (ListNode*)malloc(sizeof(ListNode));
        cur->next->val = arr[i];
        cur->next->next = NULL;
        cur = cur->next;
    }
    return head;
}

// 遍历打印链表
void print_list(ListNode* head){
    for(ListNode* p = head; p != NULL; p = p->next){
        printf("%d\n", p->val);
    }
}

// 添加新数据作为头指针
ListNode* add_in_head(ListNode* head, int val){
    ListNode* new_node = (ListNode*)malloc(sizeof(ListNode));
    new_node->val = val;
    new_node->next = head;
    head = new_node;
    return head;
}

// 添加新数据作为尾指针
ListNode* add_in_tail(ListNode* head, int val){
    ListNode* p = head;
    while(p->next != NULL){
        p = p->next;
    }
    p->next = (ListNode*)malloc(sizeof(ListNode));
    p->next->val = val;
    p->next->next = NULL;
    return head;
}

// 在第index个节点插入新节点
ListNode* add_in_index(ListNode* head, int val, int index){
    ListNode* p = head;
    for(int i = 1; i < index-1; i ++){
        p = p->next;
    }

    ListNode* new_node = (ListNode*)malloc(sizeof(ListNode));
    new_node->val = val;
    new_node->next = p->next;

    p->next = new_node;
    return head;
}

// 删除头指针
ListNode* remove_in_head(ListNode* head){
    if(head == NULL){
        return NULL;
    }

    ListNode* temp = head;
    head = temp->next;
    free(temp);
    return head;
}

// 删除尾指针
ListNode* remove_in_tail(ListNode* head){
    if(head == NULL){
        return NULL;
    }
    if(head->next == NULL){
        free(head);
        return NULL;
    }

    ListNode* p = head;
    while(p->next->next != NULL){
        p = p->next;
    }

    ListNode* temp = p->next;
    p->next = NULL;
    free(temp);
    return head;
}

// 删除第index个节点
ListNode* remove_in_index(ListNode* head, int index){
    if(head == NULL || index < 1){
        fprintf(stderr, "Invalid index\n");
        exit(1);
    }

    if(index == 1){
        return remove_in_head(head);
    }

    ListNode* p = head;
    for(int i = 1; i < index-1; i ++){
        p = p->next;
    }

    ListNode* temp = p->next;
    p->next = temp->next;
    free(temp);
    return head;
}
