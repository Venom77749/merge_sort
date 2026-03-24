#include <iostream>

int* merge(int* left, int leftSize, int* right, int rightSize)
{
    int totalSize = leftSize + rightSize;
    int* result = new int[totalSize];
    int leftIndex{}, rightIndex{}, resultIndex{};

    while (leftIndex < leftSize && rightIndex < rightSize)
    {
        if (left[leftIndex] <= right[rightIndex])
        {
            result[resultIndex] = left[leftIndex];
            leftIndex++;
        }
        else
        {
            result[resultIndex] = right[rightIndex];
            rightIndex++;
        }
        resultIndex++;
    }

    // Добавляем оставшиеся элементы из левого массива
    while (leftIndex < leftSize)
    {
        result[resultIndex] = left[leftIndex];
        leftIndex++;
        resultIndex++;
    }

    // Добавляем оставшиеся элементы из правого массива
    while (rightIndex < rightSize)
    {
        result[resultIndex] = right[rightIndex];
        rightIndex++;
        resultIndex++;
    }

    return result;
}

int* merge_sort(int* arr, int size)
{
    if (size <= 1)
    {
        int* baseArr = new int[size];
        if (size == 1) {
            baseArr[0] = arr[0];
        }
        return baseArr;
    }

    int mid = size / 2;
    int leftSize = mid;
    int rightSize = size - mid;

    int* left = new int[leftSize] {};
    int* right = new int[rightSize] {};

    // Заполняем левый подмассив
    for (int i{}; i < mid; ++i)
    {
        left[i] = arr[i];
    }

    // Заполняем правый подмассив
    for (int i{ mid }; i < size; ++i)
    {
        right[i - mid] = arr[i];
    }

    // Рекурсивно сортируем левую и правую части
    int* sortedLeft = merge_sort(left, leftSize);
    int* sortedRight = merge_sort(right, rightSize);

    // Сливаем отсортированные части в один массив
    int* mergedResult = merge(sortedLeft, leftSize, sortedRight, rightSize);

    delete[] left;
    delete[] right;
    delete[] sortedLeft;
    delete[] sortedRight;

    return mergedResult;
}

int main()
{
    setlocale(LC_ALL, "rus");

    int size{};
    std::cout << "Введите размер массива: ";
    std::cin >> size;
    if (size <= 0) return 0;
    int* arr = new int[size] {};

    std::cout << "Введите массив: ";
    for (int i{}; i < size; ++i)
    {
        std::cin >> arr[i];
    }

    int* sortedArr = merge_sort(arr, size);

    for (int i{}; i < size; ++i)
    {
        std::cout << sortedArr[i] << " ";
    }
    std::cout << std::endl;

    delete[] arr;
    delete[] sortedArr;

    return EXIT_SUCCESS;
}