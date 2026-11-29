# Удаление повторяющихся строк

Программа читает текстовый файл и выводит каждую строку только при первом
появлении. Порядок и написание сохранённых строк остаются исходными.
Пустая строка тоже выводится не более одного раза.

## Сборка и запуск

Нужен компилятор с поддержкой C++17. Из папки проекта:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic unique_lines.cpp main.cpp -o unique_lines
./unique_lines example.txt
```

В PowerShell после сборки запускайте `./unique_lines.exe example.txt`.
Результат для `example.txt`:

```text
Apple
banana
apple
```

Для сравнения без учёта регистра латинских букв запустите
`./unique_lines --ignore-case example.txt`. Тогда вывод будет таким:

```text
Apple
banana
```

## Тесты

```bash
g++ -std=c++17 -Wall -Wextra -pedantic unique_lines.cpp unique_lines_test.cpp -o unique_lines_test
./unique_lines_test
```

В PowerShell тестовая программа называется `unique_lines_test.exe`.
При успешном выполнении она ничего не выводит.
