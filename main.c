#include "headfile.h"

int main()
{
    int array[] = {1,2,3,4,5,6};
    struct ListNode* head = array_to_list(array, 6);

    head = add_in_head(head, 0);
    head = add_in_tail(head, 7);
    head = add_in_index(head, 101, 4);
    head = remove_in_tail(head);

    // 遍历链表
    print_list(head);

    return 0;
}
