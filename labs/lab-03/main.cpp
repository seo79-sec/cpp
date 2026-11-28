#include <iostream>
#include <iomanip>
#include <cmath>
#include <limits>
#include <cstdio>

#ifdef _WIN32
#include <io.h>
#include <fcntl.h>
#endif

namespace lab3 {

enum class Method : int {
    Exit = 0,
    Iteration = 1,
    Bisection = 2,
    Newton = 3
};

namespace {

const int MAX_ITERATIONS = 50000;

struct Result {
    double x;
    int n;
    const wchar_t* error;
};

double f(const double x, const double a) {
    return x - a * std::cos(x);
}

bool readNumber(const wchar_t* prompt, double& value) {
    while (true) {
        std::wcout << prompt;

        if (std::cin >> value && std::isfinite(value))
            return true;

        if (std::cin.eof())
            return false;

        std::cin.clear();
        std::cin.ignore(
            (std::numeric_limits<std::streamsize>::max)(), '\n'
        );
        std::wcout << L"Ошибка! Введите число. Дробную часть отделяйте точкой.\n";
    }
}

Result solveIterative(const Method method, const double a,
                      const double eps, double x) {
    if (f(x, a) == 0.0)
        return {x, 0, nullptr};

    for (int n = 1; n <= MAX_ITERATIONS; ++n) {
        double next = 0.0;

        if (method == Method::Iteration) {





            next = a * std::cos(x);
        } else {
            const double derivative = 1.0 + a * std::sin(x);

            if (std::abs(derivative) < 1e-14)
                return {x, n - 1, L"Производная близка к нулю. Измените x0."};

            next = x - f(x, a) / derivative;
        }

        const double residual = f(next, a);

        if (!std::isfinite(next) || !std::isfinite(residual))
            return {x, n, L"Численное переполнение."};

        if (residual == 0.0 ||
            (std::abs(next - x) <= eps && std::abs(residual) <= eps))
            return {next, n, nullptr};

        x = next;
    }

    return {x, MAX_ITERATIONS, L"Нет сходимости за 50000 итераций."};
}

Result solveBisection(const double a, const double eps,
                       double left, double right) {
    if (left >= right)
        return {left, 0, L"Левая граница должна быть меньше правой."};

    double fl = f(left, a);
    const double fr = f(right, a);

    if (!std::isfinite(fl) || !std::isfinite(fr))
        return {left, 0, L"Численное переполнение."};

    if (fl == 0.0)
        return {left, 0, nullptr};

    if (fr == 0.0)
        return {right, 0, nullptr};

    if ((fl < 0.0) == (fr < 0.0))
        return {left, 0, L"На концах отрезка функция должна иметь разные знаки."};

    for (int n = 1; n <= MAX_ITERATIONS; ++n) {
        const double middle = left / 2.0 + right / 2.0;
        const double fm = f(middle, a);
        const double radius = (middle - left > right - middle)
            ? middle - left : right - middle;

        if (!std::isfinite(fm))
            return {middle, n, L"Численное переполнение."};

        if (fm == 0.0 || radius <= eps)
            return {middle, n, nullptr};

        if (middle == left || middle == right)
            return {middle, n, L"Достигнут предел точности. Увеличьте eps."};

        if ((fl < 0.0) != (fm < 0.0)) {





            right = middle;
        } else {
            left = middle;
            fl = fm;
        }
    }

    return {left, MAX_ITERATIONS, L"Достигнуто предельное число итераций."};
}

} // namespace

void showMenu() {
    std::wcout << L"\nРешение уравнения x - a*cos(x) = 0\n"
               << L"1 - Метод простой итерации\n"
               << L"2 - Метод половинного деления\n"
               << L"3 - Метод Ньютона\n"
               << L"0 - Выход\n"
               << L"Выберите метод: ";
}

void run() {
#ifdef _WIN32
    _setmode(_fileno(stdout), _O_U16TEXT);
#endif

    int again = 1;

    do {
        showMenu();

        int choice = 0;

        if (!(std::cin >> choice)) {
            if (std::cin.eof())
                return;

            std::cin.clear();
            std::cin.ignore(
                (std::numeric_limits<std::streamsize>::max)(), '\n'
            );
            std::wcout << L"Введите номер метода.\n";
            continue;
        }

        const Method method = static_cast<Method>(choice);

        switch (method) {
        case Method::Exit:
            return;
        case Method::Iteration:
        case Method::Bisection:
        case Method::Newton:
            break;
        default:
            std::wcout << L"Выберите число от 0 до 3.\n";
            continue;
        }

        double a = 0.0;
        double eps = 0.0;






       if (!readNumber(L"Коэффициент a: ", a) ||
           !readNumber(L"Точность eps (например, 1e-8): ", eps))
           return;

       if (eps <= 0.0) {
           std::wcout << L"Точность должна быть больше нуля.\n";
           continue;
       }

       Result result = {0.0, 0, nullptr};

       if (method == Method::Bisection) {
           double left = 0.0;
           double right = 0.0;

            if (!readNumber(L"Левая граница: ", left) ||
                !readNumber(L"Правая граница: ", right))
                return;

           result = solveBisection(a, eps, left, right);
       } else {
           double x0 = 0.0;

            if (!readNumber(L"Начальное приближение x0: ", x0))
                return;

            result = solveIterative(method, a, eps, x0);
       }

       if (result.error != nullptr) {
           std::wcout << L"Ошибка: " << result.error << L"\n";
       } else {
           std::wcout << std::setprecision(17)
                      << L"Корень x = " << result.x
                      << L"\nНевязка |f(x)| = "
                      << std::abs(f(result.x, a)) << L"\n";
       }

       std::wcout << L"Число итераций N = " << result.n
                  << L"\nПродолжить работу? (1 - да, 0 - нет): ";

       if (!(std::cin >> again))
           return;

    } while (again == 1);
}

} // namespace lab3

int main() {
    lab3::run();
}
