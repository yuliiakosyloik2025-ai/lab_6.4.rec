#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;

void create(double* arr, int SIZE, double MIN, double MAX, int i) {
    if (i < SIZE) {
        arr[i] = MIN + (double)rand() / RAND_MAX * (MAX - MIN); // дійсні числа
        create(arr, SIZE, MIN, MAX, i + 1);
    }
}

void print(double* arr, int SIZE, int i) {
    if (i < SIZE) {
        cout << fixed << setprecision(2) << setw(8) << arr[i];
        print(arr, SIZE, i + 1);
    }
}

// --- 1.1. Пошук max за модулем ---
double maxAbs(double* arr, int SIZE, double currentMax, int i) {
    if (i < SIZE) {
        if (fabs(arr[i]) > fabs(currentMax))
            currentMax = arr[i];
        return maxAbs(arr, SIZE, currentMax, i + 1);
    }
    return currentMax;
}

// --- 1.2. Сума між першим і другим додатним ---
double sumBetweenPos(double* arr, int SIZE, int first, int second, int i, double sum) {
    if (i < SIZE) {
        if (arr[i] > 0) {
            if (first == -1) first = i;
            else if (second == -1) second = i;
        }

        // Якщо перший вже знайдено, але другий ще ні — додаємо
        if (first != -1 && second == -1 && i > first)
            sum += arr[i];

        return sumBetweenPos(arr, SIZE, first, second, i + 1, sum);
    }

    // При виході з рекурсії — відняти другий елемент, якщо знайдено
    if (first != -1 && second != -1)
        return sum - arr[second];
    return 0; // якщо немає двох додатних
}

// --- 2. Перетворення масиву: всі нулі в кінець ---
void moveZeros(double* arr, int SIZE, int i) {
    if (i >= SIZE - 1) return;

    if (arr[i] == 0) {
        double temp = arr[i];
        for (int j = i; j < SIZE - 1; j++)
            arr[j] = arr[j + 1];
        arr[SIZE - 1] = temp;
        moveZeros(arr, SIZE, i); // перевірити поточну позицію знову
    }
    else {
        moveZeros(arr, SIZE, i + 1);
    }
}

int main() {
    srand((unsigned)time(NULL));

    int SIZE;
    double MIN, MAX;

    cout << "Введіть розмір масиву (SIZE): ";
    cin >> SIZE;

    cout << "Введіть діапазон (MIN): ";
    cin >> MIN;

    cout << "Введіть діапазон (MAX): ";
    cin >> MAX;

    cout << endl;

    double* arr = new double[SIZE];

    create(arr, SIZE, MIN, MAX, 0);

    cout << "Масив:" << endl;
    print(arr, SIZE, 0);
    cout << endl << endl;

    cout << "Максимальний за модулем елемент = "
         << maxAbs(arr, SIZE, arr[0], 0) << endl;

    cout << "Сума між першим і другим додатними = "
         << sumBetweenPos(arr, SIZE, -1, -1, 0, 0) << endl;

    cout << endl << "Перетворений масив (нулі у кінець):" << endl;
    moveZeros(arr, SIZE, 0);
    print(arr, SIZE, 0);
    cout << endl;

    delete[] arr;
    return 0;
}
