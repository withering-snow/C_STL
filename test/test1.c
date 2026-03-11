//test for vector
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <cstl/vector.h>

// 定义一个自定义结构体，测试泛型支持
typedef struct {
    int id;
    double score;
} Student;

void test_lifecycle() {
    printf("Testing: Lifecycle (Init/Destroy)... ");
    vector v = VECTOR_NULL;

    // 测试初始化 5 个元素，初值为 100
    int init_val = 100;
    vector_init(v, int, 5, init_val);

    assert(vector_size(v) == 5);
    assert(vector_visit(v, int, 0) == 100);
    assert(vector_visit(v, int, 4) == 100);

    vector_destroy(v);
    assert(v.begin == NULL);
    printf("Passed!\n");
}

void test_push_pop() {
    printf("Testing: Push Back & Pop Back... ");
    vector v = VECTOR_NULL;
    vector_init(v, int, 0, 0); // 初始化为空

    // 测试 2 倍扩容逻辑
    for (int i = 0; i < 10; i++) {
        vector_push_back(v, i);
    }
    assert(vector_size(v) == 10);
    assert(vector_capacity(v) >= 10);
    assert(vector_visit(v, int, 9) == 9);

    // 测试尾删
    vector_pop_back(v);
    assert(vector_size(v) == 9);
    assert(vector_back(v, int) == 8);

    vector_destroy(v);
    printf("Passed!\n");
}

void test_accessors() {
    printf("Testing: Front, Back, Visit... ");
    vector v = VECTOR_NULL;
    vector_init(v, int, 0, 0);

    for (int i = 1; i <= 3; i++) {
        vector_push_back(v, i * 10); // 10, 20, 30
    }

    assert(vector_front(v, int) == 10);
    assert(vector_back(v, int) == 30);
    assert(vector_visit(v, int, 1) == 20);

    // 修改内容（利用宏展开后的左值特性）
    vector_visit(v, int, 1) = 50;
    assert(vector_visit(v, int, 1) == 50);

    vector_destroy(v);
    printf("Passed!\n");
}

void test_insert_erase() {
    printf("Testing: Insert & Erase... ");
    vector v = VECTOR_NULL;
    vector_init(v, int, 0, 0);

    // 初始: [0, 1, 2]
    for (int i = 0; i < 3; i++) vector_push_back(v, i);

    // 在索引 1 处插入 99 -> [0, 99, 1, 2]
    vector_insert(v, 1, 99);
    assert(vector_size(v) == 4);
    assert(vector_visit(v, int, 1) == 99);
    assert(vector_visit(v, int, 2) == 1);

    // 删除索引 2 处的元素 (1) -> [0, 99, 2]
    vector_erase(v, 2);
    assert(vector_size(v) == 3);
    assert(vector_visit(v, int, 2) == 2);

    // 头部插入 -> [77, 0, 99, 2]
    vector_insert(v, 0, 77);
    assert(vector_front(v, int) == 77);

    vector_destroy(v);
    printf("Passed!\n");
}

void test_memory_management() {
    printf("Testing: Clear, Fit, Reserve... ");
    vector v = VECTOR_NULL;
    vector_init(v, int, 0, 0);

    // 预留空间
    vector_reserve(v, 100);
    assert(vector_capacity(v) == 100);

    for (int i = 0; i < 10; i++) vector_push_back(v, i);

    // 缩容
    vector_fit(v);
    assert(vector_capacity(v) == 10);
    assert(vector_size(v) == 10);

    // 清空
    vector_clear(v);
    assert(vector_size(v) == 0);
    assert(vector_capacity(v) == 10); // 内存应保留

    vector_destroy(v);
    printf("Passed!\n");
}

void test_struct_generic() {
    printf("Testing: Generic Struct Support... ");
    vector v = VECTOR_NULL;
    vector_init(v, Student, 0, 0);

    Student s1 = {1, 95.5};
    Student s2 = {2, 88.0};

    vector_push_back(v, s1);
    vector_push_back(v, s2);

    assert(vector_size(v) == 2);
    assert(vector_visit(v, Student, 0).id == 1);
    assert(vector_visit(v, Student, 1).score == 88.0);

    vector_destroy(v);
    printf("Passed!\n");
}

int main() {
    printf("=== Starting CSTL Vector Comprehensive Tests ===\n");

    test_lifecycle();
    test_push_pop();
    test_accessors();
    test_insert_erase();
    test_memory_management();
    test_struct_generic();

    printf("=== All Tests Passed Successfully! ===\n");
    return 0;
}