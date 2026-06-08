#include "linked_list.h"
#include <stdlib.h>

/**
 * 创建新节点（内部辅助函数）
 */
static ListNode *create_node(void *data) {
    ListNode *node = (ListNode *)malloc(sizeof(ListNode));
    if (!node) return NULL;
    node->data = data;
    node->prev = node->next = NULL;
    return node;
}

/**
 * 在 pos 节点之前插入新节点（内部辅助函数）
 * pos 为哨兵节点时等价于尾部插入
 * pos 为 sentinel.next 时等价于头部插入
 */
static void insert_before(LinkedList *list, ListNode *pos, ListNode *node) {
    node->prev = pos->prev;
    node->next = pos;
    pos->prev->next = node;
    pos->prev = node;
    list->size++;
}

/**
 * 摘除指定节点（内部辅助函数），返回被摘除节点的 data
 * 不允许摘除哨兵节点
 */
static void *detach_node(LinkedList *list, ListNode *node) {
    if (node == &list->sentinel) return NULL;
    node->prev->next = node->next;
    node->next->prev = node->prev;
    list->size--;
    void *data = node->data;
    free(node);
    return data;
}

// ========== 公开 API ==========

LinkedList *ll_create(void) {
    LinkedList *list = (LinkedList *)malloc(sizeof(LinkedList));
    if (!list) return NULL;

    /* 哨兵节点自环：空链表时，哨兵的前驱和后继都指向自己 */
    list->sentinel.prev = &list->sentinel;
    list->sentinel.next = &list->sentinel;
    list->sentinel.data = NULL;
    list->size = 0;
    return list;
}

void ll_destroy(LinkedList *list, void (*destroy_data)(void *)) {
    if (!list) return;

    /* 遍历释放所有有效节点 */
    ListNode *cur = list->sentinel.next;
    while (cur != &list->sentinel) {
        ListNode *next = cur->next;
        if (destroy_data) {
            destroy_data(cur->data);
        }
        free(cur);
        cur = next;
    }
    free(list);
}

ListNode *ll_push_front(LinkedList *list, void *data) {
    ListNode *node = create_node(data);
    if (!node) return NULL;
    /* 在 sentinel.next（第一个有效节点）之前插入 */
    insert_before(list, list->sentinel.next, node);
    return node;
}

ListNode *ll_push_back(LinkedList *list, void *data) {
    ListNode *node = create_node(data);
    if (!node) return NULL;
    /* 在哨兵节点之前插入 = 在最后一个节点之后插入 */
    insert_before(list, &list->sentinel, node);
    return node;
}

void *ll_pop_front(LinkedList *list) {
    if (ll_empty(list)) return NULL;
    return detach_node(list, list->sentinel.next);
}

void *ll_pop_back(LinkedList *list) {
    if (ll_empty(list)) return NULL;
    return detach_node(list, list->sentinel.prev);
}

void *ll_remove(LinkedList *list, ListNode *node) {
    return detach_node(list, node);
}

ListNode *ll_front(const LinkedList *list) {
    if (ll_empty(list)) return NULL;
    return list->sentinel.next;
}

ListNode *ll_back(const LinkedList *list) {
    if (ll_empty(list)) return NULL;
    return list->sentinel.prev;
}

ListNode *ll_begin(LinkedList *list) {
    return list->sentinel.next;
}

ListNode *ll_end(LinkedList *list) {
    return &list->sentinel;
}

size_t ll_size(const LinkedList *list) {
    return list->size;
}

int ll_empty(const LinkedList *list) {
    return list->size == 0;
}
