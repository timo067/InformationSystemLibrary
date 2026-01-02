#include <iostream>
#include <string>
#include <fstream>

using namespace std;

struct Book
{
    string isbn;
    string title;
    string author;
    string publisher;
    double price;
    int year;
    int totalCopies;
    int availableCopies;
    int borrowCount;
};

const int MAX_BOOKS = 100;
const string FILE_NAME = "library.txt";

void saveToFile(Book books[], int count)
{
    ofstream file(FILE_NAME);
    for (int i = 0; i < count; ++i)
    {
        Book &b = books[i];
        file << b.isbn << "|"
            << b.title << "|"
            << b.author << "|"
            << b.price << "|"
            << b.totalCopies << "|"
            << b.availableCopies << "|"
            << b.year << "|"
            << b.publisher << "|"
            << b.borrowCount << endl;
    }
}

void loadFromFile(Book books[], int &count)
{
    ifstream file(FILE_NAME);
    count = 0;

    if (!file)
        return;

    while (count < MAX_BOOKS)
    {
        Book b;
        string temp;

        if (!getline(file, b.isbn, '|')) break;
        if (!getline(file, b.title, '|')) break;
        if (!getline(file, b.author, '|')) break;

        if (!getline(file, temp, '|')) break;
        b.price = stod(temp);

        if (!getline(file, temp, '|')) break;
        b.totalCopies = stoi(temp);

        if (!getline(file, temp, '|')) break;
        b.availableCopies = stoi(temp);

        if (!getline(file, temp, '|')) break;
        b.year = stoi(temp);

        if (!getline(file, b.publisher, '|')) break;
        if (!getline(file, temp)) break;
        b.borrowCount = stoi(temp);

        books[count++] = b;
    }
}

void addBook(Book books[], int &count)
{
    if (count == MAX_BOOKS)
    {
        cout << "Library is full\n";
        return;
    }

    Book b;
    cout << "ISBN: "; getline(cin, b.isbn);
    cout << "Title: "; getline(cin, b.title);
    cout << "Author: "; getline(cin, b.author);
    cout << "Price: "; cin >> b.price;
    cout << "Year: "; cin >> b.year;
    cout << "Total copies (0-5): "; cin >> b.totalCopies;
    cin.ignore();

    if (b.totalCopies < 0) b.totalCopies = 0;
    if (b.totalCopies > 5) b.totalCopies = 5;

    b.availableCopies = b.totalCopies;
    b.borrowCount = 0;

    cout << "Publisher: ";
    getline(cin, b.publisher);

    books[count++] = b;
    cout << "Book added\n";
}

void displayBooks(Book books[], int count)
{
    if (count == 0)
    {
        cout << "No books available\n";
        return;
    }

    for (int i = 0; i < count; ++i)
    {
        Book b = books[i];
        cout << i + 1 << ". "
            << b.title << " | "
            << b.author << " | "
            << b.year << " | "
            << b.price << " | "
            << b.availableCopies << "/" << b.totalCopies
            << " | Borrowed: " << b.borrowCount << endl;
    }
}

void lowestPrice(Book books[], int count)
{
    if (count == 0) return;

    double minPrice = books[0].price;

    for (int i = 1; i < count; ++i)
        if (books[i].price < minPrice)
            minPrice = books[i].price;

    cout << "Lowest price: " << minPrice << endl;

    for (int i = 0; i < count; ++i)
        if (books[i].price == minPrice)
            cout << books[i].title << " by " << books[i].author << endl;
}

void searchByAuthor(Book books[], int count)
{
    string author;
    cout << "Author: ";
    getline(cin, author);

    bool found = false;

    for (int i = 0; i < count; ++i)
    {
        if (books[i].author == author)
        {
            cout << books[i].title << " (" << books[i].year << ")\n";
            found = true;
        }
    }

    if (!found)
        cout << "No books found\n";
}

void sortByYear(Book books[], int count)
{
    for (int i = 0; i < count - 1; ++i)
    {
        int minIdx = i;
        for (int j = i + 1; j < count; ++j)
        {
            if (books[j].year < books[minIdx].year)
                minIdx = j;
        }
        if (minIdx != i)
        {
            Book tmp = books[i];
            books[i] = books[minIdx];
            books[minIdx] = tmp;
        }
    }

    cout << "Sorted by year\n";
}

void borrowBook(Book books[], int count)
{
    string isbn;
    cout << "ISBN: ";
    getline(cin, isbn);

    for (int i = 0; i < count; ++i)
    {
        if (books[i].isbn == isbn)
        {
            if (books[i].availableCopies > 0)
            {
                books[i].availableCopies--;
                books[i].borrowCount++;
                cout << "Book borrowed\n";
            }
            else
                cout << "No copies available\n";
            return;
        }
    }
    cout << "Book not found\n";
}

void returnBook(Book books[], int count)
{
    string isbn;
    cout << "ISBN: ";
    getline(cin, isbn);

    for (int i = 0; i < count; ++i)
    {
        if (books[i].isbn == isbn)
        {
            if (books[i].availableCopies < books[i].totalCopies)
            {
                books[i].availableCopies++;
                cout << "Book returned\n";
            }
            else
                cout << "All copies already returned\n";
            return;
        }
    }
    cout << "Book not found\n";
}

int main()
{
    Book books[MAX_BOOKS];
    int bookCount = 0;
    loadFromFile(books, bookCount);

    int choice;

    while (true)
    {
        cout << "\n1.Add 2.Display 3.LowestPrice 4.ByAuthor 5.SortYear\n";
        cout << "6.Save 7.Load 8.Borrow 9.Return 0.Exit\n";
        cout << "Choice: ";
        cin >> choice;
        cin.ignore();

        if (choice == 1) addBook(books, bookCount);
        else if (choice == 2) displayBooks(books, bookCount);
        else if (choice == 3) lowestPrice(books, bookCount);
        else if (choice == 4) searchByAuthor(books, bookCount);
        else if (choice == 5) sortByYear(books, bookCount);
        else if (choice == 6) saveToFile(books, bookCount);
        else if (choice == 7) loadFromFile(books, bookCount);
        else if (choice == 8) borrowBook(books, bookCount);
        else if (choice == 9) returnBook(books, bookCount);
        else if (choice == 0)
        {
            saveToFile(books, bookCount);
            break;
        }
    }

    return 0;
}
