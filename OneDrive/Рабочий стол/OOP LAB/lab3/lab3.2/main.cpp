#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>

using namespace std;

class Base {
protected:
    int id;

public:
    Base(int id) : id(id) {}

    virtual ~Base() {
        cout << "Удален объект Base с id = " << id << endl;
    }

    virtual Base* clone() const {
        return new Base(*this);
    }

    virtual void showBehavior() const {
        cout << "[Base] id = " << id << ": выполняет базовое действие." << endl;
    }
};

class Derived : public Base {
private:
    int extraValue;

public:
    Derived(int id, int extra) : Base(id), extraValue(extra) {}

    ~Derived() override {
        cout << "Удален объект Derived с id = " << id << endl;
    }

    Base* clone() const override {
        return new Derived(*this);
    }

    void showBehavior() const override {
        cout << "[Derived] id = " << id << ", доп. значение = " << extraValue << ": выполняет расширенное действие." << endl;
    }
};

void add(vector<Base*>& storage, Base* copyObj) {
    storage.push_back(copyObj);
}

int main() {
    setlocale(LC_ALL, "Russian");
    srand(time(0));

    vector<Base*> storage;

    cout << "--- Генерация и добавление копий в хранилище ---" << endl;
    for (int i = 1; i <= 5; i++) {
        int randNum = rand() % 100 + 1;

        if (randNum % 2 == 0) {
            Base tempObj(i);
            cout << "Создан временный Base (число " << randNum << " четное)" << endl;
            add(storage, tempObj.clone());
        }
        else {
            Derived tempObj(i, i * 100);
            cout << "Создан временный Derived (число " << randNum << " нечетное)" << endl;
            add(storage, tempObj.clone());
        }
    }

    cout << "\n--- Демонстрация разного поведения объектов ---" << endl;
    for (size_t i = 0; i < storage.size(); i++) {
        storage[i]->showBehavior();
    }

    cout << "\n--- Освобождение ресурсов ---" << endl;
    for (size_t i = 0; i < storage.size(); i++) {
        delete storage[i];
    }
    storage.clear();

    return 0;
}