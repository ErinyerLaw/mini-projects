# Контрольная сумма файла

Программа читает файл побайтово и выводит его 64-битную контрольную сумму
FNV-1a в шестнадцатеричном виде. Одинаковые файлы дадут одинаковый результат;
изменение содержимого обычно меняет сумму. FNV-1a не предназначена для
проверки подлинности или защиты от намеренной подмены.

## Сборка и запуск

Нужен компилятор C++17. Из папки проекта:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic fnv1a.cpp main.cpp -o file_fingerprint
./file_fingerprint example.txt
```

В PowerShell запускайте `./file_fingerprint.exe example.txt`. Результат:

```text
a9bc80cca21f28b3
```

Файл `example.txt` содержит `hello` и перевод строки; перевод строки тоже
учитывается при вычислении суммы.

## Тесты

```bash
g++ -std=c++17 -Wall -Wextra -pedantic fnv1a.cpp fnv1a_test.cpp -o fnv1a_test
./fnv1a_test
```

В PowerShell тестовая программа называется `fnv1a_test.exe`.
