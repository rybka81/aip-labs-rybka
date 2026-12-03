Выполнил студент: Рыбка Иосиф Эдуардович

Группа: ИВТ2

## Настройка и проверка окружения

### Вывод конфигурации CMake
[cmake] -- Configuring done

[cmake] -- Generating done

[cmake] -- Build files have been written to: C:/aip-labs/aip/EnvironmentTest/build

![Скриншот конфигурации](images/cmakeconf.png)

### Вывод приложения EnvironmentTest (Debug)
EnvironmentTest OK

Compiler: MSVC 1952

C++ Standard: 201703

Build Type: Debug

Pointer size: 64 bits

![Скриншот Debug](images/debug.png)

### Вывод приложения EnvironmentTest (Release)
EnvironmentTest OK

Compiler: MSVC 1952

C++ Standard: 201703

Build Type: Release

Pointer size: 64 bits


![Скриншот Release](images/release.png)

### Расположение исполняемого файла
Файл находится по пути: `build\Debug\EnvironmentTest.exe` и `build\Release\EnvironmentTest.exe`.

## Вариант 1. Информация о сборке

В файл `main.cpp` добавлен вывод информации о компиляторе (MSVC), стандарте языка (C++17), типе сборки (Debug/Release) и разрядности платформы (64 bits).