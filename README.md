# AttendanceSystem - система учёта посещаемости учебных занятий

Курсовая работа по дисциплине «Основы объектно-ориентированного программирования» Афанасьевой Екатерины Александровны 25943.

AttendanceSystem - настольное приложение для учёта посещаемости студентов, расчёта статистики и формирования отчётов.

Проект на C++17 с использованием Qt 6 и SQLite.

## Возможности

- Добавление, редактирование и удаление студентов и преподавателей.
- Создание учебных групп, дисциплин и занятий.
- Учёт посещаемости студентов.
- Расчёт статистики по студентам, группам, дисциплинам и занятиям.
- Формирование отчётов в форматах CSV и HTML.
- Предварительный просмотр отчётов.
- Постоянное хранение данных в SQLite.
- Проверка входных данных и обработка ошибок.

---

## Архитектура

Приложение разделено на четыре основные части.

| Компонент    | Назначение                         |
| :----------- | :--------------------------------- |
| Models       | Классы предметной области          |
| Repositories | Хранение и получение данных        |
| Services     | Бизнес-логика, статистика и отчёты |
| GUI          | Графический интерфейс              |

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

### Иерархии классов

```mermaid
classDiagram
    Person <|-- Student
    Person <|-- Teacher

    IRepository <|-- InMemoryRepository
    IRepository <|-- SQLiteRepository

    ReportGenerator <|-- CsvReportGenerator
    ReportGenerator <|-- HtmlReportGenerator
```

### Принципы ООП и паттерны проектирования

- **Инкапсуляция:** закрытые поля, геттеры, сеттеры и проверка данных.
- **Наследование:** классы `Student` и `Teacher` наследуются от `Person`.
- **Полиморфизм:** виртуальные методы репозиториев и генераторов отчётов.
- **Абстракция:** абстрактные классы `Person`, `IRepository` и `ReportGenerator`.
- **Композиция:** использование объектов сервисов и генераторов внутри других классов.
- **Repository:** отделение бизнес-логики от способа хранения данных.
- **Strategy:** выбор реализации генератора отчётов.
- **Template Method:** общий порядок сохранения отчёта в методе `ReportGenerator::save()`.

---

## Математическая модель

В системе используются пять статусов посещаемости:

| Статус    | Описание                           |
| :-------- | :--------------------------------- |
| Present   | Присутствие                        |
| Absent    | Отсутствие                         |
| Late      | Опоздание                          |
| Excused   | Отсутствие по уважительной причине |
| NotMarked | Посещаемость не отмечена           |

Общее количество записей:

$$N = P + A + L + E + U$$

Процент посещаемости:

$$R = \frac{P + L}{P + L + A} \cdot 100\%$$

где:

- $P$ - количество посещений;
- $A$ - количество пропусков;
- $L$ - количество опозданий;
- $E$ - количество пропусков по уважительной причине;
- $U$ - количество неотмеченных записей.

Опоздания учитываются как посещения. Пропуски по уважительной причине и неотмеченные записи не входят в расчёт процента.

Если знаменатель равен нулю, приложение выводит `No data`.

---

## База данных

Для хранения данных используется SQLite.

```mermaid
erDiagram
    student_groups ||--o{ students : contains
    student_groups ||--o{ lessons : has
    teachers ||--o{ lessons : teaches
    subjects ||--o{ lessons : includes
    students ||--o{ attendance : has
    lessons ||--o{ attendance : includes
```

Для таблицы `attendance` используется составной первичный ключ из идентификаторов студента и занятия.

База данных `attendance.db` автоматически создаётся при первом запуске и хранится в системной папке данных приложения.

---

## Графический интерфейс

Интерфейс реализован с использованием Qt Widgets.

Основные разделы:

- Home - общая информация.
- Students - управление студентами.
- Teachers - управление преподавателями.
- Groups - учебные группы.
- Subjects - дисциплины.
- Lessons - учебные занятия.
- Attendance - учёт посещаемости.
- Statistics - статистика.
- Reports - формирование отчётов.

### Главное окно

![Home](docs/screenshots/home.png)

### Учёт посещаемости

![Attendance](docs/screenshots/attendance.png)

### Статистика посещаемости

![Statistics](docs/screenshots/statistics.png)

### Формирование отчётов

![Reports](docs/screenshots/reports.png)

---

## Структура проекта

```text
attendance-system/
├── include/
│   ├── models/
│   ├── repositories/
│   └── services/
├── src/
│   ├── models/
│   ├── repositories/
│   ├── services/
│   └── main.cpp
├── gui/
├── tests/
├── docs/
│   ├── overview.md
│   ├── coverage.txt
│   └── doxygen/
├── CMakeLists.txt
├── Doxyfile
└── README.md
```

---

## Требования

- C++17
- CMake 3.24+
- Qt 6 (Widgets, SQL)
- SQLite
- Google Test 1.17.0
- Doxygen и Graphviz для генерации документации

## Сборка и запуск на macOS

Установка зависимостей:

```bash
brew install cmake qt
```

Сборка проекта:

```bash
cmake -S . -B build \
    -DCMAKE_PREFIX_PATH="$(brew --prefix qt)"
cmake --build build
```

Запуск приложения:

```bash
./build/attendance_system
```

Google Test загружается автоматически при первой сборке с включёнными тестами.

---

## Тестирование

Для автоматического тестирования используется Google Test.

Тесты проверяют модели данных, репозитории, бизнес-логику,
работу SQLite, расчёт статистики и формирование отчётов.

Запуск тестов:

```bash
ctest --test-dir build --output-on-failure
```

Результат:

```text
100% tests passed out of 106
```

### Покрытие кода тестами

| Показатель    | Покрытие |
| :------------ | -------: |
| Функции       |     100% |
| Строки        |   99.30% |
| Участки кода  |   99.44% |
| Ветви условий |   92.56% |

Покрытие измерено средствами LLVM для исходных файлов моделей,
репозиториев и сервисов.

Графический интерфейс проверяется вручную.

Полный отчёт: [coverage.txt](docs/coverage.txt).

---

## Документация

Документация классов и методов создана с помощью Doxygen
на английском языке.

Она содержит описания классов, методов, параметров,
исключений и диаграммы связей.

[Общее описание проекта](docs/overview.md).

Генерация документации:

```bash
brew install doxygen graphviz
doxygen Doxyfile
```

Открытие документации:

```bash
open docs/doxygen/html/index.html
```
