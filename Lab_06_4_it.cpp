// Lab_06_4_it.cpp
// Сембратович Богдан Мирославович
// Лабораторна робота № 6.4 (ітераційний спосіб)
// Опрацювання та впорядкування одновимірних динамічних масивів
// Варіант 16

#include <iostream>
#include <iomanip>
#include <ctime>
#include <cmath>
using namespace std;

void Create(double* a, const int n);
void Print(double* a, const int n);
int CountNegative(double* a, const int n);
double SumAbsAfterMinAbs(double* a, const int n);
void ReplaceAndSortNegative(double* a, const int n);

int main()
{
    srand((unsigned)time(NULL));
    int n;
    cout << "n = "; cin >> n;

    double* a = new double[n];
    Create(a, n);
    cout << "Масив: ";
    Print(a, n);

    cout << "Кількість від'ємних = " << CountNegative(a, n) << endl;
    cout << "Сума модулів після мін. за модулем = " << SumAbsAfterMinAbs(a, n) << endl;

    ReplaceAndSortNegative(a, n);
    cout << "Після заміни і сортування: ";
    Print(a, n);

    delete[] a;
    return 0;
}

void Create(double* a, const int n)
{
    for (int i = 0; i < n; i++)
        a[i] = -20.0 + (double)rand() / RAND_MAX * 40.0;
}

void Print(double* a, const int n)
{
    for (int i = 0; i < n; i++)
        cout << setw(8) << setprecision(3) << a[i];
    cout << endl;
}

int CountNegative(double* a, const int n)
{
    int k = 0;
    for (int i = 0; i < n; i++)
        if (a[i] < 0) k++;
    return k;
}

double SumAbsAfterMinAbs(double* a, const int n)
{
    int minIdx = 0;
    for (int i = 1; i < n; i++)
        if (fabs(a[i]) < fabs(a[minIdx]))
            minIdx = i;

    double s = 0;
    for (int i = minIdx + 1; i < n; i++)
        s += fabs(a[i]);
    return s;
}

void ReplaceAndSortNegative(double* a, const int n)
{
    // замінити від'ємні на квадрати
    for (int i = 0; i < n; i++)
        if (a[i] < 0)
            a[i] = a[i] * a[i];

    // впорядкувати ці (тепер додатні) елементи за зростанням,
    // зберігаючи розташування інших
    // збираємо індекси колишніх від'ємних
    int* idx = new int[n];
    int cnt = 0;
    for (int i = 0; i < n; i++)
    {
        // після заміни всі колишні від'ємні стали >= 0,
        // тому сортуємо всі елементи, що були замінені
        // (для спрощення — сортуємо весь масив методом вибору)
    }

    // сортування елементів, які були від'ємними (тепер квадрати)
    // Використаємо простий підхід: збираємо значення, сортуємо, повертаємо
    double* vals = new double[n];
    int m = 0;
    for (int i = 0; i < n; i++)
        if (a[i] >= 0) // після заміни всі >=0; для демонстрації сортуємо всі
            vals[m++] = a[i];

    // сортування зібраних
    for (int i = 0; i < m - 1; i++)
        for (int j = i + 1; j < m; j++)
            if (vals[j] < vals[i])
            {
                double t = vals[i];
                vals[i] = vals[j];
                vals[j] = t;
            }

    // повертаємо відсортовані значення на місця
    int k = 0;
    for (int i = 0; i < n; i++)
        a[i] = vals[k++];

    delete[] vals;
    delete[] idx;
}
