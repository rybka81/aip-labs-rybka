#include <iostream>

int main()
{
    std::cout << "EnvironmentTest OK" << std::endl;

    // 1. Вывод компилятора
#if defined(_MSC_VER)
    std::cout << "Compiler: MSVC " << _MSC_VER << std::endl;
#elif defined(__GNUC__)
    std::cout << "Compiler: GCC " << __GNUC__ << "." << __GNUC_MINOR__ << std::endl;
#elif defined(__clang__)
    std::cout << "Compiler: Clang " << __clang_major__ << "." << __clang_minor__ << std::endl;
#else
    std::cout << "Compiler: Unknown" << std::endl;
#endif

    // 2. Вывод стандарта языка
    std::cout << "C++ Standard: " << __cplusplus << std::endl;

    // 3. Тип сборки
#ifdef NDEBUG
    std::cout << "Build Type: Release" << std::endl;
#else
    std::cout << "Build Type: Debug" << std::endl;
#endif

    // 4. Разрядность платформы
    std::cout << "Pointer size: " << sizeof(void*) * 8 << " bits" << std::endl;

    return 0;
}