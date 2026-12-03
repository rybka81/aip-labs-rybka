#pragma once
#include <vector>
#include <algorithm>

namespace NBenchmark
{

// Счетчики для сравнения (глобальные для простоты лабы)
extern size_t g_comparisons;
extern size_t g_swaps;

template<typename T>
void BubbleSortClassic(std::vector<T>& arr)
{
    const size_t n = arr.size();
    if (n < 2) return;

    for (size_t i = 0; i < n - 1; ++i)
    {
        for (size_t j = 0; j < n - 1; ++j)
        {
            g_comparisons++;
            if (arr[j] > arr[j + 1])
            {
                std::swap(arr[j], arr[j + 1]);
                g_swaps++;
            }
        }
    }
}

template<typename T>
void BubbleSortOptimized(std::vector<T>& arr)
{
    const size_t n = arr.size();
    if (n < 2) return;

    for (size_t i = 0; i < n - 1; ++i)
    {
        bool swapped = false;
        for (size_t j = 0; j < n - 1 - i; ++j)
        {
            g_comparisons++;
            if (arr[j] > arr[j + 1])
            {
                std::swap(arr[j], arr[j + 1]);
                g_swaps++;
                swapped = true;
            }
        }
        if (!swapped) break; // Досрочный выход
    }
}

template<typename T>
void InsertionSort(std::vector<T>& arr)
{
    const size_t n = arr.size();
    for (size_t i = 1; i < n; ++i)
    {
        T key = arr[i];
        size_t j = i - 1;
        while (j >= 0 && arr[j] > key)
        {
            g_comparisons++;
            arr[j + 1] = arr[j];
            g_swaps++;
            if (j == 0) { j--; break; } // Защита от underflow size_t
            j--;
        }
        arr[j + 1] = key;
    }
}

template<typename T>
void SelectionSort(std::vector<T>& arr)
{
    const size_t n = arr.size();
    for (size_t i = 0; i < n - 1; ++i)
    {
        size_t minIdx = i;
        for (size_t j = i + 1; j < n; ++j)
        {
            g_comparisons++;
            if (arr[j] < arr[minIdx])
                minIdx = j;
        }
        if (minIdx != i)
        {
            std::swap(arr[i], arr[minIdx]);
            g_swaps++;
        }
    }
}

template<typename T>
void StdSort(std::vector<T>& arr)
{
    std::sort(arr.begin(), arr.end());
}

}