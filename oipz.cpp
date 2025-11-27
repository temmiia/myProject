#include <iostream>
#include <fstream>
#include <iomanip>
using namespace std;

double y(double x, int n)
{
    double result = 0;

    if (x <= 0)
    {
        result = 1;
        for (int i = 0; i < n; i++)
        {
            result *= (i * i + i);
        }
    }
    else
    {
        result = 0;
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < n; j++)
            {
                if (i + j != 0)
                    result += x / (i + j);
            }
        }
    }
    return result;
}
void readData(double& a, double& b, double& h, int& n, char& save)
{
    cout << "Введiть початок iнтервалу (a): ";
    while (!(cin >> a))
    {
        cout << "Некоректне введення. Введiть число (a): ";
        cin.clear();
        cin.ignore(100, '\n');
    }
    cout << "Введiть кiнець iнтервалу (b): ";
    while (!(cin >> b))
    {
        cout << "Некоректне введення. Введiть число (b): ";
        cin.clear();
        cin.ignore(100, '\n');
    }

    cout << "Введiть крок (h): ";
    while (!(cin >> h) || (h <= 0))
    {
        cout << "Некоректне введення. Введiть додатне число (h): ";
        cin.clear();
        cin.ignore(100, '\n');
    }
    cout << "Введiть n: ";
    while (!(cin >> n) || (n <= 1))
    {
        cout << "Некоректне введення. Введiть цiле число >= 1 (n): ";
        cin.clear();
        cin.ignore(100, '\n');
    }
    cout << "Записати результати у файл? (y/n): ";
    cin >> save;
}

int main()
{
    setlocale(LC_ALL, "ukr");

    double a, b, h;
    int n;
    char saveToFile;

    readData(a, b, h, n, saveToFile);
    if (a > b)
    {
        cout << "а повинно бути бiльше за b" << endl;
        return 1;
    }

    ofstream fout;
    if (saveToFile == 'y' || saveToFile == 'Y')
    {
        fout.open("results.txt");
    }

    cout << fixed << setprecision(2);
    if (fout.is_open()) fout << fixed << setprecision(5);

    cout << "\n   x\t\t  y(x)\n";
    cout << "--------------------------\n";

    for (double x = a; x <= b; x += h)
    {
        double result = y(x, n);

        cout << "x = " << setw(8) << x << "   y = " << result << endl;

        if (fout.is_open())
        {
            fout << "x = " << setw(8) << x << "   y = " << result << endl;
        }
    }
    if (fout.is_open())
    {
        fout.close();
        cout << "\nРезультати записано у файл: results.txt\n";
    }

    return 0;
}
