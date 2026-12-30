# Визуализатор раскраски графов

Qt-приложение для создания графов, генерации случайных графов с заданным числом
вершин и рёбер и визуализации их раскраски.

Реализованные алгоритмы:
- эвристические (не гарантируют минимальное число цветов): жадный алгоритм, DSATUR,
  RLF, TabuCol;
- точные (находят минимальное число цветов): перебор с возвратом, перебор с возвратом
  с эвристикой DSATUR и ЦЛП на основе решателя HiGHS (целочисленное линейное
  программирование).

Готовая версия находится в файле deploy.zip

<img width="1245" height="787" alt="image" src="https://github.com/user-attachments/assets/56cad5db-8b23-4e44-9369-c82cf1aa3962" />

## Требования

- CMake 3.16 или новее
- Компилятор с поддержкой C++17
- Qt 6 с модулем Widgets

## Сборка

Из корневой папки репозитория выполните:

```powershell
cmake -S graph_coloring -B graph_coloring\build-cmake
cmake --build graph_coloring\build-cmake --config Release
```

Если Qt установлен в нестандартной папке, укажите путь к его CMake-пакетам
через `CMAKE_PREFIX_PATH`. Например, в Windows с Qt Online Installer:

```powershell
cmake -S graph_coloring -B graph_coloring\build-cmake -DCMAKE_PREFIX_PATH="C:\Qt\6.x.x\msvc2022_64"
cmake --build graph_coloring\build-cmake --config Release
```

Замените `6.x.x` и `msvc2022_64` на версию Qt и комплект инструментов,
установленные на вашем компьютере. Запускаемый файл будет создан в папке
сборки; для multi-config генераторов (например, Visual Studio) он находится
в `graph_coloring\build-cmake\Release\`.

## Структура проекта

- `graph_coloring/` — исходники Qt-приложения и `CMakeLists.txt` для сборки.
- `graph_coloring/algorithms.h`, `graph_coloring/algorithms.cpp` — алгоритмы раскраски.
- `graph_coloring/third_party/` — исходники решателя HiGHS.
