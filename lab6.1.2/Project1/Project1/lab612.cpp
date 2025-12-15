#include <iostream>
#include <vector>
#include <cstdlib> // Для rand() і srand()
#include <ctime>   // Для time()
#include <iomanip> // Для форматного виведення

// --- 1. Необхідні Константи ---
const int ARRAY_SIZE = 22;
const int MIN_VALUE = -10;
const int MAX_VALUE = 35;

bool checkCriterion(int element) {
    bool isPositive = element > 0;
    bool isNotMultipleOf3 = (element % 3 != 0);
    return isPositive || isNotMultipleOf3;
}

std::vector<int> generateArray(int size, int min_val, int max_val) {
    std::vector<int> arr;
    for (int i = 0; i < size; ++i) {
        // Формула для рандомного числа в діапазоні [min_val, max_val]
        arr.push_back(min_val + (rand() % (max_val - min_val + 1)));
    }
    return arr;
}

void displayArray(const std::vector<int>& arr) {
    std::cout << "Масив: ";
    for (int element : arr) {
        std::cout << std::setw(4) << element;
    }
    std::cout << std::endl;
}

// --- Рекурсивні Функції (Вихідний код) ---

int calculateCountRecursive(const std::vector<int>& arr, int index) {
    // Базова умова: досягнуто кінця масиву
    if (index >= arr.size()) {
        return 0;
    }

    // Внесок поточного елемента: 1, якщо критерій задовольняється, і 0 інакше
    int currentContribution = checkCriterion(arr[index]) ? 1 : 0;

    // Рекурсивний крок
    return currentContribution + calculateCountRecursive(arr, index + 1);
}

long long calculateSumRecursive(const std::vector<int>& arr, int index) {
    // Базова умова: досягнуто кінця масиву
    if (index >= arr.size()) {
        return 0;
    }

    // Внесок поточного елемента: сам елемент, якщо критерій задовольняється, і 0 інакше
    long long currentContribution = checkCriterion(arr[index]) ? arr[index] : 0;

    // Рекурсивний крок
    return currentContribution + calculateSumRecursive(arr, index + 1);
}

void modifyArrayZerosRecursive(const std::vector<int>& originalArr, int index, std::vector<int>& resultArr) {
    // Базова умова: досягнуто кінця оригінального масиву.
    if (index >= originalArr.size()) {
        return;
    }

    int elementToCopy = originalArr[index];

    // Визначаємо, яке значення додати до resultArr
    if (checkCriterion(elementToCopy)) {
        resultArr.push_back(0);
    }
    else {
        resultArr.push_back(elementToCopy);
    }

    // Рекурсивний виклик для наступного елемента
    modifyArrayZerosRecursive(originalArr, index + 1, resultArr);
}


std::vector<int> getModifiedArrayRecursive(const std::vector<int>& originalArr) {
    std::vector<int> modifiedArr;
    // modifiedArr передається за посиланням, щоб вона наповнилася результатами
    modifyArrayZerosRecursive(originalArr, 0, modifiedArr);
    return modifiedArr;
}

// --- Основна функція ---

int main() {
    // Ініціалізація генератора випадкових чисел
    srand(time(0));

    std::cout << "\n=== Спосіб 2: Рекурсивні Алгоритми (C++) ===" << std::endl;

    // 1. Сформувати масив
    std::vector<int> initialArray = generateArray(ARRAY_SIZE, MIN_VALUE, MAX_VALUE);

    // 2. Вивести його на екран
    displayArray(initialArray);

    // 3. Виконати вказані дії (запуск рекурсії з index=0)
    int count = calculateCountRecursive(initialArray, 0);
    long long totalSum = calculateSumRecursive(initialArray, 0);
    std::vector<int> modifiedArray = getModifiedArrayRecursive(initialArray);

    // 4. Вивести результат
    std::cout << "\n--- Результати ---" << std::endl;
    std::cout << "Кількість елементів, що задовольняють критерію: " << count << std::endl;
    std::cout << "Сума елементів, що задовольняють критерію:      " << totalSum << std::endl;

    // Вивести модифікований масив
    std::cout << "\nМодифікований масив:" << std::endl;
    displayArray(modifiedArray);

    return 0;
}