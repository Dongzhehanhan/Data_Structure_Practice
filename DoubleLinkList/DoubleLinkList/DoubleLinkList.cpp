#define _CRT_SECURE_NO_WARNINGS
#include <cstdio>
#include <iostream>

struct ListNode {
    int data;
    ListNode* prev;
    ListNode* next;
    ListNode(int d) { data = d; prev = next = NULL; }
};

void insertTail(ListNode* (&tail), int val) {
    ListNode* p = new ListNode(val);
    p->prev = tail;
    tail->next = p;
    tail = p;
}

ListNode* buildList(int n) {
    if (n == 0)
        return NULL;
    ListNode* head = new ListNode(0);//哨兵节点,方便创建，后续删除。
    ListNode* tail = head;

    for (int i = 1; i <= n; i++)
    {
        int val;
        printf("Please input the value of the Node %d:", i);
        scanf("%d", &val);
        insertTail(tail, val);
    }
    ListNode* realHead = head->next;
    realHead->prev = NULL;
    delete head;
    return realHead;

}

void printList(ListNode* head) {
    if (head == nullptr) {
        printf("Empty List!");
        return;
    }
    ListNode* p = head;
    printf("Print from head:");
    while (p != nullptr)
    {
        printf("%d", p->data);
        if (p->next != nullptr)
            printf(" ");
        p = p->next;
    }
    printf("\n");

    p = head;
    while (p->next != nullptr)
    {
        p = p->next;
    }
    printf("Print from tail:");
    while (p != nullptr)
    {
        printf("%d", p->data);
        if (p->prev != nullptr)
            printf(" ");
        p = p->prev;
    }
    printf("\n");
}

void destroyList(ListNode* (&head)) {
    ListNode* cur = head;
    ListNode* _next = nullptr;
    while (cur != nullptr)
    {
        _next = cur->next;
        delete cur;
        cur = _next;
    }
    head = nullptr;
    printf("LOL,dude!");
}

void deleteNodebyPosition(ListNode* (&head), int position) 
{
    if (head == nullptr || position < 1) {
        printf("Invalid position or empty list!\n");
        return;
    }
    ListNode* cur = head;
    int index = 1;
    while (cur != nullptr && index < position) {
        cur = cur->next;
        index++;
    }
    if (cur == nullptr) {
        printf("Position exceeds list length!\n");
        return;
    }
    if (cur->prev != nullptr) {
        cur->prev->next = cur->next;
    }
    else {
        head = cur->next; // Deleting the head node
    }
    if (cur->next != nullptr) {
        cur->next->prev = cur->prev;
    }
    delete cur;
    printf("Node at position %d deleted.\n", position);
}
int main() {
    int length;
    printf("Please input the length of Doublelinked List:");
    scanf("%d", &length);
    ListNode* head = buildList(length);
    printList(head);
    destroyList(head);
    return 0;
}