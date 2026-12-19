#include <iostream>
#include <string>

class  Publication {
private:
    std::string title;
    float price;

public:
    void getdata() {
        std::cout << "Введите название: ";
        std::cin.get();
        std::getline(std::cin, title);
        std::cout << "Введите цену: ";
        std::cin >> price;
    }

    void putdata() {
        std::cout << "Название: " << title << ", Цена: " << price << " руб" << std::endl;
    }
};
class Sales {
private:
    float monthly_sales[3];
public:
    void getdata() {
        for (int i = 0; i < 3; i++) {
            std::cout << "Введите продажи за " << i + 1 << "-й месяц: ";
            std::cin >> monthly_sales[i];
        }
    }
    void putdata() {
        std::cout << "Продажи за последние 3 месяца: ";
        for (int i = 0; i < 3; i++) {
            std::cout << monthly_sales[i] << " ";
        }
        std::cout << std::endl;
    }
};

class Book : public Publication, public Sales {
private:
    int pages;
public:
    void getdata() {
        Publication::getdata();
        Sales::getdata();

        std::cout << "Введите количество страниц: ";
        std::cin >> pages;
    }
    void putdata() {
        Publication::putdata();
        Sales::putdata();
        std::cout << "Количество страниц: " << pages << std::endl;
    }

};

class AudioBook : public Publication, public Sales {
private:
    float playing_time;
public:
    void getdata() {
        Publication::getdata();
        Sales::getdata();

        std::cout << "Введите длительность аудиокниги: ";
        std::cin >> playing_time;
    }
    void putdata() {
        Publication::putdata();
        Sales::putdata();
        std::cout << "Длительность аудиокниги: " << playing_time << " минут" << std::endl;
    }

};

int main() {

    setlocale(LC_ALL, "Russian");

    std::cout << "--- ВВОД ДАННЫХ ДЛЯ ОБЫЧНОЙ КНИГИ ---" << std::endl;
    Book myBook;
    myBook.getdata();

    std::cout << "\n--- ВВОД ДАННЫХ ДЛЯ АУДИОКНИГИ ---" << std::endl;
    AudioBook myAudio;
    myAudio.getdata();

    std::cout << "\n=== ВЫВОД ИНФОРМАЦИИ ===" << std::endl;
    myBook.putdata();
    std::cout << "------------------------" << std::endl;
    myAudio.putdata();



    return 0;
}