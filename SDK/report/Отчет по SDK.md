# Лабораторная работа № 4

- **Тема** — подключение сторонних библиотек (SDK) на примере Boost.
- **Выполнил студент** — Рыбка Иосиф Эдуардович, 1-й курс.
- **Группа** — ИВТ2.
- **Вариант № 1** — дата и время (Boost.Date_Time).

## Цель работы

Научиться подключать сторонние библиотеки к проекту C++17 через CMake, собирать компилируемые компоненты Boost с помощью b2, разбирать аргументы командной строки и запускать модульные тесты через CTest. В индивидуальном задании реализовать преобразования UTC и сравнить результаты Boost.Date_Time и стандартной библиотеки.

Коммит с реализацией — [40ed7bf](https://github.com/rybka81/aip-labs-rybka/commit/40ed7bfa27045e3d0e2c525684071c5b2ba6084c).

## Окружение и подготовка Boost

- Windows x64, Visual Studio 2026 Community, MSVC 19.52.37029 (инструментарий 14.52).
- CMake 4.5.1, генератор `Visual Studio 18 2026`, платформа x64, стандарт C++17.
- Boost 1.80.0 из [официального архива](https://archives.boost.io/release/1.80.0/source/boost_1_80_0.zip). SHA-256 загруженного архива совпал с [опубликованной суммой](https://archives.boost.io/release/1.80.0/source/boost_1_80_0.zip.json): `e34756f63abe8ac34b35352743f17d061fcc825969a2dd8458264edb38781782`.
- `setx WORKSDK C:/aip-labs/aip/SDK/build/worksdk` сохранила пользовательскую переменную. При сборке из текущего сеанса PowerShell значение также задано через `$env:WORKSDK`. Архив распакован в `%WORKSDK%\boost_1_80_0`. Заголовок `boost/version.hpp` содержит `BOOST_VERSION 108000`.

### Проверка header-only

Команды выполнены из корня репозитория.

```powershell
cmake -S SDK -B SDK/build/headers -G "Visual Studio 18 2026" -A x64 -DSDK_HEADER_ONLY=ON
cmake --build SDK/build/headers --config Debug
.\SDK\build\headers\Debug\SDK.exe
```

Фактический вывод конфигурации и приложения.

```text
-- Selecting Windows SDK version 10.0.26100.0 to target Windows 10.0.26300.
-- The C compiler identification is MSVC 19.52.37029.0
-- The CXX compiler identification is MSVC 19.52.37029.0
-- Detecting C compiler ABI info
-- Detecting C compiler ABI info - done
-- Check for working C compiler: C:/Program Files/Microsoft Visual Studio/18/Community/VC/Tools/MSVC/14.52.37025/bin/Hostx64/x64/cl.exe - skipped
-- Detecting C compile features
-- Detecting C compile features - done
-- Detecting CXX compiler ABI info
-- Detecting CXX compiler ABI info - done
-- Check for working CXX compiler: C:/Program Files/Microsoft Visual Studio/18/Community/VC/Tools/MSVC/14.52.37025/bin/Hostx64/x64/cl.exe - skipped
-- Detecting CXX compile features
-- Detecting CXX compile features - done
-- Boost header-only mode: C:/aip-labs/aip/SDK/build/worksdk/boost_1_80_0
-- Configuring done (6.4s)
-- Generating done (0.2s)
-- Build files have been written to: C:/aip-labs/aip/SDK/build/headers
```

```text
ptime=2026-Dec-19 15:03:38 milliseconds=1797692618000
```

### Сборка библиотек через b2

Запуск выполнялся из каталога `%WORKSDK%\boost_1_80_0` в среде x64 Developer Command Prompt. Для обнаружения установленного Visual Studio при запуске `bootstrap.bat` задан путь `VS170COMNTOOLS`. Сборка библиотек использует MSVC 14.5, заданный в отдельном файле `project-config-145.jam`.

```bat
set "VS170COMNTOOLS=C:\Program Files\Microsoft Visual Studio\18\Community\Common7\Tools\"
call bootstrap.bat
b2.exe stage --project-config=project-config-145.jam toolset=msvc-14.5 --with-program_options --with-test address-model=64 link=static runtime-link=shared threading=multi variant=debug,release -j8
```

Файл `project-config-145.jam` задаёт путь к компилятору и сценарию настройки среды.

```jam
using msvc : 14.5 : "C:/Program Files/Microsoft Visual Studio/18/Community/VC/Tools/MSVC/14.52.37025/bin/Hostx64/x64/cl.exe" : <setup>"C:/Program Files/Microsoft Visual Studio/18/Community/VC/Auxiliary/Build/vcvarsall.bat" ;
```

Собраны Program_options и Boost.Test. Для варианта № 1 Boost.Date_Time используется через заголовки. Параметр `link=static` задаёт статическую линковку с Boost, а `runtime-link=shared` подключает динамическую среду выполнения MSVC.

b2 завершилась с кодом 0. Итоговая строка сборки и список файлов из `stage/lib`.

```text
...updated 154 targets...
```

```text
libboost_prg_exec_monitor-vc145-mt-gd-x64-1_80.lib
libboost_prg_exec_monitor-vc145-mt-x64-1_80.lib
libboost_program_options-vc145-mt-gd-x64-1_80.lib
libboost_program_options-vc145-mt-x64-1_80.lib
libboost_test_exec_monitor-vc145-mt-gd-x64-1_80.lib
libboost_test_exec_monitor-vc145-mt-x64-1_80.lib
libboost_unit_test_framework-vc145-mt-gd-x64-1_80.lib
libboost_unit_test_framework-vc145-mt-x64-1_80.lib
```

### Конфигурация и сборка с компилируемыми библиотеками

Из корня репозитория выполняются следующие команды при уже собранном Boost и заданной WORKSDK.

```powershell
cmake -S SDK -B SDK/build/full -G "Visual Studio 18 2026" -A x64
cmake --build SDK/build/full --config Debug
cmake --build SDK/build/full --config Release
```

Фактический вывод конфигурации.

```text
-- Selecting Windows SDK version 10.0.26100.0 to target Windows 10.0.26300.
-- The C compiler identification is MSVC 19.52.37029.0
-- The CXX compiler identification is MSVC 19.52.37029.0
-- Detecting C compiler ABI info
-- Detecting C compiler ABI info - done
-- Check for working C compiler: C:/Program Files/Microsoft Visual Studio/18/Community/VC/Tools/MSVC/14.52.37025/bin/Hostx64/x64/cl.exe - skipped
-- Detecting C compile features
-- Detecting C compile features - done
-- Detecting CXX compiler ABI info
-- Detecting CXX compiler ABI info - done
-- Check for working CXX compiler: C:/Program Files/Microsoft Visual Studio/18/Community/VC/Tools/MSVC/14.52.37025/bin/Hostx64/x64/cl.exe - skipped
-- Detecting CXX compile features
-- Detecting CXX compile features - done
-- Boost toolset is unknown (compiler MSVC 19.52.37029.0)
-- Boost toolset is unknown (compiler MSVC 19.52.37029.0)
-- Boost 1.80.0 found: C:/aip-labs/aip/SDK/build/worksdk/boost_1_80_0/stage/lib/cmake/Boost-1.80.0
-- Configuring done (4.3s)
-- Generating done (0.2s)
-- Build files have been written to: C:/aip-labs/aip/SDK/build/full
```

Пакет Boost 1.80.0 сообщает `Boost toolset is unknown` для MSVC 19.52. Импортированные цели найдены в WORKSDK, где библиотеки собраны этим же MSVC. Debug использует файлы с меткой `gd`, Release использует соответствующие файлы без этой метки.

Строки MSBuild с путями к собранным приложениям в двух конфигурациях.

```text
SDK.vcxproj -> C:\aip-labs\aip\SDK\build\full\Debug\SDK.exe
SDKUTRunner.vcxproj -> C:\aip-labs\aip\SDK\build\full\Debug\SDKUTRunner.exe
SDK.vcxproj -> C:\aip-labs\aip\SDK\build\full\Release\SDK.exe
SDKUTRunner.vcxproj -> C:\aip-labs\aip\SDK\build\full\Release\SDKUTRunner.exe
```

## Реализация варианта № 1

| Функция | Поведение |
|---|---|
| `ToMilliseconds(const ptime&)` | Возвращает число полных миллисекунд после 1970-01-01 00:00:00 UTC. |
| `FromMilliseconds(uint64_t)` | Восстанавливает `ptime` по числу миллисекунд от эпохи. |
| `ToIsoString(uint64_t)` | Выдаёт UTC в формате `YYYY-MM-DDTHH:MM:SS.mmmZ`, включая три цифры миллисекунд. |
| `FromIsoString(const std::string&)` | Проверяет формат, календарную дату и время. При ошибке или дате до начала эпохи выбрасывает `std::invalid_argument`. |
| `CountWorkdays(const date&, const date&)` | Считает дни с понедельника по пятницу от начальной даты включительно до конечной даты исключительно. Полная неделя даёт пять рабочих дней, остаток проверяется итератором дат. Равные даты дают 0. Обратный порядок дат вызывает ошибку. |

Модуль `DateTime` использует календарь и арифметику Boost.Date_Time. В модуле `ChronoDateTime` преобразования выполняются через длительности `std::chrono`. Календарная часть написана на C++17 с учётом правил високосного года. Тип `ptime` используется на границе второго модуля для сохранения требуемых сигнатур. Обе реализации принимают время от начала эпохи до `9999-12-31T23:59:59.999Z`. Синтаксические проверки ISO 8601 используются обоими модулями.

Приложение разбирает опции с Boost.Program_options. Каждому запуску соответствует одна операция. При ошибке выводятся причина и справка, код завершения ненулевой.

## Проверка консольного приложения

В Debug и Release проверены одинаковые 16 наборов аргументов. Ниже приведены фрагменты вывода Debug с кодами завершения. Справка при ошибке полностью показана для неизвестной опции.

```text
PS> SDK --help
Usage:
  SDK --help
  SDK --to-iso <ms>
  SDK --from-iso <string>
  SDK --workdays <date1> <date2>
Options:
  --help                 Show usage
  --to-iso ms            Format Unix milliseconds as UTC
  --from-iso string      Parse YYYY-MM-DDTHH:MM:SS.mmmZ
  --workdays date1 date2 Count weekdays in [date1, date2), dates in YYYY-MM-DD

Exit code: 0

PS> SDK --to-iso 1793914607123
2026-11-05T21:36:47.123Z
Exit code: 0

PS> SDK --from-iso 2024-02-29T12:34:56.789Z
1709210096789
Exit code: 0

PS> SDK --workdays 2026-11-06 2026-11-16
6
Exit code: 0

PS> SDK --from-iso 2023-02-29T00:00:00.000Z
Error: Invalid calendar date
Exit code: 1

PS> SDK --to-iso=-1
Error: Expected an unsigned 64-bit integer for <ms>
Exit code: 1

PS> SDK --workdays 2026-11-06
Error: --workdays requires exactly two dates
Exit code: 1

PS> SDK --unknown
Error: unrecognised option '--unknown'

Usage:
  SDK --help
  SDK --to-iso <ms>
  SDK --from-iso <string>
  SDK --workdays <date1> <date2>
Options:
  --help                 Show usage
  --to-iso ms            Format Unix milliseconds as UTC
  --from-iso string      Parse YYYY-MM-DDTHH:MM:SS.mmmZ
  --workdays date1 date2 Count weekdays in [date1, date2), dates in YYYY-MM-DD

Exit code: 1
```

## Модульные тесты

`SDKUTRunner` использует Boost.Test и зарегистрирован в CTest. В набор входят 19 тестов, среди них проверка эпохи Unix, високосных дат 2000 и 2024 годов, обычного 2100 года, границы года, максимальной даты, круговых преобразований, ошибочных значений, эквивалентности реализаций и рабочих дней.

### Debug

```text
.\SDK\build\full\Debug\SDKUTRunner.exe --report_level=short --color_output=no
Running 19 test cases...

Test module "SDKTests" has passed with:
  19 test cases out of 19 passed
  115 assertions out of 115 passed
```

```text
ctest --test-dir SDK/build/full -C Debug --output-on-failure
Test project C:/aip-labs/aip/SDK/build/full
    Start 1: SDKUTRunner
1/1 Test #1: SDKUTRunner ......................   Passed    0.02 sec

100% tests passed out of 1

Total Test time (real) =   0.03 sec
```

### Release

```text
.\SDK\build\full\Release\SDKUTRunner.exe --report_level=short --color_output=no
Running 19 test cases...

Test module "SDKTests" has passed with:
  19 test cases out of 19 passed
  115 assertions out of 115 passed
```

```text
ctest --test-dir SDK/build/full -C Release --output-on-failure
Test project C:/aip-labs/aip/SDK/build/full
    Start 1: SDKUTRunner
1/1 Test #1: SDKUTRunner ......................   Passed    0.01 sec

100% tests passed out of 1

Total Test time (real) =   0.02 sec
```

## Ответы на контрольные вопросы

1. **Для чего отдельный SDK и переменная WORKSDK?** Сторонние библиотеки могут занимать много места, зависеть от компилятора, архитектуры и конфигурации сборки, а также обновляться независимо от проекта. `WORKSDK` задаёт локальный корень зависимостей. CMake по нему находит исходники Boost и файлы сборки.
2. **Чем различаются header-only и компилируемые библиотеки?** Date_Time и Uuid можно подключить через заголовки. Это упрощает установку, но увеличивает время компиляции единиц трансляции, которые включают эти заголовки. Program_options и Boost.Test Unit Test Framework содержат код, который компилируется заранее и затем линкуется с приложением. Готовая библиотека позволяет использовать однажды собранный код, но требует совместимости конфигурации и ABI.
3. **Что выполняют bootstrap, stage и install?** `bootstrap` собирает программу b2 и создаёт исходную конфигурацию Boost.Build. `b2 stage` помещает библиотеки и конфигурации CMake в `stage/lib` дерева исходников. `b2 install --prefix=...` устанавливает заголовки и библиотеки в выбранный каталог.
4. **Что означает имя `libboost_filesystem-vc143-mt-gd-x64-1_80.lib`?** `lib` обозначает статическую библиотеку, `boost_filesystem` — компонент, `vc143` — инструментарий MSVC Visual Studio 2022, `mt` — многопоточный вариант, `gd` — отладочная сборка с отладочной средой выполнения, `x64` — целевую архитектуру, `1_80` — версию Boost. При отсутствии метки `s` среда выполнения подключается динамически.
5. **Почему Debug и Release нельзя смешивать в MSVC?** В Debug используется `/MDd`, в Release — `/MD`. Могут различаться также настройки отладки итераторов и представление объектов стандартной библиотеки. MSVC сообщает о несовпадении при линковке, например `LNK2038: mismatch detected for 'RuntimeLibrary'` или `'_ITERATOR_DEBUG_LEVEL'`.
6. **Чем различается статическая и динамическая линковка?** При статической линковке нужный объектный код библиотеки включается в исполняемый файл. При динамической программа загружает отдельную DLL. Для запуска сборки с `link=shared` нужны совместимые DLL Boost в доступном загрузчику каталоге, например рядом с EXE, и соответствующая среда выполнения.
7. **Что делает `find_package` в режиме `CONFIG`?** Он ищет конфигурационный файл пакета и загружает описанные им цели. `BoostConfig.cmake` поставляется механизмом установки Boost.Build и попадает в каталог CMake при `b2 stage` или `b2 install`.
8. **Что даёт импортированная цель?** Она описывает внешнюю библиотеку и требования к её использованию. Вызов `target_link_libraries(SDK PRIVATE Boost::filesystem)` использует пути, зависимости, определения и файл нужной конфигурации из описания цели. Эти параметры не нужно повторять вручную для каждого проекта.
9. **Зачем `HINTS` и `NO_DEFAULT_PATH`?** `HINTS` задаёт расположение пакета в WORKSDK, а `NO_DEFAULT_PATH` исключает обычные места поиска. При поиске по умолчанию CMake может выбрать другой установленный экземпляр Boost с той же версией, но другой архитектурой или конфигурацией.
10. **Почему рискованно использовать `detail`?** Это внутренние детали реализации без гарантий стабильного публичного интерфейса. После обновления библиотеки могут поменяться сигнатуры, поведение или структура заголовков.

## Вывод

Подключены заголовки Boost.Date_Time и собранные компоненты Program_options и Boost.Test. Программа преобразует миллисекунды эпохи Unix и строки UTC в обе стороны, а также считает рабочие дни. Результаты Boost.Date_Time и реализации на C++17 совпали на проверенных датах. В каждой конфигурации пройдено 19 тестов Boost.Test и 115 проверок внутри них, CTest выполнил зарегистрированный тест SDKUTRunner.
