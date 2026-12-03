#include <iostream>
#include <vector>
#include <string>
#include <chrono>
#include <algorithm>
#include <random>
#include <functional>
#include "Sorting.h"
#include "Timer.h"

// Определяем глобальные счетчики
namespace NBenchmark {
    size_t g_comparisons = 0;
    size_t g_swaps = 0;
}

// --- Генераторы данных ---
std::vector<int> GenerateRandomVector(size_t size) {
    std::vector<int> vec(size);
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(0, 100000);
    for (auto& v : vec) v = dist(gen);
    return vec;
}

std::vector<int> GenerateSortedVector(size_t size) {
    auto vec = GenerateRandomVector(size);
    std::sort(vec.begin(), vec.end());
    return vec;
}

std::vector<int> GenerateReverseSortedVector(size_t size) {
    auto vec = GenerateSortedVector(size);
    std::reverse(vec.begin(), vec.end());
    return vec;
}

std::vector<int> GenerateAlmostSortedVector(size_t size) {
    auto vec = GenerateSortedVector(size);
    if (size > 10) {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> dist(0, size - 1);
        // Меняем местами ~1% элементов
        for (size_t i = 0; i < size / 100; ++i) {
            std::swap(vec[dist(gen)], vec[dist(gen)]);
        }
    }
    return vec;
}

// --- Фикстура ---
class CFixture {
public:
    void AddTest(const std::string& name, std::function<int()> test) {
        tests.push_back({name, test});
    }

    void Run() {
        std::cout << "Running " << tests.size() << " tests...\n";
        int passed = 0, failed = 0;
        for (auto& test : tests) {
            if (test.second() == 0) {
                std::cout << "[PASS] " << test.first << "\n";
                passed++;
            } else {
                std::cout << "[FAIL] " << test.first << "\n";
                failed++;
            }
        }
        std::cout << "Results: " << passed << " passed, " << failed << " failed\n";
        if (failed > 0) exit(1);
    }
private:
    std::vector<std::pair<std::string, std::function<int()>>> tests;
};

// --- Тестовые функции ---
int TestBubbleClassic() {
    auto data = GenerateRandomVector(1000);
    { NBenchmark::CTimer t("BubbleSortClassic"); NBenchmark::BubbleSortClassic(data); }
    return std::is_sorted(data.begin(), data.end()) ? 0 : 1;
}

int TestBubbleOptimized() {
    auto data = GenerateRandomVector(1000);
    { NBenchmark::CTimer t("BubbleSortOptimized"); NBenchmark::BubbleSortOptimized(data); }
    return std::is_sorted(data.begin(), data.end()) ? 0 : 1;
}

int TestInsertion() {
    auto data = GenerateRandomVector(1000);
    { NBenchmark::CTimer t("InsertionSort"); NBenchmark::InsertionSort(data); }
    return std::is_sorted(data.begin(), data.end()) ? 0 : 1;
}

int TestSelection() {
    auto data = GenerateRandomVector(1000);
    { NBenchmark::CTimer t("SelectionSort"); NBenchmark::SelectionSort(data); }
    return std::is_sorted(data.begin(), data.end()) ? 0 : 1;
}

int TestStdSort() {
    auto data = GenerateRandomVector(1000);
    { NBenchmark::CTimer t("StdSort"); NBenchmark::StdSort(data); }
    return std::is_sorted(data.begin(), data.end()) ? 0 : 1;
}

// Тесты на разных данных (размер 4000, для наглядности)
int TestSortedData() {
    auto data = GenerateSortedVector(4000);
    { NBenchmark::CTimer t("Sorted_BubbleOptimized"); NBenchmark::BubbleSortOptimized(data); }
    { NBenchmark::CTimer t("Sorted_Insertion"); NBenchmark::InsertionSort(data); }
    { NBenchmark::CTimer t("Sorted_Selection"); NBenchmark::SelectionSort(data); }
    return 0;
}

int TestReverseData() {
    auto data = GenerateReverseSortedVector(4000);
    { NBenchmark::CTimer t("Reverse_BubbleOptimized"); NBenchmark::BubbleSortOptimized(data); }
    { NBenchmark::CTimer t("Reverse_Insertion"); NBenchmark::InsertionSort(data); }
    { NBenchmark::CTimer t("Reverse_Selection"); NBenchmark::SelectionSort(data); }
    return 0;
}

int TestAlmostSortedData() {
    auto data = GenerateAlmostSortedVector(4000);
    { NBenchmark::CTimer t("AlmostSorted_BubbleOptimized"); NBenchmark::BubbleSortOptimized(data); }
    { NBenchmark::CTimer t("AlmostSorted_Insertion"); NBenchmark::InsertionSort(data); }
    { NBenchmark::CTimer t("AlmostSorted_Selection"); NBenchmark::SelectionSort(data); }
    return 0;
}

int main() {
    CFixture f;
    f.AddTest("TestBubbleClassic", TestBubbleClassic);
    f.AddTest("TestBubbleOptimized", TestBubbleOptimized);
    f.AddTest("TestInsertion", TestInsertion);
    f.AddTest("TestSelection", TestSelection);
    f.AddTest("TestStdSort", TestStdSort);
    f.AddTest("TestSortedData", TestSortedData);
    f.AddTest("TestReverseData", TestReverseData);
    f.AddTest("TestAlmostSortedData", TestAlmostSortedData);
    f.Run();
    return 0;
}