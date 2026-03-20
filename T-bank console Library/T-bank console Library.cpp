#define NOMINMAX
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <sstream>
#include <cctype>
#include <limits>

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

struct Book {
    string title;
    string author;
    string genre;
    int year;
    string description;
    bool isRead;
    bool isFavorite;
};

vector<Book> library;

void saveToFile(const string& filename) {
    ofstream out(filename);
    if (!out) {
        cerr << "Ошибка: не удалось открыть файл для сохранения." << endl;
        return;
    }
    for (const auto& book : library) {
        out << book.title << '\n'
            << book.author << '\n'
            << book.genre << '\n'
            << book.year << '\n'
            << book.description << '\n'
            << book.isRead << '\n'
            << book.isFavorite << '\n'
            << "---\n";
    }
    out.close();
    cout << "Данные сохранены в файл " << filename << endl;
}

void loadFromFile(const string& filename) {
    ifstream in(filename);
    if (!in) {
        cout << "Файл не найден. Будет создана новая библиотека." << endl;
        return;
    }
    library.clear();
    string line;
    Book book;
    int fieldIndex = 0;
    while (getline(in, line)) {
        if (line == "---") {
            library.push_back(book);
            fieldIndex = 0;
            continue;
        }
        switch (fieldIndex) {
        case 0: book.title = line; break;
        case 1: book.author = line; break;
        case 2: book.genre = line; break;
        case 3: book.year = stoi(line); break;
        case 4: book.description = line; break;
        case 5: book.isRead = (line == "1"); break;
        case 6: book.isFavorite = (line == "1"); break;
        }
        fieldIndex++;
    }
    in.close();
    cout << "Загружено книг: " << library.size() << endl;
}

string toLower(string s) {
    transform(s.begin(), s.end(), s.begin(), ::tolower);
    return s;
}

void addBook() {
    Book newBook;
    cout << "Введите название книги: ";
    cin.ignore();
    getline(cin, newBook.title);
    cout << "Введите автора: ";
    getline(cin, newBook.author);
    cout << "Введите жанр: ";
    getline(cin, newBook.genre);
    cout << "Введите год издания: ";
    cin >> newBook.year;
    cin.ignore();
    cout << "Введите краткое описание: ";
    getline(cin, newBook.description);
    newBook.isRead = false;
    newBook.isFavorite = false;
    library.push_back(newBook);
    cout << "Книга добавлена!" << endl;
}

void displayBook(int index, const Book& book) {
    cout << index + 1 << ". " << book.title << " | " << book.author << " | "
        << book.genre << " | " << book.year << " | Прочитана: "
        << (book.isRead ? "Да" : "Нет") << " | Избранное: "
        << (book.isFavorite ? "Да" : "Нет") << endl;
    cout << "   Описание: " << book.description << endl;
}

void viewBooks() {
    if (library.empty()) {
        cout << "Библиотека пуста." << endl;
        return;
    }
    vector<Book> books = library;
    cout << "Сортировать по: 1 - название, 2 - автор, 3 - год (0 - без сортировки): ";
    int sortChoice;
    cin >> sortChoice;
    cin.ignore();
    switch (sortChoice) {
    case 1:
        sort(books.begin(), books.end(), [](const Book& a, const Book& b) {
            return a.title < b.title;
            });
        break;
    case 2:
        sort(books.begin(), books.end(), [](const Book& a, const Book& b) {
            return a.author < b.author;
            });
        break;
    case 3:
        sort(books.begin(), books.end(), [](const Book& a, const Book& b) {
            return a.year < b.year;
            });
        break;
    default:
        break;
    }
    cout << "Фильтровать по жанру (введите жанр или 0 для пропуска): ";
    string genreFilter;
    getline(cin, genreFilter);
    bool filterGenre = (genreFilter != "0");
    cout << "Фильтровать по статусу (1 - прочитана, 2 - не прочитана, 0 - все): ";
    int statusFilter;
    cin >> statusFilter;
    cin.ignore();
    for (size_t i = 0; i < books.size(); ++i) {
        const Book& book = books[i];
        if (filterGenre && toLower(book.genre) != toLower(genreFilter))
            continue;
        if (statusFilter == 1 && !book.isRead)
            continue;
        if (statusFilter == 2 && book.isRead)
            continue;
        int originalIndex = -1;
        for (size_t j = 0; j < library.size(); ++j) {
            if (library[j].title == book.title && library[j].author == book.author &&
                library[j].year == book.year) {
                originalIndex = j;
                break;
            }
        }
        displayBook(originalIndex, book);
    }
}

void addToFavorites() {
    if (library.empty()) {
        cout << "Библиотека пуста." << endl;
        return;
    }
    cout << "Введите номер книги для добавления в избранное: ";
    int index;
    cin >> index;
    cin.ignore();
    if (index < 1 || index > library.size()) {
        cout << "Неверный номер." << endl;
        return;
    }
    library[index - 1].isFavorite = true;
    cout << "Книга добавлена в избранное." << endl;
}

void changeStatus() {
    if (library.empty()) {
        cout << "Библиотека пуста." << endl;
        return;
    }
    cout << "Введите номер книги для изменения статуса: ";
    int index;
    cin >> index;
    cin.ignore();
    if (index < 1 || index > library.size()) {
        cout << "Неверный номер." << endl;
        return;
    }
    Book& book = library[index - 1];
    cout << "Текущий статус: " << (book.isRead ? "Прочитана" : "Не прочитана") << endl;
    cout << "Установить статус (1 - прочитана, 2 - не прочитана): ";
    int newStatus;
    cin >> newStatus;
    cin.ignore();
    if (newStatus == 1) {
        book.isRead = true;
    }
    else if (newStatus == 2) {
        book.isRead = false;
    }
    else {
        cout << "Неверный выбор." << endl;
        return;
    }
    cout << "Статус изменён." << endl;
}

void removeFromFavorites() {
    if (library.empty()) {
        cout << "Библиотека пуста." << endl;
        return;
    }
    cout << "Введите номер книги для удаления из избранного: ";
    int index;
    cin >> index;
    cin.ignore();
    if (index < 1 || index > library.size()) {
        cout << "Неверный номер." << endl;
        return;
    }
    if (!library[index - 1].isFavorite) {
        cout << "Книга не находится в избранном." << endl;
        return;
    }
    library[index - 1].isFavorite = false;
    cout << "Книга удалена из избранного." << endl;
}

void listFavorites() {
    bool found = false;
    for (size_t i = 0; i < library.size(); ++i) {
        if (library[i].isFavorite) {
            displayBook(i, library[i]);
            found = true;
        }
    }
    if (!found) {
        cout << "Избранных книг нет." << endl;
    }
}

void deleteBook() {
    if (library.empty()) {
        cout << "Библиотека пуста." << endl;
        return;
    }
    cout << "Введите номер книги для удаления: ";
    int index;
    cin >> index;
    cin.ignore();
    if (index < 1 || index > library.size()) {
        cout << "Неверный номер." << endl;
        return;
    }
    cout << "Вы уверены, что хотите удалить книгу \"" << library[index - 1].title << "\"? (y/n): ";
    char confirm;
    cin >> confirm;
    cin.ignore();
    if (confirm == 'y' || confirm == 'Y') {
        library.erase(library.begin() + index - 1);
        cout << "Книга удалена." << endl;
    }
    else {
        cout << "Удаление отменено." << endl;
    }
}

void searchBooks() {
    cout << "Введите ключевое слово для поиска: ";
    string keyword;
    cin.ignore();
    getline(cin, keyword);
    string lowerKeyword = toLower(keyword);
    bool found = false;
    for (size_t i = 0; i < library.size(); ++i) {
        const Book& book = library[i];
        if (toLower(book.title).find(lowerKeyword) != string::npos ||
            toLower(book.author).find(lowerKeyword) != string::npos ||
            toLower(book.description).find(lowerKeyword) != string::npos) {
            displayBook(i, book);
            found = true;
        }
    }
    if (!found) {
        cout << "Книги не найдены." << endl;
    }
}

void showMenu() {
    cout << "\n=== T-Библиотека ===\n";
    cout << "1. Добавить книгу\n";
    cout << "2. Просмотреть книги\n";
    cout << "3. Добавить в избранное\n";
    cout << "4. Изменить статус прочтения\n";
    cout << "5. Удалить из избранного\n";
    cout << "6. Список избранных книг\n";
    cout << "7. Удалить книгу\n";
    cout << "8. Поиск книг\n";
    cout << "9. Сохранить и выйти\n";
    cout << "Ваш выбор: ";
}

int main() {
#ifdef _WIN32
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
#endif

    const string filename = "library.txt";
    loadFromFile(filename);

    int choice;
    do {
        showMenu();
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore((numeric_limits<streamsize>::max)(), '\n');
            cout << "Ошибка ввода. Пожалуйста, введите число от 1 до 9." << endl;
            continue;
        }
        cin.ignore();

        switch (choice) {
        case 1: addBook(); break;
        case 2: viewBooks(); break;
        case 3: addToFavorites(); break;
        case 4: changeStatus(); break;
        case 5: removeFromFavorites(); break;
        case 6: listFavorites(); break;
        case 7: deleteBook(); break;
        case 8: searchBooks(); break;
        case 9: saveToFile(filename); cout << "До свидания!" << endl; break;
        default: cout << "Неверный выбор. Попробуйте снова." << endl;
        }
    } while (choice != 9);

    return 0;
}