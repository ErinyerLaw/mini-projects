# Последние строки файла

Программа выводит последние `N` строк текстового файла, сохраняя их порядок.
Пустые строки тоже учитываются. Если в файле меньше `N` строк, выводится весь файл.

## Сборка и запуск

Нужен компилятор C++17. Из папки проекта:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic tail_lines.cpp main.cpp -o tail_lines
./tail_lines 3 example.txt
```

В PowerShell запускайте `./tail_lines.exe 3 example.txt`. Результат:

```text
info: retry
error: failed
info: recovered
```

Первый аргумент — положительное число строк, второй — путь к файлу.

## Тесты

```bash
g++ -std=c++17 -Wall -Wextra -pedantic tail_lines.cpp tail_lines_test.cpp -o tail_lines_test
./tail_lines_test
```

В PowerShell тестовая программа называется `tail_lines_test.exe`.
Программа хранит только последние `N` строк. Объём памяти зависит от их
суммарной длины.
