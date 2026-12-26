# Лабораторная работа № 6. Serialization

- **Выполнил студент** — Рыбка Иосиф Эдуардович, 1-й курс.
- **Группа** — ИВТ2.
- **Вариант № 1** — настройки подключения к базе данных.
- **Итоговый коммит реализации** — [49dbe0d](https://github.com/rybka81/aip-labs-rybka/commit/49dbe0dc1577dfdf25c646f6a1248499868c34f1).

## Цель работы

Освоить текстовые и XML-архивы Boost.Serialization, научиться версионировать структуры, проверять совместимость старых файлов и тестировать миграцию данных с изменением единиц измерения.

## Окружение и сборка

Windows x64, Visual Studio 2026 Community, C++17, MSVC 19.52.37032 с инструментарием 14.52, CMake 4.5.1, Boost 1.80.0. Библиотеки статические с динамической средой выполнения MSVC, конфигурации Debug и Release.

Команда сборки Boost.Test приведена для ранее установленного компонента из лабораторной № 4. В рамках текущей работы Boost.Test повторно не собирался. Вторая команда реально выполнена из каталога `%WORKSDK%\boost_1_80_0` в PowerShell. Настройка инструментария взята из существующего `project-config-145.jam`.

```powershell
.\b2.exe stage --project-config=project-config-145.jam toolset=msvc-14.5 --with-program_options --with-test address-model=64 link=static runtime-link=shared threading=multi 'variant=debug,release' -j8
.\b2.exe stage --project-config=project-config-145.jam toolset=msvc-14.5 --with-serialization address-model=64 link=static runtime-link=shared threading=multi 'variant=debug,release' -j8
```

Команды конфигурации, сборки и запуска из корня репозитория.

```powershell
$env:WORKSDK = 'C:/aip-labs/aip/SDK/build/worksdk'
cmake -S Serialization -B Serialization/build -G 'Visual Studio 18 2026' -A x64
foreach ($config in 'Debug', 'Release') {
    cmake --build Serialization/build --config $config
    ctest --test-dir Serialization/build -C $config --output-on-failure
    Push-Location Serialization/build
    try { & "./$config/SerializationDemo.exe" } finally { Pop-Location }
}
```

Для исходного шаблона использовался дополнительный флаг `-DCMAKE_CXX_FLAGS="/DWIN32 /D_WINDOWS /W3 /GR /EHsc /DBOOST_ALL_NO_LIB"`, чтобы отключить автоподстановку старого имени Boost 1.80.0 под MSVC. В итоговой конфигурации определение `BOOST_ALL_NO_LIB` задаёт сама цель `Serialization`. Раннер и демоприложение наследуют его. `SerializationDemo` получает путь к заголовкам и зависимость `Boost::serialization` через публичный интерфейс статической библиотеки, поэтому дополнительных путей и линковки с Boost в его цели не требуется. Boost.Test нужен только раннеру.

## Общая часть

У `SHttpServerSettings` появилась версия 4 и поле `timeout_ms` типа `std::uint32_t`. В архивах версий 1–3 поле отсутствует, при загрузке оно получает значение 30000. Эталон `settings_v4.xml` сгенерирован демоприложением с тайм-аутом 45000. Текущая версия проверяется по эталону и круговым преобразованием с другим значением. Миграции v1, v2 и v3 проверяются на прежних эталонах.

Функции `SaveToXml` и `LoadFromXml` проверяются с временным каталогом из `std::filesystem::temp_directory_path`. Фикстура удаляет созданный ею каталог после случая. При отсутствии файла загрузка возвращает `false`. Загрузка сначала заполняет временный объект, затем заменяет результат после чтения архива. Так отсутствующие в старой версии поля получают значения по умолчанию даже при загрузке в уже заполненный объект.

Для `settings_v99.xml` в копии рабочего архива v4 изменён только атрибут версии класса. До введения проверки раннер загрузил файл и прочитал тайм-аут 45000. После добавления проверки `BOOST_CHECK_EXCEPTION` подтвердил `archive_exception::unsupported_class_version`. Для проверки обратной совместимости в `serialize` временно переставлены `ip` и `port`. Три теста миграции завершились ошибкой чтения. После восстановления порядка весь набор прошёл.

## Вариант № 1. SDbSettings

| Версия | Изменение | Коммит программы и эталона |
| --- | --- | --- |
| 1 | Поля `host`, `port`, `user`, целочисленный `timeout` в секундах | [9f1a094](https://github.com/rybka81/aip-labs-rybka/commit/9f1a094a3fde972583e53b7f58bce387aafa9d4b) |
| 2 | Добавлен вектор `replicas` | [fbb738f](https://github.com/rybka81/aip-labs-rybka/commit/fbb738f22a4cc6ce5ce25dcfa32a554e40ddea8f) |
| 3 | Поле `timeout_ms` заменяет `timeout` | [744df3f](https://github.com/rybka81/aip-labs-rybka/commit/744df3f4fe17aab31d9c35621202dd2797848973) |
| 4 | Добавлена словарная коллекция `options` | [49dbe0d](https://github.com/rybka81/aip-labs-rybka/commit/49dbe0dc1577dfdf25c646f6a1248499868c34f1) |

Каждый `db_settings_vN.xml` получен запуском собственной сборки `SerializationDemo` соответствующей версии, проверен по атрибуту версии и побайтово скопирован в `test/assets`. Обычные результаты запусков записаны внутри `build`.

`BOOST_CLASS_VERSION` задаёт текущую версию класса. При загрузке v1 и v2 программа читает старый тег `timeout` в том же месте, где он записывался. Проверка отклоняет отрицательные секунды и значения больше `UINT32_MAX / 1000` до умножения. Для v3 и v4 читается `timeout_ms`. В v1 список реплик пуст, а в v1–v3 словарь опций пуст. Ошибка миграции оставляет переданный объект без изменений.

В `DbSettings.cpp` общая пара шаблонов `Save<Archive>` и `Load<Archive>` работает с XML и текстом. Обёртки выбирают конкретный тип архива. Данные записываются с одинаковыми исходными значениями и одинаковым режимом файлового потока. Тесты, управляемые данными, загружают четыре эталона и проверяют декартово произведение двух форматов и состояний двух контейнеров. Ещё два набора проверяют ноль, верхнюю допустимую границу секунд, отрицательное значение и переполнение. Отдельные случаи проверяют отсутствие файла в обоих форматах.

В XML `class_id` идентифицирует тип внутри архива, `tracking_level` отмечает режим отслеживания объектов, `version` в `db_settings` показывает версию класса. Атрибут `version="19"` у корня `boost_serialization` относится к формату самого архива. Внутри коллекции `count` задаёт число элементов, `item_version` относится к версии представления элемента.

В текстовом содержимом тегов Boost.XML записал `<`, `>`, `&`, двойные и одинарные кавычки как `&lt;`, `&gt;`, `&amp;`, `&quot;` и `&apos;`. При чтении сущности снова превращаются в исходные символы. Кириллица записана байтами UTF-8. Тесты двух форматов сравнивают загруженные строки с исходными.

## Измеренные размеры архивов

В каждой строке XML и текстовый файл содержат одни и те же настройки, записанные одним запуском демоприложения. Измерение выполнено через `std::filesystem::file_size`.

| Версия исходных данных | XML, байт | Текст, байт |
| --- | ---: | ---: |
| v1 | 348 | 69 |
| v2 | 545 | 129 |
| v3 | 554 | 132 |
| v4 | 950 | 243 |

## Эталонные XML-архивы SDbSettings

### Версия 1

```xml
<?xml version="1.0" encoding="UTF-8" standalone="yes" ?>
<!DOCTYPE boost_serialization>
<boost_serialization signature="serialization::archive" version="19">
<db_settings class_id="0" tracking_level="0" version="1">
	<host>db.example.test</host>
	<port>6432</port>
	<user>reader</user>
	<timeout>45</timeout>
</db_settings>
</boost_serialization>
```

### Версия 2

```xml
<?xml version="1.0" encoding="UTF-8" standalone="yes" ?>
<!DOCTYPE boost_serialization>
<boost_serialization signature="serialization::archive" version="19">
<db_settings class_id="0" tracking_level="0" version="2">
	<host>db.example.test</host>
	<port>6432</port>
	<user>reader</user>
	<timeout>45</timeout>
	<replicas class_id="1" tracking_level="0" version="0">
		<count>2</count>
		<item_version>0</item_version>
		<item>replica-a.example.test</item>
		<item>replica-b.example.test</item>
	</replicas>
</db_settings>
</boost_serialization>
```

### Версия 3

```xml
<?xml version="1.0" encoding="UTF-8" standalone="yes" ?>
<!DOCTYPE boost_serialization>
<boost_serialization signature="serialization::archive" version="19">
<db_settings class_id="0" tracking_level="0" version="3">
	<host>db.example.test</host>
	<port>6432</port>
	<user>reader</user>
	<timeout_ms>45250</timeout_ms>
	<replicas class_id="1" tracking_level="0" version="0">
		<count>2</count>
		<item_version>0</item_version>
		<item>replica-a.example.test</item>
		<item>replica-b.example.test</item>
	</replicas>
</db_settings>
</boost_serialization>
```

### Версия 4

```xml
<?xml version="1.0" encoding="UTF-8" standalone="yes" ?>
<!DOCTYPE boost_serialization>
<boost_serialization signature="serialization::archive" version="19">
<db_settings class_id="0" tracking_level="0" version="4">
	<host>db.example.test</host>
	<port>6432</port>
	<user>reader</user>
	<timeout_ms>45250</timeout_ms>
	<replicas class_id="1" tracking_level="0" version="0">
		<count>2</count>
		<item_version>0</item_version>
		<item>replica-a.example.test</item>
		<item>replica-b.example.test</item>
	</replicas>
	<options class_id="2" tracking_level="0" version="0">
		<count>2</count>
		<item_version>0</item_version>
		<item class_id="3" tracking_level="0" version="0">
			<first>application_name</first>
			<second>Отчёт &lt;данные&gt; &amp; &quot;кавычки&quot; &apos;тест&apos;</second>
		</item>
		<item>
			<first>sslmode</first>
			<second>require</second>
		</item>
	</options>
</db_settings>
</boost_serialization>
```

## Протоколы запусков

### Фрагмент вывода b2

```text
    - serialization            : building
common.copy C:\aip-labs\aip\SDK\build\worksdk\boost_1_80_0\stage\lib\libboost_serialization-vc145-mt-x64-1_80.lib
common.copy C:\aip-labs\aip\SDK\build\worksdk\boost_1_80_0\stage\lib\libboost_serialization-vc145-mt-gd-x64-1_80.lib
...updated 128 targets...
```

### Конфигурация исходного шаблона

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
-- Boost toolset is unknown (compiler MSVC 19.52.37032.0)
-- Boost toolset is unknown (compiler MSVC 19.52.37032.0)
-- Serialization: Boost 1.80.0 found: C:/aip-labs/aip/SDK/build/worksdk/boost_1_80_0/stage/lib/cmake/Boost-1.80.0
-- Configuring done (4.4s)
-- Generating done (0.2s)
-- Build files have been written to: C:/aip-labs/aip/Serialization/build
```

</details>

### Итоговая конфигурация CMake

<details><summary>Вывод терминала</summary>

```text
-- Selecting Windows SDK version 10.0.26100.0 to target Windows 10.0.26300.
-- Boost toolset is unknown (compiler MSVC 19.52.37032.0)
-- Boost toolset is unknown (compiler MSVC 19.52.37032.0)
-- Serialization: Boost 1.80.0 found: C:/aip-labs/aip/SDK/build/worksdk/boost_1_80_0/stage/lib/cmake/Boost-1.80.0
-- Configuring done (0.2s)
-- Generating done (0.2s)
-- Build files have been written to: C:/aip-labs/aip/Serialization/build
```

</details>

### Исходные тесты в Debug

<details><summary>Вывод терминала</summary>

```text
Running 3 test cases...

Test module "HttpServerSettingsTests" has passed with:
  3 test cases out of 3 passed
  16 assertions out of 16 passed
```

</details>

### Исходные тесты в Release

<details><summary>Вывод терминала</summary>

```text
Running 3 test cases...

Test module "HttpServerSettingsTests" has passed with:
  3 test cases out of 3 passed
  16 assertions out of 16 passed
```

</details>

### Исходное демоприложение в Debug

<details><summary>Вывод терминала</summary>

```text
Saved to "C:\\aip-labs\\aip\\Serialization\\build\\original-Debug\\settings.xml":
<?xml version="1.0" encoding="UTF-8" standalone="yes" ?>
<!DOCTYPE boost_serialization>
<boost_serialization signature="serialization::archive" version="19">
<settings class_id="0" tracking_level="0" version="3">
	<ip>127.0.0.1</ip>
	<port>8080</port>
	<prefix>/api</prefix>
	<use_ssl>1</use_ssl>
</settings>
</boost_serialization>


Loaded: ip=127.0.0.1 port=8080 prefix=/api use_ssl=true
```

</details>

### Исходное демоприложение в Release

<details><summary>Вывод терминала</summary>

```text
Saved to "C:\\aip-labs\\aip\\Serialization\\build\\original-Release\\settings.xml":
<?xml version="1.0" encoding="UTF-8" standalone="yes" ?>
<!DOCTYPE boost_serialization>
<boost_serialization signature="serialization::archive" version="19">
<settings class_id="0" tracking_level="0" version="3">
	<ip>127.0.0.1</ip>
	<port>8080</port>
	<prefix>/api</prefix>
	<use_ssl>1</use_ssl>
</settings>
</boost_serialization>


Loaded: ip=127.0.0.1 port=8080 prefix=/api use_ssl=true
```

</details>

### Дерево тестов, --list_content

<details><summary>Вывод терминала</summary>

```text
DbSettingsTestSuite*
    LoadReferenceArchives*
        _0*
        _1*
        _2*
        _3*
    RoundTrip*
        _0*
        _1*
        _2*
        _3*
        _4*
        _5*
        _6*
        _7*
    ValidLegacyTimeout*
        _0*
        _1*
    InvalidLegacyTimeout*
        _0*
        _1*
    MissingArchive*
        _0*
        _1*
HttpServerSettingsTestSuite*
    MigrateFromVersion1To2*: Load version 1 settings and verify migration defaults for version 2 fields
    MigrateFromVersion2To3*: Load version 2 settings and verify migration defaults for version 3 fields
    MigrateFromVersion3To4*
    SerializeCurrentVersion*: Round-trip serialize settings in current version 4
    SaveAndLoadXml*
    LoadMissingXml*
    RejectFutureClassVersion*
```

</details>

### Журнал тестов, --log_level=test_suite

<details><summary>Вывод терминала</summary>

```text
Running 25 test cases...
Entering test module "HttpServerSettingsTests"
C:\aip-labs\aip\Serialization\test\testDbSettings.cpp(50): Entering test suite "DbSettingsTestSuite"
C:\aip-labs\aip\Serialization\test\testDbSettings.cpp(52): Entering test suite "LoadReferenceArchives"
C:\aip-labs\aip\Serialization\test\testDbSettings.cpp(52): Entering test case "_0"
C:\aip-labs\aip\Serialization\test\testDbSettings.cpp(52): Leaving test case "_0"; testing time: 1259us
C:\aip-labs\aip\Serialization\test\testDbSettings.cpp(52): Entering test case "_1"
C:\aip-labs\aip\Serialization\test\testDbSettings.cpp(52): Leaving test case "_1"; testing time: 1056us
C:\aip-labs\aip\Serialization\test\testDbSettings.cpp(52): Entering test case "_2"
C:\aip-labs\aip\Serialization\test\testDbSettings.cpp(52): Leaving test case "_2"; testing time: 1035us
C:\aip-labs\aip\Serialization\test\testDbSettings.cpp(52): Entering test case "_3"
C:\aip-labs\aip\Serialization\test\testDbSettings.cpp(52): Leaving test case "_3"; testing time: 1470us
C:\aip-labs\aip\Serialization\test\testDbSettings.cpp(52): Leaving test suite "LoadReferenceArchives"; testing time: 5076us
C:\aip-labs\aip\Serialization\test\testDbSettings.cpp(83): Entering test suite "RoundTrip"
C:\aip-labs\aip\Serialization\test\testDbSettings.cpp(83): Entering test case "_0"
C:\aip-labs\aip\Serialization\test\testDbSettings.cpp(83): Leaving test case "_0"; testing time: 10635us
C:\aip-labs\aip\Serialization\test\testDbSettings.cpp(83): Entering test case "_1"
C:\aip-labs\aip\Serialization\test\testDbSettings.cpp(83): Leaving test case "_1"; testing time: 8569us
C:\aip-labs\aip\Serialization\test\testDbSettings.cpp(83): Entering test case "_2"
C:\aip-labs\aip\Serialization\test\testDbSettings.cpp(83): Leaving test case "_2"; testing time: 7053us
C:\aip-labs\aip\Serialization\test\testDbSettings.cpp(83): Entering test case "_3"
C:\aip-labs\aip\Serialization\test\testDbSettings.cpp(83): Leaving test case "_3"; testing time: 7234us
C:\aip-labs\aip\Serialization\test\testDbSettings.cpp(83): Entering test case "_4"
C:\aip-labs\aip\Serialization\test\testDbSettings.cpp(83): Leaving test case "_4"; testing time: 6524us
C:\aip-labs\aip\Serialization\test\testDbSettings.cpp(83): Entering test case "_5"
C:\aip-labs\aip\Serialization\test\testDbSettings.cpp(83): Leaving test case "_5"; testing time: 5601us
C:\aip-labs\aip\Serialization\test\testDbSettings.cpp(83): Entering test case "_6"
C:\aip-labs\aip\Serialization\test\testDbSettings.cpp(83): Leaving test case "_6"; testing time: 5730us
C:\aip-labs\aip\Serialization\test\testDbSettings.cpp(83): Entering test case "_7"
C:\aip-labs\aip\Serialization\test\testDbSettings.cpp(83): Leaving test case "_7"; testing time: 5803us
C:\aip-labs\aip\Serialization\test\testDbSettings.cpp(83): Leaving test suite "RoundTrip"; testing time: 57620us
C:\aip-labs\aip\Serialization\test\testDbSettings.cpp(120): Entering test suite "ValidLegacyTimeout"
C:\aip-labs\aip\Serialization\test\testDbSettings.cpp(120): Entering test case "_0"
C:\aip-labs\aip\Serialization\test\testDbSettings.cpp(120): Leaving test case "_0"; testing time: 5972us
C:\aip-labs\aip\Serialization\test\testDbSettings.cpp(120): Entering test case "_1"
C:\aip-labs\aip\Serialization\test\testDbSettings.cpp(120): Leaving test case "_1"; testing time: 6336us
C:\aip-labs\aip\Serialization\test\testDbSettings.cpp(120): Leaving test suite "ValidLegacyTimeout"; testing time: 12413us
C:\aip-labs\aip\Serialization\test\testDbSettings.cpp(129): Entering test suite "InvalidLegacyTimeout"
C:\aip-labs\aip\Serialization\test\testDbSettings.cpp(129): Entering test case "_0"
C:\aip-labs\aip\Serialization\test\testDbSettings.cpp(129): Leaving test case "_0"; testing time: 6242us
C:\aip-labs\aip\Serialization\test\testDbSettings.cpp(129): Entering test case "_1"
C:\aip-labs\aip\Serialization\test\testDbSettings.cpp(129): Leaving test case "_1"; testing time: 5763us
C:\aip-labs\aip\Serialization\test\testDbSettings.cpp(129): Leaving test suite "InvalidLegacyTimeout"; testing time: 12110us
C:\aip-labs\aip\Serialization\test\testDbSettings.cpp(140): Entering test suite "MissingArchive"
C:\aip-labs\aip\Serialization\test\testDbSettings.cpp(140): Entering test case "_0"
C:\aip-labs\aip\Serialization\test\testDbSettings.cpp(140): Leaving test case "_0"; testing time: 729us
C:\aip-labs\aip\Serialization\test\testDbSettings.cpp(140): Entering test case "_1"
C:\aip-labs\aip\Serialization\test\testDbSettings.cpp(140): Leaving test case "_1"; testing time: 711us
C:\aip-labs\aip\Serialization\test\testDbSettings.cpp(140): Leaving test suite "MissingArchive"; testing time: 1540us
C:\aip-labs\aip\Serialization\test\testDbSettings.cpp(50): Leaving test suite "DbSettingsTestSuite"; testing time: 88964us
C:\aip-labs\aip\Serialization\test\testHttpServerSettings.cpp(33): Entering test suite "HttpServerSettingsTestSuite"
C:\aip-labs\aip\Serialization\test\testHttpServerSettings.cpp(35): Entering test case "MigrateFromVersion1To2"
C:\aip-labs\aip\Serialization\test\testHttpServerSettings.cpp(35): Leaving test case "MigrateFromVersion1To2"; testing time: 617us
C:\aip-labs\aip\Serialization\test\testHttpServerSettings.cpp(47): Entering test case "MigrateFromVersion2To3"
C:\aip-labs\aip\Serialization\test\testHttpServerSettings.cpp(47): Leaving test case "MigrateFromVersion2To3"; testing time: 603us
C:\aip-labs\aip\Serialization\test\testHttpServerSettings.cpp(59): Entering test case "MigrateFromVersion3To4"
C:\aip-labs\aip\Serialization\test\testHttpServerSettings.cpp(59): Leaving test case "MigrateFromVersion3To4"; testing time: 611us
C:\aip-labs\aip\Serialization\test\testHttpServerSettings.cpp(71): Entering test case "SerializeCurrentVersion"
C:\aip-labs\aip\Serialization\test\testHttpServerSettings.cpp(71): Leaving test case "SerializeCurrentVersion"; testing time: 1236us
C:\aip-labs\aip\Serialization\test\testHttpServerSettings.cpp(94): Entering test case "SaveAndLoadXml"
C:\aip-labs\aip\Serialization\test\testHttpServerSettings.cpp(94): Leaving test case "SaveAndLoadXml"; testing time: 2813us
C:\aip-labs\aip\Serialization\test\testHttpServerSettings.cpp(108): Entering test case "LoadMissingXml"
C:\aip-labs\aip\Serialization\test\testHttpServerSettings.cpp(108): Leaving test case "LoadMissingXml"; testing time: 761us
C:\aip-labs\aip\Serialization\test\testHttpServerSettings.cpp(115): Entering test case "RejectFutureClassVersion"
archive_exception: class version <unknown class>, code=11
C:\aip-labs\aip\Serialization\test\testHttpServerSettings.cpp(115): Leaving test case "RejectFutureClassVersion"; testing time: 560us
C:\aip-labs\aip\Serialization\test\testHttpServerSettings.cpp(33): Leaving test suite "HttpServerSettingsTestSuite"; testing time: 7531us
Leaving test module "HttpServerSettingsTests"; testing time: 96578us

*** No errors detected
```

</details>

### Выбор варианта, --run_test=DbSettingsTestSuite --report_level=detailed

<details><summary>Вывод терминала</summary>

```text
Running 18 test cases...

Test module "HttpServerSettingsTests" has passed with:
  18 test cases out of 25 passed
  7 test cases out of 25 skipped
  136 assertions out of 136 passed

  Test suite "DbSettingsTestSuite" has passed with:
    18 test cases out of 18 passed
    136 assertions out of 136 passed

    Test suite "DbSettingsTestSuite/LoadReferenceArchives" has passed with:
      4 test cases out of 4 passed
      30 assertions out of 30 passed

      Test case "DbSettingsTestSuite/LoadReferenceArchives/_0" has passed with:
        7 assertions out of 7 passed

      Test case "DbSettingsTestSuite/LoadReferenceArchives/_1" has passed with:
        7 assertions out of 7 passed

      Test case "DbSettingsTestSuite/LoadReferenceArchives/_2" has passed with:
        7 assertions out of 7 passed

      Test case "DbSettingsTestSuite/LoadReferenceArchives/_3" has passed with:
        9 assertions out of 9 passed

    Test suite "DbSettingsTestSuite/RoundTrip" has passed with:
      8 test cases out of 8 passed
      80 assertions out of 80 passed

      Test case "DbSettingsTestSuite/RoundTrip/_0" has passed with:
        8 assertions out of 8 passed

      Test case "DbSettingsTestSuite/RoundTrip/_1" has passed with:
        12 assertions out of 12 passed

      Test case "DbSettingsTestSuite/RoundTrip/_2" has passed with:
        8 assertions out of 8 passed

      Test case "DbSettingsTestSuite/RoundTrip/_3" has passed with:
        12 assertions out of 12 passed

      Test case "DbSettingsTestSuite/RoundTrip/_4" has passed with:
        8 assertions out of 8 passed

      Test case "DbSettingsTestSuite/RoundTrip/_5" has passed with:
        12 assertions out of 12 passed

      Test case "DbSettingsTestSuite/RoundTrip/_6" has passed with:
        8 assertions out of 8 passed

      Test case "DbSettingsTestSuite/RoundTrip/_7" has passed with:
        12 assertions out of 12 passed

    Test suite "DbSettingsTestSuite/ValidLegacyTimeout" has passed with:
      2 test cases out of 2 passed
      10 assertions out of 10 passed

      Test case "DbSettingsTestSuite/ValidLegacyTimeout/_0" has passed with:
        5 assertions out of 5 passed

      Test case "DbSettingsTestSuite/ValidLegacyTimeout/_1" has passed with:
        5 assertions out of 5 passed

    Test suite "DbSettingsTestSuite/InvalidLegacyTimeout" has passed with:
      2 test cases out of 2 passed
      12 assertions out of 12 passed

      Test case "DbSettingsTestSuite/InvalidLegacyTimeout/_0" has passed with:
        6 assertions out of 6 passed

      Test case "DbSettingsTestSuite/InvalidLegacyTimeout/_1" has passed with:
        6 assertions out of 6 passed

    Test suite "DbSettingsTestSuite/MissingArchive" has passed with:
      2 test cases out of 2 passed
      4 assertions out of 4 passed

      Test case "DbSettingsTestSuite/MissingArchive/_0" has passed with:
        2 assertions out of 2 passed

      Test case "DbSettingsTestSuite/MissingArchive/_1" has passed with:
        2 assertions out of 2 passed
```

</details>

### Загрузка HTTP v99 без проверки

<details><summary>Вывод терминала</summary>

```text
Running 1 test case...
Boost accepted HTTP class version 99. timeout_ms=45000

Test module "HttpServerSettingsTests" has passed with:
  1 test case out of 7 passed
  6 test cases out of 7 skipped
  1 assertion out of 1 passed

  Test suite "HttpServerSettingsTestSuite" has passed with:
    1 test case out of 7 passed
    6 test cases out of 7 skipped
    1 assertion out of 1 passed

    Test case "HttpServerSettingsTestSuite/FutureVersionProbe" has passed with:
      1 assertion out of 1 passed
```

</details>

### Загрузка HTTP v99 после проверки

<details><summary>Вывод терминала</summary>

```text
Running 1 test case...
archive_exception: class version <unknown class>, code=11

Test module "HttpServerSettingsTests" has passed with:
  1 test case out of 7 passed
  6 test cases out of 7 skipped
  1 assertion out of 1 passed

  Test suite "HttpServerSettingsTestSuite" has passed with:
    1 test case out of 7 passed
    6 test cases out of 7 skipped
    1 assertion out of 1 passed

    Test case "HttpServerSettingsTestSuite/RejectFutureClassVersion" has passed with:
      1 assertion out of 1 passed
```

</details>

### Намеренное нарушение миграции HTTP v1–v3

<details><summary>Вывод терминала</summary>

```text
Running 3 test cases...
Entering test module "HttpServerSettingsTests"
C:\aip-labs\aip\Serialization\test\testHttpServerSettings.cpp(33): Entering test suite "HttpServerSettingsTestSuite"
C:\aip-labs\aip\Serialization\test\testHttpServerSettings.cpp(35): Entering test case "MigrateFromVersion1To2"
unknown location(0): fatal error: in "HttpServerSettingsTestSuite/MigrateFromVersion1To2": class boost::archive::archive_exception: input stream error
C:\aip-labs\aip\Serialization\test\testHttpServerSettings.cpp(35): last checkpoint: "MigrateFromVersion1To2" test entry
C:\aip-labs\aip\Serialization\test\testHttpServerSettings.cpp(35): Leaving test case "MigrateFromVersion1To2"; testing time: 1815us
C:\aip-labs\aip\Serialization\test\testHttpServerSettings.cpp(47): Entering test case "MigrateFromVersion2To3"
unknown location(0): fatal error: in "HttpServerSettingsTestSuite/MigrateFromVersion2To3": class boost::archive::archive_exception: input stream error
C:\aip-labs\aip\Serialization\test\testHttpServerSettings.cpp(47): last checkpoint: "MigrateFromVersion2To3" test entry
C:\aip-labs\aip\Serialization\test\testHttpServerSettings.cpp(47): Leaving test case "MigrateFromVersion2To3"; testing time: 610us
C:\aip-labs\aip\Serialization\test\testHttpServerSettings.cpp(59): Entering test case "MigrateFromVersion3To4"
unknown location(0): fatal error: in "HttpServerSettingsTestSuite/MigrateFromVersion3To4": class boost::archive::archive_exception: input stream error
C:\aip-labs\aip\Serialization\test\testHttpServerSettings.cpp(59): last checkpoint: "MigrateFromVersion3To4" test entry
C:\aip-labs\aip\Serialization\test\testHttpServerSettings.cpp(59): Leaving test case "MigrateFromVersion3To4"; testing time: 621us
C:\aip-labs\aip\Serialization\test\testHttpServerSettings.cpp(71): Test case "HttpServerSettingsTestSuite/SerializeCurrentVersion" is skipped because disabled
C:\aip-labs\aip\Serialization\test\testHttpServerSettings.cpp(94): Test case "HttpServerSettingsTestSuite/SaveAndLoadXml" is skipped because disabled
C:\aip-labs\aip\Serialization\test\testHttpServerSettings.cpp(108): Test case "HttpServerSettingsTestSuite/LoadMissingXml" is skipped because disabled
C:\aip-labs\aip\Serialization\test\testHttpServerSettings.cpp(115): Test case "HttpServerSettingsTestSuite/RejectFutureClassVersion" is skipped because disabled
C:\aip-labs\aip\Serialization\test\testHttpServerSettings.cpp(33): Leaving test suite "HttpServerSettingsTestSuite"; testing time: 3211us
Leaving test module "HttpServerSettingsTests"; testing time: 3253us

Test module "HttpServerSettingsTests" has failed with:
  3 test cases out of 7 failed
  4 test cases out of 7 skipped
  3 test cases out of 7 aborted
  3 assertions out of 3 failed
```

</details>

### Проверка общей части после восстановления

<details><summary>Вывод терминала</summary>

```text
Running 7 test cases...

Test module "HttpServerSettingsTests" has passed with:
  7 test cases out of 7 passed
  35 assertions out of 35 passed
```

</details>

### Демоприложение с SDbSettings v4 в Debug

<details><summary>Вывод терминала</summary>

```text
Saved to "C:\\aip-labs\\aip\\Serialization\\build\\db-v4\\settings.xml":
<?xml version="1.0" encoding="UTF-8" standalone="yes" ?>
<!DOCTYPE boost_serialization>
<boost_serialization signature="serialization::archive" version="19">
<settings class_id="0" tracking_level="0" version="4">
	<ip>127.0.0.1</ip>
	<port>8080</port>
	<prefix>/api</prefix>
	<use_ssl>1</use_ssl>
	<timeout_ms>45000</timeout_ms>
</settings>
</boost_serialization>


Loaded: ip=127.0.0.1 port=8080 prefix=/api use_ssl=true timeout_ms=45000
DB class version 4
XML loaded: reader@db.example.test:6432, timeout=45250 ms, replicas=2, options=2
Text loaded: reader@db.example.test:6432, timeout=45250 ms, replicas=2, options=2
XML file: 950 bytes
Text file: 243 bytes
```

</details>

### Демоприложение с SDbSettings v4 в Release

<details><summary>Вывод терминала</summary>

```text
Saved to "C:\\aip-labs\\aip\\Serialization\\build\\final-Release\\settings.xml":
<?xml version="1.0" encoding="UTF-8" standalone="yes" ?>
<!DOCTYPE boost_serialization>
<boost_serialization signature="serialization::archive" version="19">
<settings class_id="0" tracking_level="0" version="4">
	<ip>127.0.0.1</ip>
	<port>8080</port>
	<prefix>/api</prefix>
	<use_ssl>1</use_ssl>
	<timeout_ms>45000</timeout_ms>
</settings>
</boost_serialization>


Loaded: ip=127.0.0.1 port=8080 prefix=/api use_ssl=true timeout_ms=45000
DB class version 4
XML loaded: reader@db.example.test:6432, timeout=45250 ms, replicas=2, options=2
Text loaded: reader@db.example.test:6432, timeout=45250 ms, replicas=2, options=2
XML file: 950 bytes
Text file: 243 bytes
```

</details>

### Итоговые тесты в Debug

<details><summary>Вывод терминала</summary>

```text
Running 25 test cases...

Test module "HttpServerSettingsTests" has passed with:
  25 test cases out of 25 passed
  171 assertions out of 171 passed
```

</details>

### Итоговые тесты в Release

<details><summary>Вывод терминала</summary>

```text
Running 25 test cases...

Test module "HttpServerSettingsTests" has passed with:
  25 test cases out of 25 passed
  171 assertions out of 171 passed
```

</details>

### CTest Debug

<details><summary>Вывод терминала</summary>

```text
Test project C:/aip-labs/aip/Serialization/build
    Start 1: SerializationTests
1/1 Test #1: SerializationTests ...............   Passed    0.06 sec

100% tests passed out of 1

Total Test time (real) =   0.07 sec
```

</details>

### CTest Release

<details><summary>Вывод терминала</summary>

```text
Test project C:/aip-labs/aip/Serialization/build
    Start 1: SerializationTests
1/1 Test #1: SerializationTests ...............   Passed    0.04 sec

100% tests passed out of 1

Total Test time (real) =   0.05 sec
```

</details>

## Контрольные вопросы

1. **Что такое сериализация и десериализация?** Сериализация переводит состояние объекта в сохраняемое представление. Десериализация восстанавливает его из этого представления. Примеры — запись настроек, сохранение состояния приложения и передача данных между процессами.
2. **Чем различаются архивы?** XML хранит значения с именами тегов и удобен для настроек. Текстовый архив Boost хранит значения без XML-разметки и подходит для обмена между Windows и Linux при совместимых версиях библиотеки и типов. Нативный бинарный архив компактен и подходит для локального кеша при стабильном окружении и возможности пересоздать кеш.
3. **Зачем оператор `&`?** Архив записи выполняет выгрузку, архив чтения загружает значение, поэтому последовательность полей можно описать один раз. Раздельные `save` и `load` удобны при преобразовании старого формата, асимметричной проверке или восстановлении вычисляемых данных.
4. **Как Boost получает доступ к закрытому методу?** Дружба разрешает `boost::serialization::access` вызывать закрытый `serialize`. Для чужого класса можно определить свободный `serialize(Archive&, T&, unsigned)` в пространстве имён типа или `boost::serialization`, пользуясь доступным интерфейсом этого класса.
5. **Что делает `BOOST_SERIALIZATION_NVP`?** Создаёт пару «имя поля и ссылка на значение». XML требует такой обёртки, чтобы записать или проверить тег. Текстовый архив умеет хранить позиционные значения без имён.
6. **Откуда берётся версия?** `BOOST_CLASS_VERSION` задаёт текущую версию через свойство типа. При записи она попадает в архив и передаётся в `serialize`. При чтении параметр берётся из файла, поэтому он может быть меньше текущей версии.
7. **Как сохранять совместимость при изменениях полей?** При добавлении увеличивают версию, читают поле только с нужной версии и назначают старым файлам значение по умолчанию. При удалении читают и отбрасывают старое поле в соответствующих версиях. При смене смысла читают старое представление и преобразуют. Порядок и имена уже записанных полей сохраняют для соответствующей версии. Перестановка может вызвать ошибку тега, ошибку чтения или подмену значений в позиционном формате.
8. **Что происходит с будущей версией в Boost 1.80?** Автоматическая проверка версии класса отключена. Если структура полей случайно совпадёт, загрузка может пройти. Класс проверяет полученную версию до чтения полей и выбрасывает `unsupported_class_version`. Приложение может сообщить, что файл требует более новой программы, и сохранить исходные данные для повторной попытки.
9. **Зачем исторические эталоны?** Они содержат байты, записанные старой программой. Круговой тест текущего кода может успешно прочитать собственный архив даже после несовместимой перестановки полей. Эталон проверяет именно сохранение совместимости.
10. **Зачем вложенный блок для архива?** При уничтожении `xml_oarchive` записывает завершающий тег. Чтение `ostringstream` раньше вернёт незавершённый XML.
11. **Что означают атрибуты?** `class_id` идентифицирует тип в архиве, `tracking_level` хранит режим отслеживания, версия класса определяет его схему. Версия 19 у `boost_serialization` относится к формату Boost-архива.
12. **Как сохраняются общие указатели?** При отслеживании Boost записывает объект при первом появлении, а дальнейшие указатели ссылаются на его идентификатор. При чтении это восстанавливает совместное владение или ссылки на уже загруженный объект. `BOOST_CLASS_EXPORT` регистрирует производный тип для восстановления фактического типа через указатель на базовый класс.
13. **Почему `Boost::serialization` подключён как PUBLIC?** Публичные заголовки используют Boost, поэтому потребителям нужны его пути включения и параметры. С PRIVATE эти требования не передаются при компиляции потребителя. Для статической библиотеки CMake может передать PRIVATE-зависимость дальше только для линковки.
14. **Зачем статическая библиотека?** Она собирает общую реализацию один раз для данной конфигурации, и обе программы используют один интерфейс. Демоприложение вызывает библиотечный код сериализации, поэтому ему не нужна библиотека тестового фреймворка.
15. **Зачем `SERIALIZATION_ASSETS_DIR`?** CMake записывает абсолютный путь к входным файлам при конфигурации. Раннер находит эталоны при запуске из корня, из каталога сборки или через CTest, независимо от текущего каталога.

## Вывод

Архивы HTTP версий 1–3 читаются с новым значением тайм-аута по умолчанию, а будущая версия явно отклоняется. Все четыре поколения настроек базы данных загружаются текущим кодом. Для одинаковых данных текстовый архив оказался компактнее XML. В Debug и Release прошли все тесты, в том числе миграции, обработка границ и восстановление специальных символов.
