#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

struct ListNode {
	int data;
	ListNode* next;
	ListNode(int d) { data = d; next = NULL; }
};

ListNode* buildList(int n) {
    ListNode* head = new ListNode(0); // 哨兵结点
    ListNode* tail = head;
    for (int i = 0; i < n; i++) {
        int data;
        printf("请输入第 %d 个节点的数据: ", i+1);
        scanf("%d", &data);
        ListNode* newNode = new ListNode(data);
        tail->next = newNode;
        tail = newNode;
    }
    return head;
}

ListNode* findByNo(ListNode* head, int k) {
    //找链表中第k个结点，并返回指针
    if (k < 0) return NULL; //输入的k位置不合法
    ListNode* p = head; //令指针p指向哨位结点
    int i = 0;
    while (p != NULL && i < k) { //找第k个结点
        p = p->next;
        i++;
    }
    if(p == NULL) //没找到
		return NULL;
    return p;
}
ListNode* findByValue(ListNode* head, int n)
{
	ListNode* p = head->next; //跳过哨兵结点
    while(p != NULL && p->data != n)
		p = p->next;
	return p; //返回指针
}
ListNode* findPrev(ListNode* head, int n)
{
    ListNode* p = head; //令指针p指向哨位结点
    while(p->next != NULL && p->next->data != n)
        p = p->next;
    if(p->next == NULL) //没找到
		return NULL;
    return p; //返回指针
}
void destroyList(ListNode* head)
{
    if (head == NULL)
        return;

    ListNode* cur = head;
    while (cur != NULL)
    {
        ListNode* next = cur->next;
        delete cur;
        cur = next;
    }
}
int main() {
    int n, m, a;
    printf("请输入链表节点的数量: ");
    scanf("%d", &n);
    ListNode* list = buildList(n);
    printf("链表创建成功！\n");

    // 输出链表以验证
    ListNode* current = list->next; // 跳过哨兵结点
    printf("链表内容: ");
    while (current) {
        printf("%d -> ", current->data);
        current = current->next;
    }
    printf("NULL\n");

    printf("请输入要查找的节点位置 (1 到 %d): ", n);
    scanf("%d", &a);
    ListNode* nodeByNo = findByNo(list, a);
    if (nodeByNo != NULL) {
        printf("位置 %d 处的节点数据为: %d\n", a, nodeByNo->data);
    }
    else {
        printf("错误：不存在位置为 %d 的节点！\n", a);
    }

    printf("请输入要查找的节点值: ");
    scanf("%d", &m);
    ListNode* nodeByValue = findByValue(list, m);
    if (nodeByValue != NULL) {
        printf("值为 %d 的节点地址为: %p\n", m, nodeByValue);
    }
    else {
        printf("错误：不存在值为 %d 的节点！\n", m);
    }

    destroyList(list);
    printf("链表已销毁！\n");
    return 0;
}