# Сумма длительностей

Программа складывает длительности из текстового файла и выводит общую
длительность. Каждая непустая строка должна содержать время в формате
`H:MM:SS`: часы, минуты и секунды. Часы могут быть больше 23, а минуты и
секунды — от 00 до 59. Пустые строки пропускаются.

## Сборка и запуск

Нужен компилятор C++17. Из папки проекта:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic duration_sum.cpp main.cpp -o duration_sum
./duration_sum example.txt
```

В PowerShell запускайте `./duration_sum.exe example.txt`. Результат:

```text
2:16:15
```

## Тесты

```bash
g++ -std=c++17 -Wall -Wextra -pedantic duration_sum.cpp duration_sum_test.cpp -o duration_sum_test
./duration_sum_test
```

В PowerShell тестовая программа называется `duration_sum_test.exe`.
При ошибке формата программа сообщает номер строки.
