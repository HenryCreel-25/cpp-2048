#ifndef TEST_RUNNER_H
#define TEST_RUNNER_H

// 迷你测试框架。TEST 宏通过全局 AutoRegister 对象在 main() 之前自动注册测试函数。
// 断言失败时抛 std::runtime_error，由 run_all_tests() 捕获并统计。

#include <iostream>
#include <string>
#include <vector>
#include <functional>
#include <stdexcept>

struct TestCase {
    std::string name;
    std::function<void()> func;
};

inline std::vector<TestCase>& registry() {
    static std::vector<TestCase> r;
    return r;
}

struct AutoRegister {
    AutoRegister(const char* name, std::function<void()> func) {
        registry().push_back({name, func});
    }
};

#define TEST(suite, name) \
    void test_##suite##_##name(); \
    static AutoRegister ar_##suite##_##name(#suite "." #name, test_##suite##_##name); \
    void test_##suite##_##name()

#define EXPECT_EQ(a, b) do { \
    auto _va = (a); auto _vb = (b); \
    if (_va != _vb) throw std::runtime_error( \
        std::string(__FILE__) + ":" + std::to_string(__LINE__) + \
        " EXPECT_EQ: " + std::to_string(_va) + " != " + std::to_string(_vb)); \
} while(0)

#define EXPECT_TRUE(cond) do { \
    if (!(cond)) throw std::runtime_error( \
        std::string(__FILE__) + ":" + std::to_string(__LINE__) + \
        " EXPECT_TRUE"); \
} while(0)

#define EXPECT_FALSE(cond) EXPECT_TRUE(!(cond))

#define EXPECT_GE(a, b) do { \
    auto _va = (a); auto _vb = (b); \
    if (_va < _vb) throw std::runtime_error( \
        std::string(__FILE__) + ":" + std::to_string(__LINE__) + \
        " EXPECT_GE: " + std::to_string(_va) + " < " + std::to_string(_vb)); \
} while(0)

#define EXPECT_NO_THROW(expr) do { \
    try { expr; } catch (...) { \
        throw std::runtime_error( \
            std::string(__FILE__) + ":" + std::to_string(__LINE__) + \
            " EXPECT_NO_THROW"); \
    } \
} while(0)

inline int run_all_tests() {
    int passed = 0, failed = 0;
    for (auto& tc : registry()) {
        std::cout << "[ RUN      ] " << tc.name << std::endl;
        try {
            tc.func();
            std::cout << "[       OK ] " << tc.name << std::endl;
            passed++;
        } catch (const std::exception& e) {
            std::cout << "[  FAILED  ] " << tc.name << std::endl;
            std::cout << "    " << e.what() << std::endl;
            failed++;
        }
    }
    std::cout << "\n[  PASSED  ] " << passed << " tests.\n";
    if (failed > 0) std::cout << "[  FAILED  ] " << failed << " tests.\n";
    return failed;
}

#endif
