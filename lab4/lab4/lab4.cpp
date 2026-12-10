#include <iostream>
#include <fstream>
#include <string>
#include <stdexcept>
using namespace std;

void checkValidInput(istream& in)
{
    if (in.fail())
        throw invalid_argument("Incorrect input");
}

void checkValidParams(double a, double b, double h, int n)
{
    if (h <= 0 || a > b || n < 0)
        throw invalid_argument("Wrong data");
}

double calculate(double x, int n)
{
    if (x <= 0)
    {
        double sum = 0;
        for (int i = 0; i <= n; i++)
            sum += (x - i) * (x - i);
        return sum;
    }
    else
    {
        double prod = 1;
        for (int i = 1; i <= n; i++)
            for (int j = 0; j <= n - 1; j++)
                prod *= (x + 2);
        return prod;
    }
}

// ЗМІНА: нова функція, читає a, b, h, n з файлу.
// Повертає true, якщо файл відкрито і дані прочитано.
bool readFromFile(const string& filename, double& a, double& b, double& h, int& n)
{
    ifstream fin(filename);
    if (!fin.is_open())
        return false;               // файл не знайдено

    fin >> a >> b >> h >> n;
    checkValidInput(fin);           // у файлі не числа -> виняток
    return true;
}

int main()
{
    try
    {
        double a, b, h;
        int n;

        // ЗМІНА: спочатку пробуємо прочитати дані з файлу input.txt
        if (readFromFile("input.txt", a, b, h, n))
        {
            cout << "Data read from input.txt: a=" << a << " b=" << b
                << " h=" << h << " n=" << n << endl;
        }
        else
        {
            // ЗМІНА: якщо файлу немає, вводимо з клавіатури, як раніше
            cout << "File input.txt not found." << endl;
            cout << "Enter a, b, h, n: ";
            cin >> a >> b >> h >> n;
            checkValidInput(cin);
        }
        checkValidParams(a, b, h, n);

        string choice;
        cout << "Save results to file? (yes/no): ";
        cin >> choice;

        ofstream fout;
        if (choice == "yes")
            fout.open("result.txt");

        for (int k = 0; a + k * h <= b + 1e-9; k++)
        {
            double x = a + k * h;
            double y = calculate(x, n);

            cout << "x = " << x << ";  y = " << y << endl;
            if (fout.is_open())
                fout << "x = " << x << ";  y = " << y << endl;
        }

        if (fout.is_open())
        {
            fout.close();
            cout << "Results saved to result.txt" << endl;
        }
    }
    catch (const invalid_argument& ex)
    {
        cout << ex.what() << endl;
        return -1;
    }
    catch (...)
    {
        cout << "Unknown error" << endl;
        return -2;
    }
    return 0;
}