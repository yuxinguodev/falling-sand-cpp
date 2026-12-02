#pragma once
#include <random>

// 返回 [min, max] 之间的随机整数（包含两端）
inline int randomInt(int min, int max)
{
    static std::mt19937 gen(std::random_device{}());   // 引擎：只创建一次
    std::uniform_int_distribution<int> dist(min, max); // 范围：每次按参数创建
    return dist(gen);                                   // 传 gen，不是 gen()
}