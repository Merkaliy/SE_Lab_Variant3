#include <iostream>
#include <windows.h>
using namespace std;

int main()
{
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    double x, y = 0;
    int n;

    cout << "Введіть x: ";
    cin >> x;

    cout << "Введіть n: ";
    cin >> n;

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
        for (int i = 0; i <= n - 1; i++)
        {
            double p = 1;

            for (int j = 0; j <= n - 1; j++)
            {
                p *= (x + i + j * j);
            }

            y += p;
        }
    }

    cout << "Результат y = " << y << endl;

    return 0;
}