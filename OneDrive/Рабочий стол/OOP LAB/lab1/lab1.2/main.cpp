#include <iostream>

enum BookType {
    FICTION,
    TECHNICAL
};
class Book {
private:
    std::string title;
    std::string author;
    BookType type;
public:
    Book(std::string t, std::string a, BookType typeParam) {

        if (t.empty()) {
            title = "UnknownTitle";
        }
        else {
            title = t;
        }

        if (a.empty()) {
            author = "UnknownTitle";
        }
        else {
            author = a;
        }

        type = typeParam;
    }
    BookType getType() {
        return type;
    }
};
int fictionCount = 0;
int techCount = 0;
void countBooks(Book* library[], int size) {
    fictionCount = 0;
    techCount = 0;

    for (int i = 0; i < size; i++) {
        switch (library[i]->getType()) {
        case FICTION:
            fictionCount++;
            break;

        case TECHNICAL:
            techCount++;
            break;
        }
    }
}

void countBooksAlt(Book* library[], int size) {
    fictionCount = 0;
    techCount = 0;

    for (int i = 0; i < size; i++) {

        (library[i]->getType() == FICTION) ? fictionCount++ : techCount++;
    }
}

int main() {
    int size = 3;
    Book* library[3];

    library[0] = new Book("Гарри Поттер", "Дж. Роулинг", FICTION);
    library[1] = new Book("Чистый код", "Роберт Мартин", TECHNICAL);
    library[2] = new Book("", "Аноним", FICTION);

    countBooks(library, size);

    std::cout << "Кол-во технической литературы: " << techCount << "\nКол-во художественной литературы: " << fictionCount << std::endl;

    countBooksAlt(library, size);

    std::cout << "\nРезультат работы альтернативного способа\n" << "Кол-во технической литературы: " << techCount << "\nКол-во художественной литературы: " << fictionCount << std::endl;

    for (int i = 0; i < size; i++) {
        delete library[i];
    }

    return 0;
}

