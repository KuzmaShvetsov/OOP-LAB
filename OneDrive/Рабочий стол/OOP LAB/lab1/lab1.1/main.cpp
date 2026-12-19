#include <iostream>

int main() {

    double* arr = new double[10];

    std::cout << "Адрес начала массива: " << arr << std::endl;

    for (int i = 0; i < 10; i++) {
        arr[i] = i * 4;
        if (&arr[i] == arr) {
            std::cout << "Элемент " << arr[i] << " находится в начале массива" << std::endl;
        }
        else {
            std::cout << "Элемент " << arr[i] << " находится на расстоянии " << &arr[i] - arr << " от начала массива" << std::endl;
        }
    }
    delete[] arr;
    return 0;
}