#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * 双向循环链表节点
 * prev: 指向前驱节点
 * next: 指向后继节点
 * data: 泛型数据指针
 */
typedef struct ListNode {
    struct ListNode *prev;
    struct ListNode *next;
    void *data;
} ListNode;

/**
 * 双向循环链表（哨兵节点实现）
 *
 * 设计说明：
 * - 使用哨兵（dummy）节点简化边界处理
 * - sentinel.next 始终指向第一个有效节点（空表时指向自己）
 * - sentinel.prev 始终指向最后一个有效节点（空表时指向自己）
 * - 空表判定：sentinel.next == sentinel.prev == &sentinel
 *
 * 遍历方式：
 *   for (ListNode *p = ll_begin(list); p != ll_end(list); p = p->next)
 *       process(p->data);
 */
typedef struct {
    ListNode sentinel;
    size_t size;
} LinkedList;

/**
 * 创建空链表
 * 返回值：成功返回链表指针，失败返回 NULL
 */
LinkedList *ll_create(void);

/**
 * 销毁链表
 * list:        待销毁的链表
 * destroy_data: 数据销毁回调（可传 NULL，不释放 data）
 */
void ll_destroy(LinkedList *list, void (*destroy_data)(void *));

/**
 * 头部插入
 * 返回值：成功返回插入的节点指针，失败返回 NULL
 */
ListNode *ll_push_front(LinkedList *list, void *data);

/**
 * 尾部插入
 * 返回值：成功返回插入的节点指针，失败返回 NULL
 */
ListNode *ll_push_back(LinkedList *list, void *data);

/**
 * 删除头部节点并返回其 data
 * 链表为空时返回 NULL
 */
void *ll_pop_front(LinkedList *list);

/**
 * 删除尾部节点并返回其 data
 * 链表为空时返回 NULL
 */
void *ll_pop_back(LinkedList *list);

/**
 * 删除指定节点并返回其 data
 * 不能删除哨兵节点
 */
void *ll_remove(LinkedList *list, ListNode *node);

/**
 * 返回第一个有效节点（链表为空时返回 NULL）
 */
ListNode *ll_front(const LinkedList *list);

/**
 * 返回最后一个有效节点（链表为空时返回 NULL）
 */
ListNode *ll_back(const LinkedList *list);

/**
 * 返回遍历起始点（第一个有效节点地址）
 */
ListNode *ll_begin(LinkedList *list);

/**
 * 返回遍历结束标志（哨兵节点地址）
 */
ListNode *ll_end(LinkedList *list);

/**
 * 返回有效节点个数
 */
size_t ll_size(const LinkedList *list);

/**
 * 判断链表是否为空
 * 空表返回 1，非空返回 0
 */
int ll_empty(const LinkedList *list);

#ifdef __cplusplus
}
#endif

#endif
