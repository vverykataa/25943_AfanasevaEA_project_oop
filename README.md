# AttendanceSystem

Настольное приложение для учёта посещаемости учебных занятий. Преподаватель выбирает занятие, отмечает студентов группы и получает сводку по студенту, группе, дисциплине или занятию. Журнал хранится локально в SQLite и доступен без подключения к сети.

Курсовая работа по дисциплине «Объектно-ориентированное программирование».

[Сборка и запуск](#сборка-и-запуск) · [Тестирование](#тестирование-и-документация) · [Скриншоты](#скриншоты-интерфейса)

## Основные возможности

- Добавление, редактирование и удаление студентов и преподавателей.
- Создание и просмотр групп, дисциплин и занятий. Для каждого занятия указываются группа, дисциплина, преподаватель, дата и время.
- Отметка посещаемости и исправление ранее выставленных отметок.
- Расчёт процента посещаемости и количества отметок каждого типа.
- Предварительный просмотр отчётов и экспорт в CSV и HTML.

При добавлении занятия программа проверяет дату и время, а при сохранении отметки — принадлежность студента к группе занятия. Студента с сохранёнными отметками нельзя удалить или перевести в другую группу. Преподавателя нельзя удалить, пока за ним закреплены занятия.

## Архитектура и структура проекта

Код моделей, репозиториев и сервисов объединён в статическую библиотеку `attendance_core`. Её используют графическое приложение `attendance_system` и автоматические тесты `attendance_tests`.

| Компонент | Каталоги | Назначение |
|---|---|---|
| Модели | `include/models/`, `src/models/` | Студенты, преподаватели, группы, дисциплины, занятия и отметки |
| Репозитории | `include/repositories/`, `src/repositories/` | Хранение данных в SQLite или в памяти |
| Сервисы | `include/services/`, `src/services/` | Проверка связей, учёт посещаемости, расчёт статистики и формирование отчётов |
| Интерфейс | `gui/` | Главное окно и страницы приложения на Qt Widgets |

В точке входа [src/main.cpp](src/main.cpp) создаётся `SQLiteRepository`. Главное окно получает ссылку на него и передаёт её страницам приложения.

<details>
<summary>Схема зависимостей компонентов</summary>

```mermaid
flowchart TD
    GUI --> AttendanceService
    GUI --> StatisticsService
    GUI --> ReportGenerator
    GUI --> IRepository
    StatisticsService --> AttendanceService
    AttendanceService --> IRepository
    StatisticsService --> IRepository
    InMemoryRepository -.-> IRepository
    SQLiteRepository -.-> IRepository
    SQLiteRepository --> SQLite
```

</details>

### ООП и паттерны проектирования

Абстрактный класс `Person` объединяет общие свойства студента и преподавателя. Идентификатор и имя инкапсулированы в базовом классе. Классы `Student` и `Teacher` переопределяют виртуальный метод `getRole()`. Пример композиции — объект `AttendanceService` внутри `StatisticsService`.

| Паттерн | Применение |
|---|---|
| Repository | Сервисы работают через интерфейс `IRepository`. В приложении используется SQLite, а в тестах бизнес-логики — `InMemoryRepository`. |
| Strategy | Страница отчётов выбирает генератор CSV или HTML и обращается к нему через ссылку на `ReportGenerator`. |
| Template Method | Метод `ReportGenerator::save()` открывает файл, вызывает виртуальный метод `write()`, закрывает файл и проверяет результат записи. |

<details>
<summary>Иерархии классов</summary>

```mermaid
classDiagram
    Person <|-- Student
    Person <|-- Teacher

    IRepository <|-- InMemoryRepository
    IRepository <|-- SQLiteRepository

    ReportGenerator <|-- CsvReportGenerator
    ReportGenerator <|-- HtmlReportGenerator
```

</details>

## Стек технологий

| Компонент | Технология |
|---|---|
| Язык и сборка | C++17, CMake 3.24 или новее |
| Интерфейс | Qt 6 Widgets |
| Хранение данных | SQLite через Qt SQL, драйвер `QSQLITE` |
| Тестирование | Google Test 1.17.0, CTest |
| Покрытие кода | Clang, `llvm-profdata`, `llvm-cov` |
| Документация | Doxygen, Graphviz |

## Сборка и запуск

Все команды выполняются из корня репозитория. При первой настройке CMake загружает Google Test через `FetchContent`, поэтому нужен доступ к сети. Для сборки без тестов предусмотрен параметр `-DBUILD_TESTING=OFF`.

Сборка проверена на macOS с Apple Silicon. Для Ubuntu и Windows приведены примеры команд.

### macOS

Для сборки нужны инструменты командной строки Xcode и Homebrew.

```bash
brew install cmake qt
cmake -S . -B build -DCMAKE_PREFIX_PATH="$(brew --prefix qt)"
cmake --build build
./build/attendance_system
```

### Linux (Ubuntu 24.04)

Пакет `qt6-base-dev` содержит компоненты Qt для разработки. [Драйвер SQLite для Qt SQL](https://packages.ubuntu.com/noble/libqt6sql6-sqlite) устанавливается отдельно.

```bash
sudo apt update
sudo apt install build-essential cmake qt6-base-dev libqt6sql6-sqlite
cmake -S . -B build
cmake --build build
./build/attendance_system
```

### Windows (PowerShell)

Для сборки нужны Visual Studio 2022 с компонентами разработки на C++, CMake и [Qt 6 для MSVC 2022 x64](https://doc.qt.io/qt-6/windows.html). Значение `$qt` зависит от версии и каталога установки Qt. Путь к библиотекам добавляется в `PATH` на время сеанса PowerShell.

```powershell
$qt = "C:\Qt\6.12.1\msvc2022_64"
$env:Path = "$qt\bin;$env:Path"
cmake -S . -B build -G "Visual Studio 17 2022" -A x64 "-DCMAKE_PREFIX_PATH=$qt"
cmake --build build --config Release
.\build\Release\attendance_system.exe
```

## Тестирование и документация

### Автоматические тесты

На macOS и Linux тесты запускаются через CTest.

```bash
ctest --test-dir build --output-on-failure
```

В Windows тесты запускаются в том же сеансе PowerShell с указанием конфигурации `Release`.

```powershell
ctest --test-dir build -C Release --output-on-failure
```

На macOS успешно пройдены **106 из 106 тестов**. Они проверяют модели, ограничения на изменение данных, работу репозиториев, расчёт статистики и экспорт отчётов. Например, тест `SQLiteTest.SaveFile` записывает данные во временную базу, закрывает её и проверяет записи после повторного открытия.

### Покрытие кода

| Функции | Строки | Участки кода | Ветви условий |
|---:|---:|---:|---:|
| 100 % | 99,30 % | 99,44 % | 92,56 % |

[Отчёт LLVM](docs/coverage.txt) охватывает файлы реализации моделей, репозиториев и сервисов. Графический интерфейс проверяется вручную.

### Документация Doxygen

[Краткий обзор проекта](docs/overview.md) и готовая HTML-документация находятся в каталоге `docs/`. После клонирования файл `docs/doxygen/html/index.html` можно открыть в браузере.

Для повторной генерации документации и диаграмм классов нужны Doxygen и Graphviz.

```bash
doxygen Doxyfile
```

## Хранение данных

При первом запуске приложение создаёт `attendance.db` в системном каталоге `QStandardPaths::AppDataLocation`. На macOS файл находится за пределами репозитория.

```text
~/Library/Application Support/AttendanceSystem/attendance.db
```

В таблице `attendance` составной первичный ключ `(student_id, lesson_id)` допускает только одну запись для каждой пары «студент — занятие». При исправлении отметки меняется статус существующей записи.

```mermaid
erDiagram
    student_groups ||--o{ students : contains
    student_groups ||--o{ lessons : has
    teachers ||--o{ lessons : teaches
    subjects ||--o{ lessons : includes
    students ||--o{ attendance : has
    lessons ||--o{ attendance : includes
```

## Расчёт посещаемости

Журнал занятия формируется по текущему составу группы. Если у студента нет сохранённой отметки, в журнале отображается `NotMarked`. При просмотре журнала запись в базе не создаётся.

| Статус | Значение | Участие в расчёте |
|---|---|---|
| `Present` | Присутствие | Посещение |
| `Late` | Опоздание | Посещение |
| `Absent` | Пропуск без уважительной причины | Пропуск |
| `Excused` | Пропуск по уважительной причине | Исключается |
| `NotMarked` | Нет отметки | Исключается |

$$R = \frac{P + L}{P + L + A} \cdot 100\%$$

Здесь $P$ — число присутствий без опоздания, $L$ — число опозданий, $A$ — число пропусков без уважительной причины. Для группы или дисциплины сначала суммируются счётчики по занятиям, затем вычисляется процент.

Если знаменатель равен нулю, на странице Statistics отображается `N/A`, а в отчётах CSV и HTML — `No data`. Если все учтённые занятия пропущены, посещаемость равна 0 %.

## Скриншоты интерфейса

| Главное окно | Журнал посещаемости |
|---|---|
| ![Главное окно](docs/screenshots/home.png) | ![Отметка посещаемости](docs/screenshots/attendance.png) |
| **Статистика** | **Предварительный просмотр отчёта** |
| ![Статистика](docs/screenshots/statistics.png) | ![Отчёт](docs/screenshots/reports.png) |
