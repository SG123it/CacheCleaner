# CacheCleaner — Developer Documentation

> **Внутренняя документация для разработчиков и контрибьюторов.**
> Пользовательская документация находится в [`readme.md`](readme.md).

---

## 📌 О проекте (для разработчиков)

**CacheCleaner** — это графическая утилита для очистки временных файлов и кеша на Windows и Linux, написанная на **C++17** с использованием **Qt 6**. Проект использует гибкую систему пресетов на основе JSON, переменные окружения для динамического формирования путей и список запрещённых путей (Extern list) для защиты системы.

Начиная с **V1.7** приложение имеет единое окно Qt (`UI/mainwindow.*`), а точка входа находится в `src/main.cpp`. Ядро очистки вынесено в независимые классы `Folderworker`, `JSONworker` и `NoInternetPaths`, которые не зависят от GUI.

Основная цель — предоставить настраиваемый инструмент очистки, который можно легко расширять и поддерживать. Проект разработан как учебный, но следует стандартам, приближенным к промышленной разработке.

---

## 🧱 Архитектура и структура проекта

Проект организован следующим образом (на основе директорий репозитория):

```
CacheCleaner/
├── .github/workflows/      # CI/CD пайплайны (GitHub Actions: WINDOWS.yml, UBUNTU.yml)
├── UI/                     # Модуль Qt UI (статическая библиотека UI)
│   ├── mainwindow.h        # Описание MainWindow и структуры ParsedPaths
│   ├── mainwindow.cpp      # Загрузка путей, слоты кнопок, очистка, вывод результатов
│   ├── mainwindow.ui       # Разметка единого окна (Qt Designer)
│   └── CMakeLists.txt      # Сборка библиотеки UI
├── dependencies/           # presets.json, ExternList.json, библиотеки и плагины платформ
│   ├── WIN/                # DLL, Qt-плагины (plugins/) и переводы (translations/)
│   └── LINUX/              # .so зависимости для Linux
├── docs/                   # Документация, лицензия, презентации
├── header/                 # Заголовочные файлы (.hpp) модулей ядра
├── include/                # Git-сабмодули (nlohmann/json, argparse)
├── scripts/                # Скрипты сборки установщика и архива
├── src/                    # Исходный код (.cpp) — точка входа и основная логика
├── CMakeLists.txt          # Главный файл сборки CMake
├── setup.iss               # Скрипт INNO Setup для создания установщика
├── TODO.MD                 # Актуальный список задач и статус разработки
├── version.txt             # Текущая версия проекта
├── readme.md               # Пользовательская документация
└── readmeDEV.md            # Этот файл (документация для разработчиков)
```

### Ключевые компоненты

- **`src/main.cpp`** — точка входа: создаёт `QApplication`, задаёт `applicationName` и `applicationVersion` из макроса `VERSION` (определяется в `CMakeLists.txt`), показывает `MainWindow` и запускает цикл событий.
- **`UI/`** — собирается как статическая библиотека `UI` и подключается к исполняемому файлу `CacheCleaner` через `add_subdirectory(UI)`. Содержит единственное окно приложения; `AUTOMOC`/`AUTOUIC` включены для `mainwindow.ui`.
- **`UI/mainwindow.cpp`**:
  - `downloadContent()` — синхронная загрузка URL через `QNetworkAccessManager` с тайм-аутом 5 с и периодической обработкой событий отрисовки;
  - `loadPathsFromSource()` — повторяет шаги [1/4] и [2/4] бывшего консольного `main.cpp`: загрузка `presets.json`, `ExternList.json`, чтение `UserPaths.json`, офлайн-резерв из `NoInternetPaths`;
  - `parsePathsFromEditor()` / `renderPaths()` — двухсторонняя работа с текстовым полем путей (`[Category]` для групп, `#` для комментариев);
  - слоты `on_loadPathsButton_clicked`, `on_previewButton_clicked`, `on_launchButton_clicked`, `on_addPathButton_clicked`, `on_clearPathsButton_clicked`;
  - `setBusy()` блокирует элементы управления на время длительных операций и управляет курсором.
- **`header/` + `src/`** — ядро очистки:
  - `JSONworker` — парсинг пресетов и Extern list, чтение/запись `UserPaths.json` (используется в сборке);
  - `Folderworker` — раскрытие `$WIN_USERS$` / `$WIN_DIR$`, подсчёт размера папок, рекурсивное удаление с проверкой Extern list (используется в сборке);
  - `NoInternetPathsList.hpp` — встроенные списки путей и запрещённых путей для Windows/Linux (используется в сборке);
  - `Interactive.*`, `RequestWorker.*` — наследие консольной версии (интерактивный ввод и `cpr`-запросы); в текущей сборке не компилируются, так как диалоги заменены Qt-интерфейсом, а сетевые запросы — Qt Network.
- **`dependencies/`** — конфигурационные JSON-файлы и платформенные зависимости. При клонировании используйте `--recursive` для `include/`.
- **`docs/`** — включает `CollegeProjectDescription.docx`, `Brief summary.docx`, `Presentation.pptx` и `LICENSE.txt` (Apache License).

---

## 🛠 Технологии и зависимости

| Компонент       | Назначение                                                        |
| ------------------------ | --------------------------------------------------------------------------- |
| **C++17**          | Основной язык (MSVC, MinGW, GCC, Clang)                         |
| **Qt 6.5+**        | GUI (`Qt::Core`, `Qt::Widgets`, `Qt::Network`), `qt_add_executable`, `qt_generate_deploy_app_script` |
| **CMake ≥ 3.19**  | Кроссплатформенная система сборки (`add_subdirectory(UI)`)     |
| **JSON**           | Формат конфигурационных файлов (presets, Extern list, UserPaths); `nlohmann/json` |
| **INNO Setup**     | Создание установщика для Windows                      |
| **GitHub Actions** | CI/CD: автоматическая сборка                          |

---

## 🚀 Сборка и локальная разработка

### Требования

- Компилятор с поддержкой **C++17**.
- **CMake** версии **3.19** или выше.
- **Qt 6.5+** с модулями `Core`, `Widgets`, `Network`, собранный для используемого компилятора.
- (Опционально) **INNO Setup** — только для сборки установщика.

### Клонирование (с сабмодулями)

```bash
git clone --recursive https://github.com/SG123it/CacheCleaner.git
cd CacheCleaner
```

### Сборка через CMake

```bash
# Windows / MinGW (укажите путь к установленному Qt)
cmake -B build -G "MinGW Makefiles" -DCMAKE_PREFIX_PATH="C:/Qt/6.x/mingw_64"
cmake --build build

# Linux (Qt из системы)
cmake -B build
cmake --build build
```

Исполняемый файл `CacheCleaner` появится в `build/` (или `build/Release/` в зависимости от генератора). Корневой `CMakeLists.txt` задаёт макросы `VERSION`, `ProgramName`, `ProgramDescription`, подключает `UI` и генерирует скрипт развёртывания Qt через `qt_generate_deploy_app_script`.

> Важно: `MainWindow` берёт версию из `QCoreApplication::applicationVersion()`. Если макрос `VERSION` не задан, в интерфейсе отобразится `ERROR`.

### Сборка установщика (Windows)

Откройте `setup.iss` в INNO Setup и соберите проект (или запустите `scripts/WinSetupCreate.cmd`). Готовый дистрибутив будет создан в папке `Output/`. В состав установщика включаются `build\CacheCleaner.exe`, зависимости из `dependencies\WIN\*` и Qt-плагины из `dependencies\WIN\plugins\*` и `translations\*`.

---

## ⚙️ Конфигурация (внутренние детали)

### Файлы конфигурации

- **`presets.json`** — основной файл с предустановленными путями, разделёнными на категории по ОС (`Windows` / `Linux`). Загружается по URL `https://raw.githubusercontent.com/SG123it/CacheCleaner/refs/heads/main/dependencies/presets.json`.
- **`ExternList.json`** — список путей, которые запрещено удалять (`https://raw.githubusercontent.com/SG123it/CacheCleaner/refs/heads/main/dependencies/ExternList.json`). Загружается при каждом запуске; при ошибке используется `NoInternetPaths::Win_Extern` / `Linux_Extern`.
- **`UserPaths.json`** — пользовательский файл с дополнительными путями. Читается при загрузке путей и записывается через `JSONworker::set_UserPaths()` при запуске очистки, если включён чекбокс `Save user paths`.

```json
{
  "Paths": [
    "C:\\Users\\%USERNAME%\\AppData\\Local\\Temp",
    "C:\\Windows\\Temp"
  ]
}
```

### Формат списка в интерфейсе

Текстовое поле слева редактируемо. Заголовки вида `[CategoryName]` задают категорию для последующих строк, пустые строки и строки с `#` игнорируются. При нажатии **Add path** проверяется существование каталога (`std::filesystem::is_directory`), после чего путь добавляется в секцию `[UserPaths]`.

### Переменные окружения

`Folderworker::VariablesToText()` раскрывает `$WIN_USERS$` (корень диска Windows + `Users` + `%username%`) и `$WIN_DIR$` (`%windir%`). При добавлении новых переменных необходимо обновить парсер и документацию.

### Режимы и защита

- **Dry run (scan only)** — вызывает расчёт размера без удаления (аналог прежнего `--DryRunOnly`).
- **Verbose result** — выводит каждый обработанный элемент с меткой `OK`/`BAD` (аналог `--verbose_result`).
- **Save user paths** — сохраняет секцию `[UserPaths]` в `UserPaths.json`.
- **Extern list** — передаётся в `Folderworker::RecursiveFolderDelete(path, externList)`; текущая реализация проверяет эквивалентность корневого пути списку запрещённых и **не** является полной песочницей для произвольных вложенных путей. Fast-режим, отключавший загрузку Extern list, удалён.
- **Офлайн-режим** — при недоступности GitHub используются встроенные списки `NoInternetPaths::Win` / `Linux` (категория `NO_INTERNET`) и `*_Extern`.

### Сетевой слой

Загрузка выполняется через `QNetworkAccessManager` (тайм-аут 5 секунд на запрос, `QEventLoop` + таймер обновления интерфейса). Класс `RequestWorker` из консольной версии и зависимость `cpr` в текущей сборке не используются.

---

## 🧪 Тестирование и отладка

На данный момент в проекте нет выделенного фреймворка для юнит-тестов. Для проверки логики рекомендуется:

- Использовать чекбокс **Dry run (scan only)** для анализа поведения без риска удаления данных.
- Проверять **Get Preview size** и окно **Output** (с включённым **Verbose result**) на тестовых каталогах.
- Проверять офлайн-поведение (загрузка `NO_INTERNET` и встроенного Extern list при недоступности GitHub).
- Проверять сохранение/чтение `UserPaths.json` и работу валидации добавляемых путей.
- Проверять работу с различными форматами JSON и путями (включая системные), но не на реальных системных каталогах.

При добавлении нового функционала желательно покрывать его хотя бы простыми сценариями ручного тестирования.

---

## 🔁 CI/CD

Проект использует **GitHub Actions**. Конфигурации находятся в `.github/workflows/WINDOWS.yml` и `UBUNTU.yml`: сборка запускается при пуше и пулл-реквестах в ветку `main` с помощью CMake (`MinGW Makefiles` / `Unix Makefiles`, `Release`).

> Для сборки V1.7 с Qt UI на CI-раннере должен быть установлен **Qt 6.5+** с модулями `Core`, `Widgets`, `Network` и задан `CMAKE_PREFIX_PATH`; также остаётся задача адаптации скриптов сборки из `scripts/` (см. [`TODO.MD`](TODO.MD)).

---

## 🤝 Как внести вклад

1. Форкните репозиторий и создайте ветку для своей задачи.
2. Следуйте стилю кода, принятому в проекте (C++17, Qt 6, читаемые имена, комментарии к сложным участкам).
3. Изменения интерфейса вносите в `UI/mainwindow.ui` / `UI/mainwindow.cpp`, логику файловой системы и JSON — в `Folderworker` / `JSONworker`, не смешивая слои.
4. Перед созданием пулл-реквеста проверьте, что проект собирается без ошибок.
5. Опишите в PR, что было изменено и зачем. Если PR решает задачу из `TODO.MD`, укажите её.
6. Актуальный список задач и приоритетов смотрите в [`TODO.MD`](TODO.MD).

---

## 📄 Лицензия

Проект распространяется под лицензией **Apache License**. Подробности — в файле [`docs/LICENSE.txt`](docs/LICENSE.txt).

---

## 👤 Автор и контакты

**SG123it** — студент колледжа.
GitHub: [@SG123it](https://github.com/SG123it)

По вопросам разработки и предложениям создавайте **Issue** или **Pull Request** в репозитории.
