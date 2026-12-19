#include <iostream>
#include <string>
#include <stdexcept>

using namespace std;

class Error {
protected:
    string msg;
public:
    Error(string m) {
        msg = m;
    }
    virtual ~Error() {}

    virtual void show() {
        cout << "Ошибка: " << msg << endl;
    }
};

class MemoryError : public Error {
public:
    MemoryError(string m = "Ошибка доступа к памяти") : Error(m) {}

    void show() override {
        cout << "Ошибка доступа к памяти: " << msg << endl;
    }
};

class MathError : public Error {
public:
    MathError(string m = "Математическая ошибка") : Error(m) {}

    void show() override {
        cout << "Математическая ошибка: " << msg << endl;
    }
};

class ZeroDivideError : public MathError {
public:
    ZeroDivideError(string m = "Деление на ноль") : MathError(m) {}

    void show() override {
        cout << "Деление на ноль: " << msg << endl;
    }
};

class OverflowError : public MathError {
public:
    OverflowError(string m = "Переполнение") : MathError(m) {}

    void show() override {
        cout << "Переполнение: " << msg << endl;
    }
};

template <class T>
class Array {
private:
    T** arr;
    int size;
public:
    Array(int s) {
        if (s <= 0) {
            throw runtime_error("Размер массива должен быть больше нуля");
        }
        size = s;
        arr = new T * [size];
        for (int i = 0; i < size; i++) {
            arr[i] = NULL;
        }
    }

    ~Array() {
        for (int i = 0; i < size; i++) {
            if (arr[i] != NULL) {
                delete arr[i];
            }
        }
        delete[] arr;
    }

    T*& operator[](int index) {
        if (index < 0 || index >= size) {
            throw out_of_range("Выход за границы массива");
        }
        return arr[index];
    }

    int getSize() {
        return size;
    }
};

int main() {
    setlocale(LC_ALL, "Russian");

    try {
        Array<Error> errors(4);
        errors[0] = new MemoryError("Неверный указатель");
        errors[1] = new MathError("Отрицательный корень");
        errors[2] = new ZeroDivideError();
        errors[3] = new OverflowError("Слишком большое число");

        for (int i = 0; i < errors.getSize(); i++) {
            errors[i]->show();
        }

        cout << endl;

        Array<string> words(2);
        words[0] = new string("Первая строка");
        words[1] = new string("Вторая строка");

        for (int i = 0; i < words.getSize(); i++) {
            cout << *words[i] << endl;
        }

        cout << endl;
        errors[5]->show();
    }
    catch (out_of_range& e) {
        cout << "Исключение (индекс): " << e.what() << endl;
    }
    catch (runtime_error& e) {
        cout << "Исключение (runtime_error): " << e.what() << endl;
    }

    try {
        Array<int> badArray(-3);
    }
    catch (runtime_error& e) {
        cout << "Исключение при создании: " << e.what() << endl;
    }

    return 0;
}
