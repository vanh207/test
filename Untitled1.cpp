#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <algorithm>

using namespace std;

class Book {
private:
    string bookId;
    string title;
    string author;
    double price;

public:
    Book() : bookId(""), title(""), author(""), price(0.0) {}

    Book(string id, string t, string a, double p) : bookId(id), title(t), author(a), price(p) {}

    string getBookId() const { return bookId; }
    void setBookId(string id) { bookId = id; }

    string getTitle() const { return title; }
    void setTitle(string t) { title = t; }

    string getAuthor() const { return author; }
    void setAuthor(string a) { author = a; }

    double getPrice() const { return price; }
    void setPrice(double p) { price = p; }

    void input() {
        cout << "Nhap ma sach: ";
        getline(cin, bookId);
        cout << "Nhap ten sach: ";
        getline(cin, title);
        cout << "Nhap tac gia: ";
        getline(cin, author);
        cout << "Nhap gia ban: ";
        cin >> price;
        cin.ignore();
    }

    void display() const {
        cout << left << setw(15) << bookId
             << setw(30) << title
             << setw(25) << author
             << setw(15) << price << endl;
    }
};

class BookManager {
private:
    vector<Book> bookList;

    bool isIdExist(const string& id) const {
        for (const auto& book : bookList) {
            if (book.getBookId() == id) return true;
        }
        return false;
    }

public:
    void addBook() {
        Book newBook;
        string id;
        cout << "Nhap ma sach: ";
        getline(cin, id);
        if (isIdExist(id)) {
            cout << "Ma sach da ton tai! Vui long nhap ma khac." << endl;
            return;
        }
        newBook.setBookId(id);

        string t, a;
        double p;
        cout << "Nhap ten sach: ";
        getline(cin, t);
        newBook.setTitle(t);

        cout << "Nhap tac gia: ";
        getline(cin, a);
        newBook.setAuthor(a);

        cout << "Nhap gia ban: ";
        cin >> p;
        cin.ignore();
        newBook.setPrice(p);

        bookList.push_back(newBook);
        cout << "Them sach thanh cong!" << endl;
    }

    void displayAll() const {
        if (bookList.empty()) {
            cout << "Danh sach hien dang trong!" << endl;
            return;
        }
        cout << string(85, '-') << endl;
        cout << left << setw(15) << "Ma sach"
             << setw(30) << "Ten sach"
             << setw(25) << "Tac gia"
             << setw(15) << "Gia ban" << endl;
        cout << string(85, '-') << endl;
        for (const auto& book : bookList) {
            book.display();
        }
        cout << string(85, '-') << endl;
    }

    void updatePrice() {
        string id;
        cout << "Nhap ma sach can cap nhat gia: ";
        getline(cin, id);
        for (auto& book : bookList) {
            if (book.getBookId() == id) {
                double newPrice;
                cout << "Nhap gia ban moi: ";
                cin >> newPrice;
                cin.ignore();
                book.setPrice(newPrice);
                cout << "Cap nhat gia ban thanh cong!" << endl;
                return;
            }
        }
        cout << "Khong tim thay ma sach trong danh sach!" << endl;
    }

    void deleteBook() {
        string id;
        cout << "Nhap ma sach can xoa: ";
        getline(cin, id);
        for (auto it = bookList.begin(); it != bookList.end(); ++it) {
            if (it->getBookId() == id) {
                bookList.erase(it);
                cout << "Da xoa sach thanh cong!" << endl;
                return;
            }
        }
        cout << "Khong tim thay ma sach trong danh sach!" << endl;
    }

    void searchByAuthor() const {
        string targetAuthor;
        cout << "Nhap tac gia can tim: ";
        getline(cin, targetAuthor);
        bool found = false;
        for (const auto& book : bookList) {
            if (book.getAuthor() == targetAuthor) {
                if (!found) {
                    cout << "\nDanh sach cac cuon sach cua tac gia " << targetAuthor << ":" << endl;
                    cout << string(85, '-') << endl;
                    cout << left << setw(15) << "Ma sach" << setw(30) << "Ten sach"
                         << setw(25) << "Tac gia" << setw(15) << "Gia ban" << endl;
                    cout << string(85, '-') << endl;
                    found = true;
                }
                book.display();
            }
        }
        if (!found) {
            cout << "Khong co sach nao cua tac gia nay trong danh sach!" << endl;
        } else {
            cout << string(85, '-') << endl;
        }
    }

    void sortBooks() {
        sort(bookList.begin(), bookList.end(), [](const Book& a, const Book& b) {
            if (a.getPrice() == b.getPrice()) {
                return a.getTitle() < b.getTitle();
            }
            return a.getPrice() < b.getPrice();
        });
        cout << "Da sap xep danh sach thanh cong!" << endl;
    }
};

int main() {
    BookManager manager;
    int choice;

    do {
        cout << "\n===== CHUONG TRINH QUAN LY SACH =====" << endl;
        cout << "1. Them moi sach" << endl;
        cout << "2. Hien thi danh sach sach" << endl;
        cout << "3. Cap nhat gia ban theo Ma sach" << endl;
        cout << "4. Xoa sach theo Ma sach" << endl;
        cout << "5. Tim kiem sach theo Tac gia" << endl;
        cout << "6. Sap xep danh sach" << endl;
        cout << "0. Thoat chuong trinh" << endl;
        cout << "=====================================" << endl;
        cout << "Moi ban nhap lua chon (0-6): ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1: manager.addBook(); break;
            case 2: manager.displayAll(); break;
            case 3: manager.updatePrice(); break;
            case 4: manager.deleteBook(); break;
            case 5: manager.searchByAuthor(); break;
            case 6: manager.sortBooks(); break;
            case 0: cout << "Dang thoat chuong trinh..." << endl; break;
            default: cout << "Lua chon khong hop le! Vui long nhap lai." << endl;
        }
    } while (choice != 0);

    return 0;
}
