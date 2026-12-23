# Скрам-доска

Консольная программа на C++17 для распределения задач между разработчиками.

## Сборка и запуск

В Git Bash открой папку проекта и выполни команды.

```bash
export PATH="/c/msys64/ucrt64/bin:$PATH"
g++ -std=c++17 main.cpp -o board.exe
./board.exe
```

## Меню

- 1 и 2 — добавить разработчика и задачу.
- 5 — посмотреть доску и ID.
- 3 — назначить задачу. Сначала введи ID задачи, потом ID разработчика.
- 4 — изменить статус.
- 6 и 7 — сохранить и загрузить доску по имени файла, например `board.txt`.
- 8 — очистить доску.
- 9 и 10 — удалить разработчика или задачу.
- 0 — выйти. Автосохранения нет.

## Тесты

Скачай [Google Test 1.15.2](https://github.com/google/googletest/releases/tag/v1.15.2). В `GTEST` укажи путь к распакованной папке `googletest` с каталогами `include` и `src`.

```bash
GTEST="$HOME/Downloads/googletest-1.15.2 (3)/googletest-1.15.2/googletest"

g++ -std=c++17 -static tests/tests.cpp \
  -I"$GTEST/include" -I"$GTEST" \
  "$GTEST/src/gtest-all.cc" "$GTEST/src/gtest_main.cc" \
  -o tests/board_tests.exe
```

Запуск всех 8 тестов

```bash
./tests/board_tests.exe
```

После изменения `main.cpp` или `tests/tests.cpp` пересобери тесты.
