# Визуализатор раскраски графов

Qt-приложение для создания графов и визуализации их раскраски жадным
алгоритмом, DSATUR, RLF, алгоритмами перебора с возвратом и TabuCol. Также есть возможность генерации случайного графа с указанным числом вершин и ребер.

Готовая версия находится в файле deploy.zip

<img width="1117" height="777" alt="image" src="https://github.com/user-attachments/assets/ffe38a86-1655-4bcf-888c-77165aaa73b4" />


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
