#include <iostream>
#include <vector>
#include <string>

using namespace std;

class Detail;

template <typename T>
void createAndAdd(vector<Detail*>& storage, string name, double weight, int count = 0);

class Detail {
protected:
    string name;
    double weight;

    Detail(string n, double w, int c = 0) : name(n), weight(w) {}

    template <typename T>
    friend void createAndAdd(vector<Detail*>& storage, string name, double weight, int count);

public:
    virtual ~Detail() {
        cout << "Удалена деталь: " << name << endl;
    }

    virtual void show() const {
        cout << "Деталь: " << name << ", вес: " << weight << " кг" << endl;
    }
};

class Assembly : public Detail {
protected:
    int count;

    Assembly(string n, double w, int c) : Detail(n, w), count(c) {}

    template <typename T>
    friend void createAndAdd(vector<Detail*>& storage, string name, double weight, int count);

public:
    ~Assembly() override {
        cout << "Удалена сборка: " << name << endl;
    }

    void show() const override {
        cout << "Сборка: " << name << ", вес: " << weight << " кг, деталей: " << count << endl;
    }
};

template <typename T>
void createAndAdd(vector<Detail*>& storage, string name, double weight, int count) {
    storage.push_back(new T(name, weight, count));
}

int main() {
    setlocale(LC_ALL, "Russian");

    vector<Detail*> storage;

    createAndAdd<Detail>(storage, "Болт", 0.1);
    createAndAdd<Assembly>(storage, "Редуктор", 15.5, 10);
    createAndAdd<Detail>(storage, "Гайка", 0.05);

    for (size_t i = 0; i < storage.size(); i++) {
        storage[i]->show();
    }

    cout << "--- Очистка памяти ---" << endl;
    for (size_t i = 0; i < storage.size(); i++) {
        delete storage[i];
    }
    storage.clear();

    return 0;
}