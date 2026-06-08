#include <gtest/gtest.h>
#include "linked_list.h"

// ================================================================
// 测试用例清单（提交审核前请审阅以下用例是否充分覆盖链表功能）
// ================================================================

// ---- 创建与销毁 ----

TEST(LinkedListTest, CreateAndDestroy) {
    LinkedList *list = ll_create();
    ASSERT_NE(list, nullptr);
    EXPECT_TRUE(ll_empty(list));
    EXPECT_EQ(ll_size(list), 0u);
    EXPECT_EQ(ll_front(list), nullptr);
    EXPECT_EQ(ll_back(list), nullptr);
    ll_destroy(list, nullptr);
}

TEST(LinkedListTest, DestroyNull) {
    // 销毁 NULL 指针不应崩溃
    ll_destroy(nullptr, nullptr);
}

// ---- 头部插入 ----

TEST(LinkedListTest, PushFrontSingle) {
    LinkedList *list = ll_create();
    int a = 42;
    ListNode *node = ll_push_front(list, &a);
    ASSERT_NE(node, nullptr);
    EXPECT_EQ(ll_size(list), 1u);
    EXPECT_FALSE(ll_empty(list));
    EXPECT_EQ(ll_front(list), node);
    EXPECT_EQ(ll_back(list), node);
    EXPECT_EQ(*(int *)(node->data), 42);
    ll_destroy(list, nullptr);
}

TEST(LinkedListTest, PushFrontMultiple) {
    LinkedList *list = ll_create();
    int vals[] = {1, 2, 3};
    ll_push_front(list, &vals[0]);
    ll_push_front(list, &vals[1]);
    ll_push_front(list, &vals[2]);

    EXPECT_EQ(ll_size(list), 3u);

    // 顺序应为 3 -> 2 -> 1
    ListNode *p = ll_begin(list);
    EXPECT_EQ(*(int *)(p->data), 3);
    p = p->next;
    EXPECT_EQ(*(int *)(p->data), 2);
    p = p->next;
    EXPECT_EQ(*(int *)(p->data), 1);
    p = p->next;
    EXPECT_EQ(p, ll_end(list)); // 回到哨兵

    ll_destroy(list, nullptr);
}

// ---- 尾部插入 ----

TEST(LinkedListTest, PushBackSingle) {
    LinkedList *list = ll_create();
    int a = 99;
    ListNode *node = ll_push_back(list, &a);
    ASSERT_NE(node, nullptr);
    EXPECT_EQ(ll_size(list), 1u);
    EXPECT_EQ(ll_front(list), node);
    EXPECT_EQ(ll_back(list), node);
    ll_destroy(list, nullptr);
}

TEST(LinkedListTest, PushBackMultiple) {
    LinkedList *list = ll_create();
    int vals[] = {10, 20, 30};
    ll_push_back(list, &vals[0]);
    ll_push_back(list, &vals[1]);
    ll_push_back(list, &vals[2]);

    EXPECT_EQ(ll_size(list), 3u);

    // 顺序应为 10 -> 20 -> 30
    ListNode *p = ll_begin(list);
    EXPECT_EQ(*(int *)(p->data), 10);
    p = p->next;
    EXPECT_EQ(*(int *)(p->data), 20);
    p = p->next;
    EXPECT_EQ(*(int *)(p->data), 30);
    p = p->next;
    EXPECT_EQ(p, ll_end(list));

    ll_destroy(list, nullptr);
}

// ---- 头部删除 ----

TEST(LinkedListTest, PopFront) {
    LinkedList *list = ll_create();
    int vals[] = {1, 2, 3};
    ll_push_back(list, &vals[0]);
    ll_push_back(list, &vals[1]);
    ll_push_back(list, &vals[2]);

    EXPECT_EQ(*(int *)ll_pop_front(list), 1);
    EXPECT_EQ(ll_size(list), 2u);

    EXPECT_EQ(*(int *)ll_pop_front(list), 2);
    EXPECT_EQ(ll_size(list), 1u);

    EXPECT_EQ(*(int *)ll_pop_front(list), 3);
    EXPECT_EQ(ll_size(list), 0u);
    EXPECT_TRUE(ll_empty(list));

    // 空表 pop 应返回 NULL
    EXPECT_EQ(ll_pop_front(list), nullptr);

    ll_destroy(list, nullptr);
}

// ---- 尾部删除 ----

TEST(LinkedListTest, PopBack) {
    LinkedList *list = ll_create();
    int vals[] = {1, 2, 3};
    ll_push_back(list, &vals[0]);
    ll_push_back(list, &vals[1]);
    ll_push_back(list, &vals[2]);

    EXPECT_EQ(*(int *)ll_pop_back(list), 3);
    EXPECT_EQ(ll_size(list), 2u);

    EXPECT_EQ(*(int *)ll_pop_back(list), 2);
    EXPECT_EQ(ll_size(list), 1u);

    EXPECT_EQ(*(int *)ll_pop_back(list), 1);
    EXPECT_EQ(ll_size(list), 0u);
    EXPECT_TRUE(ll_empty(list));

    EXPECT_EQ(ll_pop_back(list), nullptr);

    ll_destroy(list, nullptr);
}

// ---- 混合插入与删除 ----

TEST(LinkedListTest, MixedPushPop) {
    LinkedList *list = ll_create();
    int vals[] = {1, 2, 3, 4};

    ll_push_back(list, &vals[0]); // list: [1]
    ll_push_front(list, &vals[1]); // list: [2, 1]
    ll_push_back(list, &vals[2]);  // list: [2, 1, 3]
    ll_push_front(list, &vals[3]); // list: [4, 2, 1, 3]

    EXPECT_EQ(ll_size(list), 4u);

    EXPECT_EQ(*(int *)ll_pop_front(list), 4);
    EXPECT_EQ(*(int *)ll_pop_back(list), 3);
    EXPECT_EQ(*(int *)ll_pop_front(list), 2);
    EXPECT_EQ(*(int *)ll_pop_back(list), 1);
    EXPECT_TRUE(ll_empty(list));

    ll_destroy(list, nullptr);
}

// ---- 删除指定节点 ----

TEST(LinkedListTest, RemoveSpecificNode) {
    LinkedList *list = ll_create();
    int vals[] = {10, 20, 30, 40};
    ll_push_back(list, &vals[0]); // 10
    ListNode *n20 = ll_push_back(list, &vals[1]); // 10 -> 20
    ll_push_back(list, &vals[2]); // 10 -> 20 -> 30
    ll_push_back(list, &vals[3]); // 10 -> 20 -> 30 -> 40

    EXPECT_EQ(*(int *)ll_remove(list, n20), 20);
    EXPECT_EQ(ll_size(list), 3u);

    // 剩余顺序: 10 -> 30 -> 40
    ListNode *p = ll_begin(list);
    EXPECT_EQ(*(int *)(p->data), 10);
    p = p->next;
    EXPECT_EQ(*(int *)(p->data), 30);
    p = p->next;
    EXPECT_EQ(*(int *)(p->data), 40);
    p = p->next;
    EXPECT_EQ(p, ll_end(list));

    ll_destroy(list, nullptr);
}

TEST(LinkedListTest, RemoveHeadAndTail) {
    LinkedList *list = ll_create();
    int vals[] = {1, 2, 3};
    ListNode *h = ll_push_back(list, &vals[0]);
    ll_push_back(list, &vals[1]);
    ListNode *t = ll_push_back(list, &vals[2]);

    ll_remove(list, h);
    EXPECT_EQ(ll_size(list), 2u);
    EXPECT_EQ(*(int *)ll_front(list)->data, 2);

    ll_remove(list, t);
    EXPECT_EQ(ll_size(list), 1u);
    EXPECT_EQ(*(int *)ll_back(list)->data, 2);

    ll_destroy(list, nullptr);
}

// ---- 遍历 ----

TEST(LinkedListTest, Iteration) {
    LinkedList *list = ll_create();
    int vals[] = {5, 10, 15, 20};
    for (int i = 0; i < 4; i++) {
        ll_push_back(list, &vals[i]);
    }

    int sum = 0;
    for (ListNode *p = ll_begin(list); p != ll_end(list); p = p->next) {
        sum += *(int *)(p->data);
    }
    EXPECT_EQ(sum, 5 + 10 + 15 + 20);

    ll_destroy(list, nullptr);
}

// ---- 循环特性（双向链表 prev 指针验证） ----

TEST(LinkedListTest, CircularPrevLinks) {
    LinkedList *list = ll_create();
    int vals[] = {100, 200, 300};
    ll_push_back(list, &vals[0]);
    ll_push_back(list, &vals[1]);
    ll_push_back(list, &vals[2]);

    // 逆向遍历：从哨兵.prev（最后一个节点）开始
    ListNode *end_node = ll_end(list);
    ListNode *p = end_node->prev;
    EXPECT_EQ(*(int *)(p->data), 300);
    p = p->prev;
    EXPECT_EQ(*(int *)(p->data), 200);
    p = p->prev;
    EXPECT_EQ(*(int *)(p->data), 100);
    p = p->prev;
    EXPECT_EQ(p, end_node); // 回到哨兵

    ll_destroy(list, nullptr);
}

// ---- 大数据量 ----

TEST(LinkedListTest, LargeScale) {
    LinkedList *list = ll_create();
    const int N = 10000;
    int *vals = new int[N];
    for (int i = 0; i < N; i++) {
        vals[i] = i;
        ll_push_back(list, &vals[i]);
    }
    EXPECT_EQ(ll_size(list), (size_t)N);

    // 验证正向
    int idx = 0;
    for (ListNode *p = ll_begin(list); p != ll_end(list); p = p->next) {
        EXPECT_EQ(*(int *)(p->data), idx);
        idx++;
    }
    EXPECT_EQ(idx, N);

    // 全部 pop 掉
    for (int i = 0; i < N; i++) {
        ll_pop_front(list);
    }
    EXPECT_TRUE(ll_empty(list));

    delete[] vals;
    ll_destroy(list, nullptr);
}

// ---- 内存释放验证（自定义 destroy） ----

static int destroy_count = 0;
static void count_destroy(void *data) {
    (void)data;
    destroy_count++;
}

TEST(LinkedListTest, DestroyWithCallback) {
    LinkedList *list = ll_create();
    int *a = new int(1);
    int *b = new int(2);
    int *c = new int(3);
    ll_push_back(list, a);
    ll_push_back(list, b);
    ll_push_back(list, c);

    destroy_count = 0;
    ll_destroy(list, count_destroy);
    EXPECT_EQ(destroy_count, 3);
}
