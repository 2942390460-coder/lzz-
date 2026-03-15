#include <stdio.h>
#include <stdlib.h>

// 链表节点结构定义
typedef struct Node {
    int data;           // 存储集合元素
    struct Node *next;  // 指向下一节点的指针
} Node, *LinkedList;

// 初始化空链表（仅含头节点）
LinkedList initList() {
    Node *head = (Node *)malloc(sizeof(Node));
    if (head == NULL) {
        printf("内存分配失败！\n");
        exit(1);
    }
    head->next = NULL;
    return head;
}

// 向有序链表中插入元素（保证无重复、递增有序）
void insertNode(LinkedList head, int data) {
    Node *p = head;
    // 查找插入位置（找到第一个大于data的节点的前驱）
    while (p->next != NULL && p->next->data < data) {
        p = p->next;
    }
    // 若元素已存在，直接返回
    if (p->next != NULL && p->next->data == data) {
        return;
    }
    // 插入新节点
    Node *newNode = (Node *)malloc(sizeof(Node));
    if (newNode == NULL) {
        printf("内存分配失败！\n");
        exit(1);
    }
    newNode->data = data;
    newNode->next = p->next;
    p->next = newNode;
}

// 打印链表元素
void printList(LinkedList head) {
    Node *p = head->next;
    if (p == NULL) {
        printf("集合为空\n");
        return;
    }
    while (p != NULL) {
        printf("%d ", p->data);
        p = p->next;
    }
    printf("\n");
}

// 释放链表内存
void freeList(LinkedList head) {
    Node *p = head;
    Node *q;
    while (p != NULL) {
        q = p;
        p = p->next;
        free(q);
    }
}

// 求两个有序链表的并集
LinkedList unionSet(LinkedList A, LinkedList B) {
    LinkedList C = initList();
    Node *p = A->next;
    Node *q = B->next;
    
    while (p != NULL && q != NULL) {
        if (p->data < q->data) {
            insertNode(C, p->data);
            p = p->next;
        } else if (p->data > q->data) {
            insertNode(C, q->data);
            q = q->next;
        } else {
            insertNode(C, p->data);
            p = p->next;
            q = q->next;
        }
    }
    // 处理A中剩余元素
    while (p != NULL) {
        insertNode(C, p->data);
        p = p->next;
    }
    // 处理B中剩余元素
    while (q != NULL) {
        insertNode(C, q->data);
        q = q->next;
    }
    return C;
}

// 求两个有序链表的交集
LinkedList intersectSet(LinkedList A, LinkedList B) {
    LinkedList C = initList();
    Node *p = A->next;
    Node *q = B->next;
    
    while (p != NULL && q != NULL) {
        if (p->data < q->data) {
            p = p->next;
        } else if (p->data > q->data) {
            q = q->next;
        } else {
            insertNode(C, p->data);
            p = p->next;
            q = q->next;
        }
    }
    return C;
}

// 求两个有序链表的差集（A - B）
LinkedList differenceSet(LinkedList A, LinkedList B) {
    LinkedList C = initList();
    Node *p = A->next;
    Node *q = B->next;
    
    while (p != NULL && q != NULL) {
        if (p->data < q->data) {
            insertNode(C, p->data);
            p = p->next;
        } else if (p->data > q->data) {
            q = q->next;
        } else {
            p = p->next;
            q = q->next;
        }
    }
    // 处理A中剩余元素
    while (p != NULL) {
        insertNode(C, p->data);
        p = p->next;
    }
    return C;
}

// 主函数：测试集合运算
int main() {
    // 初始化两个集合A和B
    LinkedList A = initList();
    LinkedList B = initList();
    
    // 向集合A中插入元素
    insertNode(A, 1);
    insertNode(A, 3);
    insertNode(A, 5);
    insertNode(A, 7);
    printf("集合A: ");
    printList(A);
    
    // 向集合B中插入元素
    insertNode(B, 2);
    insertNode(B, 3);
    insertNode(B, 6);
    insertNode(B, 7);
    printf("集合B: ");
    printList(B);
    
    // 求并集
    LinkedList unionRes = unionSet(A, B);
    printf("A∪B: ");
    printList(unionRes);
    
    // 求交集
    LinkedList intersectRes = intersectSet(A, B);
    printf("A∩B: ");
    printList(intersectRes);
    
    // 求差集（A-B）
    LinkedList differenceRes = differenceSet(A, B);
    printf("A-B: ");
    printList(differenceRes);
    
    // 释放内存
    freeList(A);
    freeList(B);
    freeList(unionRes);
    freeList(intersectRes);
    freeList(differenceRes);
    
    return 0;
}