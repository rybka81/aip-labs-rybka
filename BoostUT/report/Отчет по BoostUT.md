# Лабораторная работа № 5. BoostUT

- **Выполнил студент** — Рыбка Иосиф Эдуардович, 1-й курс.
- **Группа** — ИВТ2.
- **Вариант № 1** — календарь и рабочие дни.
- **Коммит реализации** — [55abb34](https://github.com/rybka81/aip-labs-rybka/commit/55abb34eddc4ac7d2e3232d68c295cba46595e3a).

## Цель работы

Подключить статический Boost.Test через CMake, освоить наборы тестов, фикстуры, проверки и наборы данных. Реализовать календарный модуль и проверить его в Debug и Release.

## Решение

Статическая библиотека `BoostUT_Calendar` содержит модуль `NCalendar`. Публичный заголовок находится в `include/Calendar.h`, реализация в `src/Calendar.cpp`, тесты в `tests/testCalendar.cpp`. Существующий `BoostUTRunner` запускает тесты обоих модулей. Единственный `BOOST_TEST_MODULE` задан в `tests/testTimeUtils.cpp`.

`IsLeapYear` применяет григорианское правило делимости на 4, 100 и 400. `DaysInMonth` добавляет сутки к февралю високосного года и выбрасывает `std::out_of_range` для недопустимого номера месяца.

`CountWorkdays` включает обе границы интервала и выбрасывает `std::invalid_argument` при обратном порядке дат. Рабочие дни идут с понедельника по пятницу. Перегрузки с набором праздников исключают даты из набора. Праздник в выходной не уменьшает счётчик повторно.

`AddWorkdays` начинает отсчёт со следующей даты при положительном аргументе и с предыдущей даты при отрицательном. Ноль возвращает исходную дату даже в выходной или праздник. Модуль проверяет специальные значения Boost.Date_Time и выход за поддерживаемый диапазон при прибавлении дней.

## Сборка

Windows x64, C++17, Visual Studio 2026 Community, MSVC 19.52.37032, CMake 4.5.1, Boost 1.80.0. Использованы ранее собранные статические библиотеки Boost.Test для Debug и Release. В исходном шаблоне Boost 1.80.0 запросил имя с суффиксом `vc143`, а CMake нашёл библиотеку с суффиксом `vc145`. Для baseline запуска автолинковка отключалась через `/DBOOST_ALL_NO_LIB` с сохранением стандартных флагов MSVC. В реализации это определение задаётся для цели `BoostUTRunner`.

```powershell
$env:WORKSDK = 'C:/aip-labs/aip/SDK/build/worksdk'
cmake -S BoostUT -B BoostUT/build -G 'Visual Studio 18 2026' -A x64
cmake --build BoostUT/build --config Debug
cmake --build BoostUT/build --config Release
ctest --test-dir BoostUT/build -C Debug --output-on-failure
ctest --test-dir BoostUT/build -C Release --output-on-failure
```

Недоступность Boost.Test воспроизведена в отдельном каталоге `BoostUT/build/no-boost`. В отдельном процессе указаны пустой путь `WORKSDK` и флаг `-DCMAKE_DISABLE_FIND_PACKAGE_Boost=TRUE`. Рабочий CMake и установка Boost сохранили свои настройки. Диагностика отсутствия компонента имеет уровень `FATAL_ERROR` в шаблоне преподавателя.

## Организация тестов

Набор `CalendarSuite` содержит вложенный `MonthsSuite`. Метка `calendar` позволяет отобрать календарные тесты через `--run_test=@calendar`. Декоратор `description` поясняет проверку закрытого интервала. Фикстура `Holidays` предоставляет январский и майские праздники 2024 года. В наборе данных проверяются пять пар «год и ожидаемый признак» и все 24 пары «год и месяц».

В ста проверках согласованности `xrange(100)` ограничивает два источника `bdata::random`. Начальные значения генераторов 2024 и 42 фиксированы. Первый источник выбирает смещение от 1 января 2024 года, второй выбирает число рабочих дней от 0 до 50. Ожидаемый результат равен `n` плюс единица, если начальная дата рабочая. Для определения этого признака тест использует день недели и набор праздников. `BOOST_REQUIRE(end >= start)` прерывает отдельный случай, если границы оказались обратными. Это позволяет показать первичную ошибку вместо исключения из последующего `CountWorkdays`. Для независимых проверок значений используется `BOOST_TEST` уровня CHECK, для исключений — `BOOST_CHECK_THROW`.

Для демонстрации намеренной ошибки из счётчика временно убрано включение правой границы. Один и тот же тест показывает фактические и ожидаемые значения. После демонстрации выражение восстановлено, обе конфигурации пересобраны и проверены.



## Протоколы запусков

### Конфигурация CMake

<details><summary>Вывод терминала</summary>

```text
-- Selecting Windows SDK version 10.0.26100.0 to target Windows 10.0.26300.
-- Boost toolset is unknown (compiler MSVC 19.52.37032.0)
-- BoostUT: Boost 1.80.0 found: C:/aip-labs/aip/SDK/build/worksdk/boost_1_80_0/stage/lib/cmake/Boost-1.80.0
-- Configuring done (0.2s)
-- Generating done (0.2s)
-- Build files have been written to: C:/aip-labs/aip/BoostUT/build
```

</details>

### Отсутствие Boost.Test

<details><summary>Вывод терминала</summary>

```text
-- Selecting Windows SDK version 10.0.26100.0 to target Windows 10.0.26300.
-- The C compiler identification is MSVC 19.52.37032.0
-- The CXX compiler identification is MSVC 19.52.37032.0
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
-- Configuring incomplete, errors occurred!
CMake Error at CMakeLists.txt:40 (message):
  Boost 1.80.0 with components (unit_test_framework) not found in
  C:/aip-labs/aip/BoostUT/build/empty-sdk/boost_1_80_0.

  Build Boost.Test with b2, see SDK/manual/sdk.md and
  BoostUT/manual/boost_ut.md
```

</details>

### Исходный раннер в Debug

<details><summary>Вывод терминала</summary>

```text
Running 15 test cases...

Test module "TimeUtilsTests" has passed with:
  15 test cases out of 15 passed
  15 assertions out of 15 passed
```

</details>

### Исходный раннер в Release

<details><summary>Вывод терминала</summary>

```text
Running 15 test cases...

Test module "TimeUtilsTests" has passed with:
  15 test cases out of 15 passed
  15 assertions out of 15 passed
```

</details>

### Дерево тестов, --list_content

<details><summary>Вывод терминала</summary>

```text
TimeUtilsTestSuite*
    TestPtimeToMillisecondsEpoch*: Test conversion of epoch time to milliseconds
    SpecialValueTest*: Test special values
    TestPtimeToMillisecondsOneSecond*: Test conversion of 1 second after epoch to milliseconds
    TestPtimeToMillisecondsMilliseconds*: Test conversion of 5.5 seconds after epoch to milliseconds
    TestMillisecondsToPtimeEpoch*: Test conversion of 0 milliseconds to epoch
    TestMillisecondsToPtimeOneSecond*: Test conversion of 1000 milliseconds to 1 second
    TestMillisecondsToPtimeArbitrary*: Test conversion of 123456789 milliseconds to 123456789 milliseconds
    TestRoundTripConversion*: Test round trip: ptime -> milliseconds -> ptime
EpochFixtureSuite*
    TestOneDay*
    TestLeapDay*
DataDrivenSuite*
    TestRoundTripData*
        _0*
        _1*
        _2*
        _3*
        _4*
CalendarSuite*
    MonthsSuite*
        LeapYears*
            _0*
            _1*
            _2*
            _3*
            _4*
        MonthLengths*
            _0*
            _1*
            _2*
            _3*
            _4*
            _5*
            _6*
            _7*
            _8*
            _9*
            _10*
            _11*
            _12*
            _13*
            _14*
            _15*
            _16*
            _17*
            _18*
            _19*
            _20*
            _21*
            _22*
            _23*
        InvalidMonth*
    ClosedInterval*: Both endpoints are included
    HolidayAndMonthBoundary*
    YearBoundaryAndZero*
    DateRange*
    WorkdayConsistency*
        _0*
        _1*
        _2*
        _3*
        _4*
        _5*
        _6*
        _7*
        _8*
        _9*
        _10*
        _11*
        _12*
        _13*
        _14*
        _15*
        _16*
        _17*
        _18*
        _19*
        _20*
        _21*
        _22*
        _23*
        _24*
        _25*
        _26*
        _27*
        _28*
        _29*
        _30*
        _31*
        _32*
        _33*
        _34*
        _35*
        _36*
        _37*
        _38*
        _39*
        _40*
        _41*
        _42*
        _43*
        _44*
        _45*
        _46*
        _47*
        _48*
        _49*
        _50*
        _51*
        _52*
        _53*
        _54*
        _55*
        _56*
        _57*
        _58*
        _59*
        _60*
        _61*
        _62*
        _63*
        _64*
        _65*
        _66*
        _67*
        _68*
        _69*
        _70*
        _71*
        _72*
        _73*
        _74*
        _75*
        _76*
        _77*
        _78*
        _79*
        _80*
        _81*
        _82*
        _83*
        _84*
        _85*
        _86*
        _87*
        _88*
        _89*
        _90*
        _91*
        _92*
        _93*
        _94*
        _95*
        _96*
        _97*
        _98*
        _99*
```

</details>

### Журнал, --log_level=test_suite

<details><summary>Вывод терминала</summary>

```text
Running 149 test cases...
Entering test module "TimeUtilsTests"
C:\aip-labs\aip\BoostUT\tests\testTimeUtils.cpp(13): Entering test suite "TimeUtilsTestSuite"
C:\aip-labs\aip\BoostUT\tests\testTimeUtils.cpp(15): Entering test case "TestPtimeToMillisecondsEpoch"
C:\aip-labs\aip\BoostUT\tests\testTimeUtils.cpp(15): Leaving test case "TestPtimeToMillisecondsEpoch"; testing time: 42us
C:\aip-labs\aip\BoostUT\tests\testTimeUtils.cpp(22): Entering test case "SpecialValueTest"
C:\aip-labs\aip\BoostUT\tests\testTimeUtils.cpp(22): Leaving test case "SpecialValueTest"; testing time: 26us
C:\aip-labs\aip\BoostUT\tests\testTimeUtils.cpp(28): Entering test case "TestPtimeToMillisecondsOneSecond"
C:\aip-labs\aip\BoostUT\tests\testTimeUtils.cpp(28): Leaving test case "TestPtimeToMillisecondsOneSecond"; testing time: 33us
C:\aip-labs\aip\BoostUT\tests\testTimeUtils.cpp(36): Entering test case "TestPtimeToMillisecondsMilliseconds"
C:\aip-labs\aip\BoostUT\tests\testTimeUtils.cpp(36): Leaving test case "TestPtimeToMillisecondsMilliseconds"; testing time: 26us
C:\aip-labs\aip\BoostUT\tests\testTimeUtils.cpp(44): Entering test case "TestMillisecondsToPtimeEpoch"
C:\aip-labs\aip\BoostUT\tests\testTimeUtils.cpp(44): Leaving test case "TestMillisecondsToPtimeEpoch"; testing time: 33us
C:\aip-labs\aip\BoostUT\tests\testTimeUtils.cpp(51): Entering test case "TestMillisecondsToPtimeOneSecond"
C:\aip-labs\aip\BoostUT\tests\testTimeUtils.cpp(51): Leaving test case "TestMillisecondsToPtimeOneSecond"; testing time: 31us
C:\aip-labs\aip\BoostUT\tests\testTimeUtils.cpp(59): Entering test case "TestMillisecondsToPtimeArbitrary"
C:\aip-labs\aip\BoostUT\tests\testTimeUtils.cpp(59): Leaving test case "TestMillisecondsToPtimeArbitrary"; testing time: 27us
C:\aip-labs\aip\BoostUT\tests\testTimeUtils.cpp(67): Entering test case "TestRoundTripConversion"
C:\aip-labs\aip\BoostUT\tests\testTimeUtils.cpp(67): Leaving test case "TestRoundTripConversion"; testing time: 31us
C:\aip-labs\aip\BoostUT\tests\testTimeUtils.cpp(13): Leaving test suite "TimeUtilsTestSuite"; testing time: 539us
C:\aip-labs\aip\BoostUT\tests\testTimeUtils.cpp(88): Entering test suite "EpochFixtureSuite"
C:\aip-labs\aip\BoostUT\tests\testTimeUtils.cpp(90): Entering test case "TestOneDay"
C:\aip-labs\aip\BoostUT\tests\testTimeUtils.cpp(90): Leaving test case "TestOneDay"; testing time: 28us
C:\aip-labs\aip\BoostUT\tests\testTimeUtils.cpp(95): Entering test case "TestLeapDay"
C:\aip-labs\aip\BoostUT\tests\testTimeUtils.cpp(95): Leaving test case "TestLeapDay"; testing time: 31us
C:\aip-labs\aip\BoostUT\tests\testTimeUtils.cpp(88): Leaving test suite "EpochFixtureSuite"; testing time: 131us
C:\aip-labs\aip\BoostUT\tests\testTimeUtils.cpp(106): Entering test suite "DataDrivenSuite"
C:\aip-labs\aip\BoostUT\tests\testTimeUtils.cpp(110): Entering test suite "TestRoundTripData"
C:\aip-labs\aip\BoostUT\tests\testTimeUtils.cpp(110): Entering test case "_0"
C:\aip-labs\aip\BoostUT\tests\testTimeUtils.cpp(110): Leaving test case "_0"; testing time: 42us
C:\aip-labs\aip\BoostUT\tests\testTimeUtils.cpp(110): Entering test case "_1"
C:\aip-labs\aip\BoostUT\tests\testTimeUtils.cpp(110): Leaving test case "_1"; testing time: 34us
C:\aip-labs\aip\BoostUT\tests\testTimeUtils.cpp(110): Entering test case "_2"
C:\aip-labs\aip\BoostUT\tests\testTimeUtils.cpp(110): Leaving test case "_2"; testing time: 33us
C:\aip-labs\aip\BoostUT\tests\testTimeUtils.cpp(110): Entering test case "_3"
C:\aip-labs\aip\BoostUT\tests\testTimeUtils.cpp(110): Leaving test case "_3"; testing time: 33us
C:\aip-labs\aip\BoostUT\tests\testTimeUtils.cpp(110): Entering test case "_4"
C:\aip-labs\aip\BoostUT\tests\testTimeUtils.cpp(110): Leaving test case "_4"; testing time: 33us
C:\aip-labs\aip\BoostUT\tests\testTimeUtils.cpp(110): Leaving test suite "TestRoundTripData"; testing time: 350us
C:\aip-labs\aip\BoostUT\tests\testTimeUtils.cpp(106): Leaving test suite "DataDrivenSuite"; testing time: 384us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(31): Entering test suite "CalendarSuite"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(33): Entering test suite "MonthsSuite"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(35): Entering test suite "LeapYears"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(35): Entering test case "_0"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(35): Leaving test case "_0"; testing time: 45us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(35): Entering test case "_1"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(35): Leaving test case "_1"; testing time: 35us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(35): Entering test case "_2"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(35): Leaving test case "_2"; testing time: 35us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(35): Entering test case "_3"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(35): Leaving test case "_3"; testing time: 35us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(35): Entering test case "_4"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(35): Leaving test case "_4"; testing time: 34us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(35): Leaving test suite "LeapYears"; testing time: 359us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(39): Entering test suite "MonthLengths"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(39): Entering test case "_0"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(39): Leaving test case "_0"; testing time: 43us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(39): Entering test case "_1"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(39): Leaving test case "_1"; testing time: 46us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(39): Entering test case "_2"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(39): Leaving test case "_2"; testing time: 36us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(39): Entering test case "_3"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(39): Leaving test case "_3"; testing time: 36us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(39): Entering test case "_4"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(39): Leaving test case "_4"; testing time: 34us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(39): Entering test case "_5"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(39): Leaving test case "_5"; testing time: 34us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(39): Entering test case "_6"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(39): Leaving test case "_6"; testing time: 34us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(39): Entering test case "_7"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(39): Leaving test case "_7"; testing time: 34us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(39): Entering test case "_8"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(39): Leaving test case "_8"; testing time: 34us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(39): Entering test case "_9"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(39): Leaving test case "_9"; testing time: 34us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(39): Entering test case "_10"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(39): Leaving test case "_10"; testing time: 34us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(39): Entering test case "_11"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(39): Leaving test case "_11"; testing time: 34us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(39): Entering test case "_12"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(39): Leaving test case "_12"; testing time: 35us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(39): Entering test case "_13"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(39): Leaving test case "_13"; testing time: 34us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(39): Entering test case "_14"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(39): Leaving test case "_14"; testing time: 38us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(39): Entering test case "_15"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(39): Leaving test case "_15"; testing time: 34us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(39): Entering test case "_16"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(39): Leaving test case "_16"; testing time: 34us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(39): Entering test case "_17"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(39): Leaving test case "_17"; testing time: 34us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(39): Entering test case "_18"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(39): Leaving test case "_18"; testing time: 34us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(39): Entering test case "_19"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(39): Leaving test case "_19"; testing time: 34us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(39): Entering test case "_20"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(39): Leaving test case "_20"; testing time: 34us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(39): Entering test case "_21"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(39): Leaving test case "_21"; testing time: 34us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(39): Entering test case "_22"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(39): Leaving test case "_22"; testing time: 34us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(39): Entering test case "_23"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(39): Leaving test case "_23"; testing time: 34us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(39): Leaving test suite "MonthLengths"; testing time: 1683us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(44): Entering test case "InvalidMonth"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(44): Leaving test case "InvalidMonth"; testing time: 107us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(33): Leaving test suite "MonthsSuite"; testing time: 2256us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(51): Entering test case "ClosedInterval"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(51): Leaving test case "ClosedInterval"; testing time: 60us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(59): Entering test case "HolidayAndMonthBoundary"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(59): Leaving test case "HolidayAndMonthBoundary"; testing time: 47us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(67): Entering test case "YearBoundaryAndZero"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(67): Leaving test case "YearBoundaryAndZero"; testing time: 52us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(75): Entering test case "DateRange"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(75): Leaving test case "DateRange"; testing time: 65us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test suite "WorkdayConsistency"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_0"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_0"; testing time: 68us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_1"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_1"; testing time: 76us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_2"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_2"; testing time: 80us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_3"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_3"; testing time: 58us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_4"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_4"; testing time: 74us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_5"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_5"; testing time: 74us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_6"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_6"; testing time: 70us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_7"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_7"; testing time: 70us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_8"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_8"; testing time: 56us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_9"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_9"; testing time: 65us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_10"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_10"; testing time: 56us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_11"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_11"; testing time: 54us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_12"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_12"; testing time: 53us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_13"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_13"; testing time: 66us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_14"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_14"; testing time: 78us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_15"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_15"; testing time: 61us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_16"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_16"; testing time: 69us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_17"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_17"; testing time: 56us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_18"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_18"; testing time: 72us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_19"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_19"; testing time: 71us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_20"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_20"; testing time: 54us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_21"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_21"; testing time: 53us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_22"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_22"; testing time: 80us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_23"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_23"; testing time: 72us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_24"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_24"; testing time: 77us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_25"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_25"; testing time: 80us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_26"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_26"; testing time: 71us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_27"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_27"; testing time: 61us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_28"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_28"; testing time: 59us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_29"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_29"; testing time: 82us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_30"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_30"; testing time: 58us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_31"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_31"; testing time: 73us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_32"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_32"; testing time: 62us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_33"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_33"; testing time: 71us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_34"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_34"; testing time: 68us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_35"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_35"; testing time: 52us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_36"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_36"; testing time: 65us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_37"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_37"; testing time: 53us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_38"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_38"; testing time: 60us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_39"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_39"; testing time: 67us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_40"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_40"; testing time: 71us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_41"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_41"; testing time: 63us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_42"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_42"; testing time: 56us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_43"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_43"; testing time: 53us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_44"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_44"; testing time: 61us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_45"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_45"; testing time: 80us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_46"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_46"; testing time: 62us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_47"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_47"; testing time: 58us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_48"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_48"; testing time: 66us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_49"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_49"; testing time: 54us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_50"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_50"; testing time: 75us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_51"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_51"; testing time: 70us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_52"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_52"; testing time: 57us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_53"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_53"; testing time: 63us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_54"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_54"; testing time: 67us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_55"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_55"; testing time: 80us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_56"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_56"; testing time: 69us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_57"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_57"; testing time: 65us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_58"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_58"; testing time: 53us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_59"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_59"; testing time: 76us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_60"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_60"; testing time: 136us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_61"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_61"; testing time: 75us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_62"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_62"; testing time: 60us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_63"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_63"; testing time: 65us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_64"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_64"; testing time: 54us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_65"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_65"; testing time: 51us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_66"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_66"; testing time: 79us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_67"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_67"; testing time: 80us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_68"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_68"; testing time: 80us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_69"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_69"; testing time: 68us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_70"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_70"; testing time: 76us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_71"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_71"; testing time: 63us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_72"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_72"; testing time: 60us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_73"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_73"; testing time: 51us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_74"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_74"; testing time: 54us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_75"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_75"; testing time: 58us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_76"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_76"; testing time: 72us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_77"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_77"; testing time: 59us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_78"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_78"; testing time: 65us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_79"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_79"; testing time: 71us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_80"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_80"; testing time: 55us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_81"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_81"; testing time: 69us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_82"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_82"; testing time: 70us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_83"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_83"; testing time: 77us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_84"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_84"; testing time: 52us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_85"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_85"; testing time: 57us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_86"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_86"; testing time: 78us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_87"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_87"; testing time: 62us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_88"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_88"; testing time: 60us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_89"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_89"; testing time: 57us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_90"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_90"; testing time: 71us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_91"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_91"; testing time: 73us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_92"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_92"; testing time: 61us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_93"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_93"; testing time: 64us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_94"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_94"; testing time: 67us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_95"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_95"; testing time: 57us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_96"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_96"; testing time: 69us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_97"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_97"; testing time: 68us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_98"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_98"; testing time: 57us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Entering test case "_99"
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test case "_99"; testing time: 53us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(87): Leaving test suite "WorkdayConsistency"; testing time: 10285us
C:\aip-labs\aip\BoostUT\tests\testCalendar.cpp(31): Leaving test suite "CalendarSuite"; testing time: 13056us
Leaving test module "TimeUtilsTests"; testing time: 14251us

*** No errors detected
```

</details>

### Подробный отчёт, --report_level=detailed

<details><summary>Вывод терминала</summary>

```text
Running 149 test cases...

Test module "TimeUtilsTests" has passed with:
  149 test cases out of 149 passed
  263 assertions out of 263 passed

  Test suite "TimeUtilsTestSuite" has passed with:
    8 test cases out of 8 passed
    8 assertions out of 8 passed

    Test case "TimeUtilsTestSuite/TestPtimeToMillisecondsEpoch" has passed with:
      1 assertion out of 1 passed

    Test case "TimeUtilsTestSuite/SpecialValueTest" has passed with:
      1 assertion out of 1 passed

    Test case "TimeUtilsTestSuite/TestPtimeToMillisecondsOneSecond" has passed with:
      1 assertion out of 1 passed

    Test case "TimeUtilsTestSuite/TestPtimeToMillisecondsMilliseconds" has passed with:
      1 assertion out of 1 passed

    Test case "TimeUtilsTestSuite/TestMillisecondsToPtimeEpoch" has passed with:
      1 assertion out of 1 passed

    Test case "TimeUtilsTestSuite/TestMillisecondsToPtimeOneSecond" has passed with:
      1 assertion out of 1 passed

    Test case "TimeUtilsTestSuite/TestMillisecondsToPtimeArbitrary" has passed with:
      1 assertion out of 1 passed

    Test case "TimeUtilsTestSuite/TestRoundTripConversion" has passed with:
      1 assertion out of 1 passed

  Test suite "EpochFixtureSuite" has passed with:
    2 test cases out of 2 passed
    2 assertions out of 2 passed

    Test case "EpochFixtureSuite/TestOneDay" has passed with:
      1 assertion out of 1 passed

    Test case "EpochFixtureSuite/TestLeapDay" has passed with:
      1 assertion out of 1 passed

  Test suite "DataDrivenSuite" has passed with:
    5 test cases out of 5 passed
    5 assertions out of 5 passed

    Test suite "DataDrivenSuite/TestRoundTripData" has passed with:
      5 test cases out of 5 passed
      5 assertions out of 5 passed

      Test case "DataDrivenSuite/TestRoundTripData/_0" has passed with:
        1 assertion out of 1 passed

      Test case "DataDrivenSuite/TestRoundTripData/_1" has passed with:
        1 assertion out of 1 passed

      Test case "DataDrivenSuite/TestRoundTripData/_2" has passed with:
        1 assertion out of 1 passed

      Test case "DataDrivenSuite/TestRoundTripData/_3" has passed with:
        1 assertion out of 1 passed

      Test case "DataDrivenSuite/TestRoundTripData/_4" has passed with:
        1 assertion out of 1 passed

  Test suite "CalendarSuite" has passed with:
    134 test cases out of 134 passed
    248 assertions out of 248 passed

    Test suite "CalendarSuite/MonthsSuite" has passed with:
      30 test cases out of 30 passed
      31 assertions out of 31 passed

      Test suite "CalendarSuite/MonthsSuite/LeapYears" has passed with:
        5 test cases out of 5 passed
        5 assertions out of 5 passed

        Test case "CalendarSuite/MonthsSuite/LeapYears/_0" has passed with:
          1 assertion out of 1 passed

        Test case "CalendarSuite/MonthsSuite/LeapYears/_1" has passed with:
          1 assertion out of 1 passed

        Test case "CalendarSuite/MonthsSuite/LeapYears/_2" has passed with:
          1 assertion out of 1 passed

        Test case "CalendarSuite/MonthsSuite/LeapYears/_3" has passed with:
          1 assertion out of 1 passed

        Test case "CalendarSuite/MonthsSuite/LeapYears/_4" has passed with:
          1 assertion out of 1 passed

      Test suite "CalendarSuite/MonthsSuite/MonthLengths" has passed with:
        24 test cases out of 24 passed
        24 assertions out of 24 passed

        Test case "CalendarSuite/MonthsSuite/MonthLengths/_0" has passed with:
          1 assertion out of 1 passed

        Test case "CalendarSuite/MonthsSuite/MonthLengths/_1" has passed with:
          1 assertion out of 1 passed

        Test case "CalendarSuite/MonthsSuite/MonthLengths/_2" has passed with:
          1 assertion out of 1 passed

        Test case "CalendarSuite/MonthsSuite/MonthLengths/_3" has passed with:
          1 assertion out of 1 passed

        Test case "CalendarSuite/MonthsSuite/MonthLengths/_4" has passed with:
          1 assertion out of 1 passed

        Test case "CalendarSuite/MonthsSuite/MonthLengths/_5" has passed with:
          1 assertion out of 1 passed

        Test case "CalendarSuite/MonthsSuite/MonthLengths/_6" has passed with:
          1 assertion out of 1 passed

        Test case "CalendarSuite/MonthsSuite/MonthLengths/_7" has passed with:
          1 assertion out of 1 passed

        Test case "CalendarSuite/MonthsSuite/MonthLengths/_8" has passed with:
          1 assertion out of 1 passed

        Test case "CalendarSuite/MonthsSuite/MonthLengths/_9" has passed with:
          1 assertion out of 1 passed

        Test case "CalendarSuite/MonthsSuite/MonthLengths/_10" has passed with:
          1 assertion out of 1 passed

        Test case "CalendarSuite/MonthsSuite/MonthLengths/_11" has passed with:
          1 assertion out of 1 passed

        Test case "CalendarSuite/MonthsSuite/MonthLengths/_12" has passed with:
          1 assertion out of 1 passed

        Test case "CalendarSuite/MonthsSuite/MonthLengths/_13" has passed with:
          1 assertion out of 1 passed

        Test case "CalendarSuite/MonthsSuite/MonthLengths/_14" has passed with:
          1 assertion out of 1 passed

        Test case "CalendarSuite/MonthsSuite/MonthLengths/_15" has passed with:
          1 assertion out of 1 passed

        Test case "CalendarSuite/MonthsSuite/MonthLengths/_16" has passed with:
          1 assertion out of 1 passed

        Test case "CalendarSuite/MonthsSuite/MonthLengths/_17" has passed with:
          1 assertion out of 1 passed

        Test case "CalendarSuite/MonthsSuite/MonthLengths/_18" has passed with:
          1 assertion out of 1 passed

        Test case "CalendarSuite/MonthsSuite/MonthLengths/_19" has passed with:
          1 assertion out of 1 passed

        Test case "CalendarSuite/MonthsSuite/MonthLengths/_20" has passed with:
          1 assertion out of 1 passed

        Test case "CalendarSuite/MonthsSuite/MonthLengths/_21" has passed with:
          1 assertion out of 1 passed

        Test case "CalendarSuite/MonthsSuite/MonthLengths/_22" has passed with:
          1 assertion out of 1 passed

        Test case "CalendarSuite/MonthsSuite/MonthLengths/_23" has passed with:
          1 assertion out of 1 passed

      Test case "CalendarSuite/MonthsSuite/InvalidMonth" has passed with:
        2 assertions out of 2 passed

    Test case "CalendarSuite/ClosedInterval" has passed with:
      4 assertions out of 4 passed

    Test case "CalendarSuite/HolidayAndMonthBoundary" has passed with:
      4 assertions out of 4 passed

    Test case "CalendarSuite/YearBoundaryAndZero" has passed with:
      5 assertions out of 5 passed

    Test case "CalendarSuite/DateRange" has passed with:
      4 assertions out of 4 passed

    Test suite "CalendarSuite/WorkdayConsistency" has passed with:
      100 test cases out of 100 passed
      200 assertions out of 200 passed

      Test case "CalendarSuite/WorkdayConsistency/_0" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_1" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_2" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_3" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_4" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_5" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_6" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_7" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_8" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_9" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_10" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_11" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_12" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_13" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_14" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_15" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_16" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_17" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_18" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_19" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_20" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_21" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_22" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_23" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_24" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_25" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_26" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_27" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_28" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_29" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_30" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_31" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_32" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_33" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_34" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_35" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_36" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_37" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_38" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_39" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_40" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_41" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_42" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_43" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_44" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_45" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_46" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_47" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_48" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_49" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_50" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_51" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_52" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_53" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_54" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_55" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_56" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_57" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_58" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_59" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_60" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_61" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_62" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_63" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_64" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_65" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_66" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_67" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_68" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_69" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_70" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_71" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_72" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_73" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_74" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_75" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_76" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_77" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_78" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_79" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_80" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_81" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_82" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_83" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_84" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_85" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_86" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_87" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_88" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_89" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_90" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_91" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_92" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_93" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_94" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_95" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_96" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_97" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_98" has passed with:
        2 assertions out of 2 passed

      Test case "CalendarSuite/WorkdayConsistency/_99" has passed with:
        2 assertions out of 2 passed
```

</details>

### Запуск набора, --run_test=CalendarSuite

<details><summary>Вывод терминала</summary>

```text
Running 134 test cases...

Test module "TimeUtilsTests" has passed with:
  134 test cases out of 149 passed
  15 test cases out of 149 skipped
  248 assertions out of 248 passed
```

</details>

### Запуск теста, --run_test=CalendarSuite/ClosedInterval

<details><summary>Вывод терминала</summary>

```text
Running 1 test case...

Test module "TimeUtilsTests" has passed with:
  1 test case out of 149 passed
  148 test cases out of 149 skipped
  4 assertions out of 4 passed
```

</details>

### Контролируемый провал

<details><summary>Вывод терминала</summary>

```text
Running 1 test case...
C:/aip-labs/aip/BoostUT/tests/testCalendar.cpp(53): error: in "CalendarSuite/ClosedInterval": check CountWorkdays(friday, friday) == 1 has failed [0 != 1]
C:/aip-labs/aip/BoostUT/tests/testCalendar.cpp(54): error: in "CalendarSuite/ClosedInterval": check CountWorkdays(friday, date(2024, 5, 6)) == 2 has failed [1 != 2]

*** 2 failures are detected in the test module "TimeUtilsTests"
```

</details>

### Итог Debug

<details><summary>Вывод терминала</summary>

```text
Running 149 test cases...

Test module "TimeUtilsTests" has passed with:
  149 test cases out of 149 passed
  263 assertions out of 263 passed
```

</details>

### Итог Release

<details><summary>Вывод терминала</summary>

```text

Running 149 test cases...
Test module "TimeUtilsTests" has passed with:
  149 test cases out of 149 passed
  263 assertions out of 263 passed
```

</details>

### CTest Debug

<details><summary>Вывод терминала</summary>

```text
Test project C:/aip-labs/aip/BoostUT/build
    Start 1: BoostUTTests
1/1 Test #1: BoostUTTests .....................   Passed    0.02 sec

100% tests passed out of 1

Total Test time (real) =   0.04 sec
```

</details>

### CTest Release

<details><summary>Вывод терминала</summary>

```text
Test project C:/aip-labs/aip/BoostUT/build
    Start 1: BoostUTTests
1/1 Test #1: BoostUTTests .....................   Passed    0.01 sec

100% tests passed out of 1

Total Test time (real) =   0.02 sec
```

</details>

### Фрагмент JUnit XML

```xml
<?xml version="1.0" encoding="UTF-8"?>
<testsuite tests="149" skipped="0" errors="0" failures="0" id="0" name="TimeUtilsTests" time="0.012242">
<testcase assertions="1" classname="TimeUtilsTestSuite" name="TestPtimeToMillisecondsEpoch" time="4.9e-05">
</testcase>
<testcase assertions="1" classname="TimeUtilsTestSuite" name="SpecialValueTest" time="3e-05">
</testcase>
```

## Контрольные вопросы

1. **Что даёт Boost.Test по сравнению с ручным раннером?** Он регистрирует и группирует тесты, выполняет фильтрацию, предоставляет проверки с диагностикой, фикстуры, наборы данных и машинные отчёты.
2. **Какие есть способы подключения?** При статическом подключении нужен обычный заголовок `boost/test/unit_test.hpp` и статическая библиотека. При динамическом дополнительно задают `BOOST_TEST_DYN_LINK`, линкуются с импортной библиотекой, а DLL должна быть доступна при запуске. Для header-only подключают `boost/test/included/unit_test.hpp` в одном файле, который компилирует реализацию фреймворка. Другим файлам раннера достаточно обычного заголовка.
3. **Зачем `BOOST_TEST_MODULE`?** Он задаёт имя модуля и включает стандартную инициализацию тестового приложения. Заголовок читает макрос во время обработки, поэтому определение должно предшествовать включению заголовка и встречаться ровно в одной единице трансляции. Иначе могут отсутствовать либо дублироваться точки входа и инициализации.
4. **Чем отличаются WARN, CHECK и REQUIRE?** WARN выдаёт предупреждение и продолжает тест без фиксации сбоя. CHECK фиксирует ошибку и продолжает текущий тест. REQUIRE фиксирует ошибку и прерывает текущий тест. Например, проверка найденного итератора должна прервать тест до его разыменования.
5. **Зачем `BOOST_TEST`?** Для поддерживаемых выражений он раскладывает сравнение на операнды и при ошибке печатает их значения. `BOOST_CHECK` получает булево условие и обычно выводит запись самого условия без значений операндов.
6. **Как сравнивать числа с плавающей точкой?** Для ненулевых величин можно задать относительный допуск через `tt::tolerance`. Относительное отклонение от нуля не определено через деление на ноль, поэтому малость остатка проверяют абсолютной границей через `BOOST_CHECK_SMALL`.
7. **Что такое фикстура и сколько экземпляров создаётся?** Она задаёт начальное состояние и освобождение ресурсов теста. Для пяти тестов в `BOOST_FIXTURE_TEST_SUITE` создаётся пять экземпляров, по одному на тест. `BOOST_TEST_GLOBAL_FIXTURE` регистрирует один экземпляр на весь запуск модуля.
8. **Зачем отдельные случаи данных?** Каждый случай можно найти в дереве, запустить отдельно и увидеть его результат. Провал одной строки не мешает выполнению остальных. `^` объединяет элементы попарно, `*` строит декартово произведение, `+` последовательно объединяет наборы.
9. **Почему разная видимость зависимостей CMake?** Заголовок `BoostUT` использует типы Boost, поэтому `Boost::headers` передаётся потребителям через PUBLIC. `Boost::unit_test_framework` нужен самому раннеру. PRIVATE для заголовков лишит потребителей гарантированного пути к Boost, а PUBLIC для Boost.Test объявит излишнее транзитивное требование.
10. **Почему один тест CTest?** CMake один раз вызывает `add_test` для процесса раннера. Для регистрации двух наборов можно добавить два вызова `add_test` с разными именами и разными аргументами `--run_test=...`.
11. **Зачем метки и случайный порядок?** Метки позволяют включать или исключать группы по свойству, независимо от структуры наборов. Перемешивание порядка помогает найти зависимость тестов от состояния, оставленного предыдущим тестом. Явное значение генератора позволяет повторить порядок.
12. **Для чего JUnit XML?** Системы CI читают этот формат, чтобы показывать отдельные случаи, длительность и причины ошибок и сохранять результаты между сборками.

## Вывод

Календарный модуль учитывает границы интервала, выходные, праздники и переходы между месяцами и годами. Обе сборки прошли 149 тестовых случаев и 263 проверки. Контролируемый сбой подтвердил, что тесты обнаруживают потерю правой границы.
