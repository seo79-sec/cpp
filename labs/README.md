# Лабораторные работы по программированию

| Работа | Тема | Исходный код |
| --- | --- | --- |
| №1 | Перевод времени в словесную форму | [main.cpp](lab-01/main.cpp) |
| №2, вариант 5 | Циклы, произведения, ряд и цепная дробь | [main.cpp](lab-02/main.cpp) |
| №3 | Нахождение корней: простая итерация, половинное деление и метод Ньютона | [main.cpp](lab-03/main.cpp) |

Каждый файл — отдельная консольная программа. Код перенесён из итоговых листингов отчётов; алгоритмы сохранены.

## Сборка в Windows

Из корня репозитория с установленным MinGW-w64:

```powershell
g++ -std=c++17 -finput-charset=UTF-8 -fexec-charset=UTF-8 labs/lab-01/main.cpp -o Lab1.exe
g++ -std=c++17 -finput-charset=UTF-8 -fexec-charset=UTF-8 labs/lab-02/main.cpp -o Lab2.exe
g++ -std=c++17 -finput-charset=UTF-8 -fexec-charset=UTF-8 labs/lab-03/main.cpp -o Lab3.exe
```

В Visual Studio создайте отдельный консольный проект для каждой работы и добавьте соответствующий `main.cpp`. Используйте C++17 и кодировку исходников UTF-8.

Для запуска второй работы в консоли Windows включите UTF-8 командой `chcp 65001`.
В первой и третьей работах используется широкий вывод; режим вывода настраивается в коде.

## Задания

- [Лабораторная №1](https://iu5git.github.io/cpp/meta/lab-01.html)
- [Лабораторная №2](https://iu5git.github.io/cpp/meta/lab-02.html)
- [Лабораторная №3](https://iu5git.github.io/cpp/meta/lab-03.html)
