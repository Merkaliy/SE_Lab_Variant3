#include <iostream>
#include <fstream>
#include <cassert>
#include <cmath>
#include <stdexcept>
#include <windows.h>

using namespace std;

// Перевірка правильності параметрів
void checkValidParams(double x, int n)
{
    if (n < 1)
        throw invalid_argument("n must be >= 1");

    if (x < 0 && n < 4)
        throw invalid_argument("For x < 0, n must be >= 4");
}

// Обчислення формули
double calculate(double x, int n)
{
    checkValidParams(x, n);

    double y = 0;

    if (x < 0)
    {
        y = 1;

        for (int j = 2; j <= n - 2; j++)
        {
            y *= (j + 1);
        }
    }
    else
    {
        for (int i = 0; i < n; i++)
        {
            double p = 1;

            for (int j = 0; j < n; j++)
            {
                p *= (x + i + j * j);
            }

            y += p;
        }
    }

    return y;
}

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    // Автоматичні тести
    assert(fabs(calculate(-2, 5) - 12) < 0.0001);
    assert(fabs(calculate(1, 2) - 8) < 0.0001);

    bool error = false;

    try
    {
        calculate(-2, 2);
    }
    catch (const invalid_argument&)
    {
        error = true;
    }

    assert(error);

    error = false;

    try
    {
        calculate(1, 0);
    }
    catch (const invalid_argument&)
    {
        error = true;
    }

    assert(error);

    cout << "All unit tests passed!" << endl;

    // Введення даних
    double x;
    int n;

    try
    {
        cout << "\nInput x: ";
        if (!(cin >> x))
            throw invalid_argument("Invalid x");

        cout << "Input n: ";
        if (!(cin >> n))
            throw invalid_argument("Invalid n");

        double y = calculate(x, n);

        cout << "Result y = " << y << endl;

        // Збереження результату у файл
        ofstream out("result_v3.txt");

        if (!out)
            throw runtime_error("Cannot open file");

        out << "x = " << x << ", n = " << n
            << ", y = " << y << endl;

        out.close();

        cout << "Result saved to result_v3.txt" << endl;
    }
    catch (const exception& e)
    {
        cout << "Error: " << e.what() << endl;
    }

    return 0;
}