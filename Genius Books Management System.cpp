#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include <algorithm>
#include <sstream>
#include <limits>
#include <ctime>
#include <map>

using namespace std;

// Book data structure
struct Book {
    string title;
    string author;
    string genre;
    double price;
    int id;
    int stock;

    Book() : id(0), price(0.0), stock(0) {}
    Book(int i, string t, string a, string g, double p, int s)
        : id(i), title(t), author(a), genre(g), price(p), stock(s) {}
};

// Sale data structure
struct Sale {
    int saleId;
    int bookId;
    int quantity;
    double unitPrice;
    double totalPrice;
    string bookTitle;
    string date;
    string soldBy;

    Sale() : saleId(0), bookId(0), quantity(0), unitPrice(0.0), totalPrice(0.0) {}
    Sale(int sid, int bid, string bt, int q, double up, double tp, string d, string sb)
        : saleId(sid), bookId(bid), bookTitle(bt), quantity(q), unitPrice(up), totalPrice(tp), date(d), soldBy(sb) {}
};

// User data structure
struct User {
    string username;
    string password;
    string email;
    string fullName;
    string userType; // "admin" or "customer/user"
    string registrationDate;

    User() {}
    User(string f, string u, string p, string e, string t, string r)
        : fullName(f), username(u), password(p), email(e), userType(t), registrationDate(r) {}
};

class GeniusBooksSystem {
private:
    vector<Book> books;
    vector<Sale> sales;
    vector<User> users;
    bool isLoggedIn;
    string currentUser;
    string currentUserType;
    int nextBookId;
    int nextSaleId;
    bool isFirstRunFlag; 

    // File names
    const string BOOKS_FILE = "books.txt";
    const string SALES_FILE = "sales.txt";
    const string USERS_FILE = "users.txt";

public:
    GeniusBooksSystem() : isLoggedIn(false), nextBookId(1), nextSaleId(1), isFirstRunFlag(true) {
        initializeSystem();
    }

    // Initialize system and load data
    void initializeSystem() {
        loadUsersFromFile();
        loadBooksFromFile();
        loadSalesFromFile();
        createDefaultAdmin();
    }

    // Create default admin user if no users exist
    void createDefaultAdmin() {
        if (users.empty()) {
            users.push_back(User("System Administrator", "admin", "admin123", "admin@geniusbooks.com", "admin", getCurrentDate()));
            saveUsersToFile();
            cout << "\n=== SYSTEM INITIALIZATION ===" << endl;
            cout << "Default admin account created successfully!" << endl;
            cout << "Username: admin" << endl;
            cout << "Password: admin123" << endl;
            cout << "Please change the default password after first login." << endl;
            cout << "\n" << string(40, '=') << endl;
        }
    }

    // user registration with validation
    bool registerUser() {
        clearScreen();
        cout << "\n===+ CUSTOMER REGISTRATION +===" << endl;
        cout << string(40, '=') << endl;
        User newUser;

        // Username validation
        while (true) {
            cout << "Enter username (3-15 characters): ";
            cin >> newUser.username;
            clearInputBuffer();

            if (newUser.username.length() < 3 || newUser.username.length() > 15) {
                cout << "Username must be between 3-15 characters." << endl;
                continue;
            }

            // Check if username already exists
            bool usernameExists = false;
            for (const auto& user : users) {
                if (user.username == newUser.username) {
                    usernameExists = true;
                    break;
                }
            }

            if (usernameExists) {
                cout << "Username already exists. Please choose a different one." << endl;
                continue;
            }

            cout << "Username available!" << endl;
            break;
        }

        // Password validation
        while (true) {
            cout << "Enter password (minimum 6 characters): ";
            cin >> newUser.password;
            clearInputBuffer();

            if (newUser.password.length() < 6) {
                cout << "Password must be at least 6 characters long." << endl;
                continue;
            }

            cout << "Password accepted!" << endl;
            break;
        }

        // Get additional user information
        cout << "Enter full name: ";
        getline(cin, newUser.fullName);

        // Email validation
        while (true) {
            cout << "Enter email address: ";
            getline(cin, newUser.email);

            if (newUser.email.find('@') != string::npos && newUser.email.find('.') != string::npos) {
                cout << "Email format accepted!" << endl;
                break;
            } else {
                cout << "Please enter a valid email address." << endl;
            }
        }

        // Set user type as customer (only admin can create admin accounts)
        newUser.userType = "customer";
        newUser.registrationDate = getCurrentDate();

        // Add user to system
        users.push_back(newUser);
        saveUsersToFile();
        clearScreen();
        cout << "\n" << string(40, '=') << endl;
        cout << "     Registration successful!" << endl;
        cout << string(40, '=') << endl;
        cout << "Account Type: Customer" << endl;
        cout << "Username: " << newUser.username << endl;
        cout << "Full Name: " << newUser.fullName << endl;
        cout << "Email: " << newUser.email << endl;
        cout << "Registration Date: " << newUser.registrationDate << endl;
        cout << string(40, '=') << endl;
        cout << "\nAccount created successfully!" << endl;
        cout << "You can now login with your new account." << endl;
        return true;
    }

    // login function with security
    bool loginUser() {
        clearScreen();
        string username, password;
        int attempts = 0;
        const int MAX_ATTEMPTS = 3;

        cout << "\n======+ USER LOGIN +======" << endl;
        cout << string(26, '=') << endl;

        while (attempts < MAX_ATTEMPTS) {
            cout << "\nAttempt " << (attempts + 1) << " of " << MAX_ATTEMPTS << endl;
            cout << "Username: ";
            cin >> username;
            clearInputBuffer();
            cout << "Password: ";
            cin >> password;
            clearInputBuffer();

            for (const auto& user : users) {
                if (user.username == username && user.password == password) {
                    isLoggedIn = true;
                    currentUser = username;
                    currentUserType = user.userType;
                    cout << "\nLogin successful!" << endl;
                    cout << "Welcome back, " << user.fullName << "!" << endl;
                    cout << "Account Type: " << (user.userType == "admin" ? "Administrator" : "Customer") << endl;
                    cout << "Login Time: " << getCurrentDate() << endl;
                    pauseScreen();
                    return true;
                }
            }

            attempts++;
            cout << "\nInvalid credentials!" << endl;
            if (attempts < MAX_ATTEMPTS) {
                cout << "Attempts remaining: " << (MAX_ATTEMPTS - attempts) << endl;
            }
        }

        cout << "\nMaximum login attempts reached. Access denied." << endl;
        cout << "Please try again later or contact administrator." << endl;
        return false;
    }

    // authentication menu
    bool authenticateUser() {
        while (true) { 
            cout << "\n" << string(60, '-') << endl;
            cout << "        GENIUS BOOKS AUTHENTICATION" << endl;
            cout << string(60, '-') << endl;
            cout << "        1. Login " << endl;
            cout << "        2. Register " << endl;
            cout << "        3. System Information" << endl;
            cout << "        4. Exit" << endl;
            cout << string(60, '-') << endl;
            cout << "     Enter your choice (1-4): ";

            int choice;
            if (cin >> choice) {
                clearInputBuffer();
                switch (choice) {
                    case 1:
                        if (loginUser()) {
                            return true;
                        }
                        break;
                    case 2:
                        if (registerUser()) {
                            pauseScreen();
                        }
                        break;
                    case 3:
                        clearScreen();
                        displaySystemInfo();
                        pauseScreen();
                        break;
                    case 4:
                        clearScreen();
                        cout << "\nThank you for visiting Genius Books System!" << endl;
                        cout << "Have a great day!" << endl;
                        return false;
                    default:
                        cout << "\nInvalid choice. Please select 1-4." << endl;
                }
            } else {
                cout << "\nInvalid input. Please enter a number." << endl;
                cin.clear();
                clearInputBuffer();
            }
        }
    }

    // Display system information
    void displaySystemInfo() {
        cout << "\n===+ SYSTEM INFORMATION +===" << endl;
        cout << string(60, '=') << endl;
        cout << "System Name: Genius Books Management System" << endl;
        cout << "Version: 4.0 " << endl;
        cout << "Total Books: " << books.size() << endl;
        cout << "Total Users: " << users.size() << endl;
        cout << "Total Sales: " << sales.size() << endl;
        cout << "System Status: Active" << endl;
        cout << string(60, '=') << endl;
    }

    void logout() {
        clearScreen();
        cout << "\n=== LOGOUT ===" << endl;
        cout << "User: " << currentUser << " (" << currentUserType << ")" << endl;
        cout << "Logout Time: " << getCurrentDate() << endl;
        cout << "Logout successful!" << endl;

        isLoggedIn = false;
        currentUser = "";
        currentUserType = "";

        cout << "\nThank you for using Genius Books System! You are now logged out." << endl;
        pauseScreen();
    }

    // Save books 
    void saveBooksToFile() {
        ofstream file(BOOKS_FILE);
        if (file.is_open()) {
            file << left << setw(5) << "ID" 
                 << setw(25) << "Title" 
                 << setw(20) << "Author"
                 << setw(18) << "Genre" 
                 << setw(10) << "Price" 
                 << setw(8) << "Stock" << endl;
            file << string(86, '-') << endl;
            for (const auto& book : books) {
                file << left << setw(5) << book.id 
                     << setw(25) << book.title.substr(0, 24)
                     << setw(20) << book.author.substr(0, 19) 
                     << setw(18) << book.genre.substr(0, 17)
                     << setw(10) << fixed << setprecision(2) << book.price
                     << setw(8) << book.stock << endl;
            }
            file.close();
        }
    }

    // Load books 
    void loadBooksFromFile() {
        ifstream file(BOOKS_FILE);
        if (file.is_open()) {
            string line;
            int lineCount = 0;
            
            while (getline(file, line)) {
                lineCount++;
                if (lineCount <= 2 || line.empty()) continue;
                
                Book book;
                try {
                    if (line.length() >= 86) {
                        string idStr = line.substr(0, 5);
                        string title = line.substr(5, 25);
                        string author = line.substr(30, 20);
                        string genre = line.substr(50, 18);
                        string priceStr = line.substr(68, 10);
                        string stockStr = line.substr(78, 8);
                        
                        idStr.erase(idStr.find_last_not_of(" \t") + 1);
                        title.erase(title.find_last_not_of(" \t") + 1);
                        author.erase(author.find_last_not_of(" \t") + 1);
                        genre.erase(genre.find_last_not_of(" \t") + 1);
                        priceStr.erase(priceStr.find_last_not_of(" \t") + 1);
                        stockStr.erase(stockStr.find_last_not_of(" \t") + 1);
                        
                        book.id = stoi(idStr);
                        book.title = title;
                        book.author = author;
                        book.genre = genre;
                        book.price = stod(priceStr);
                        book.stock = stoi(stockStr);
                        
                        books.push_back(book);
                        if (book.id >= nextBookId) {
                            nextBookId = book.id + 1;
                        }
                    }
                } catch (const exception& e) {
                    cout << "Error loading book data: " << e.what() << endl;
                }
            }
            file.close();
        }

        // Add sample books if file is empty
        if (books.empty()) {
            addSampleBooks();
        }
    }

    // Save users 
    void saveUsersToFile() {
        ofstream file(USERS_FILE);
        if (file.is_open()) {
            file << left << setw(15) << "Username" 
                 << setw(15) << "Password"
                 << setw(25) << "Full Name" 
                 << setw(25) << "Email"
                 << setw(10) << "Type" 
                 << setw(20) << "Registration Date" << endl;
            file << string(110, '-') << endl;
            
            for (const auto& user : users) {
                file << left << setw(15) << user.username.substr(0, 14)
                     << setw(15) << user.password.substr(0, 14)
                     << setw(25) << user.fullName.substr(0, 24) 
                     << setw(25) << user.email.substr(0, 24)
                     << setw(10) << user.userType
                     << setw(20) << user.registrationDate.substr(0, 19) << endl;
            }
            file.close();
        }
    }

    // Load users 
    void loadUsersFromFile() {
        ifstream file(USERS_FILE);
        
        if (file.is_open()) {
            string line;
            int lineCount = 0;
            
            while (getline(file, line)) {
                lineCount++;
                if (lineCount <= 2 || line.empty()) continue;
                
                User user;
                try {
                    if (line.length() >= 110) {
                        string username = line.substr(0, 15);
                        string password = line.substr(15, 15);
                        string fullName = line.substr(30, 25);
                        string email = line.substr(55, 25);
                        string userType = line.substr(80, 10);
                        string regDate = line.substr(90, 20);
                        
                        username.erase(username.find_last_not_of(" \t") + 1);
                        password.erase(password.find_last_not_of(" \t") + 1);
                        fullName.erase(fullName.find_last_not_of(" \t") + 1);
                        email.erase(email.find_last_not_of(" \t") + 1);
                        userType.erase(userType.find_last_not_of(" \t") + 1);
                        regDate.erase(regDate.find_last_not_of(" \t") + 1);
                        
                        user.username = username;
                        user.password = password;
                        user.fullName = fullName;
                        user.email = email;
                        user.userType = userType;
                        user.registrationDate = regDate;
                        
                        users.push_back(user);
                    }
                } catch (const exception& e) {
                    cout << "Error loading user data: " << e.what() << endl;
                }
            }
            file.close();
        }
    }

    // Save sales 
    void saveSalesToFile() {
        ofstream file(SALES_FILE);
        if (file.is_open()) {
            file << left << setw(8) << "SaleID" 
                 << setw(8) << "BookID" 
                 << setw(25) << "Book Title"
                 << setw(5) << "Qty" 
                 << setw(12) << "Unit Price" 
                 << setw(12) << "Total Price"
                 << setw(20) << "Date" 
                 << setw(15) << "Sold By" << endl;
            file << string(105, '-') << endl;
    
            for (const auto& sale : sales) {
                file << left << setw(8) << sale.saleId 
                     << setw(8) << sale.bookId
                     << setw(25) << sale.bookTitle.substr(0, 24) 
                     << setw(5) << sale.quantity
                     << setw(12) << fixed << setprecision(2) << sale.unitPrice
                     << setw(12) << fixed << setprecision(2) << sale.totalPrice
                     << setw(20) << sale.date.substr(0, 19)
                     << setw(15) << sale.soldBy.substr(0, 14) << endl;
            }
            file.close();
        }
    }

    // Load sales 
    void loadSalesFromFile() {
        ifstream file(SALES_FILE);
        if (file.is_open()) {
            string line;
            int lineCount = 0;
            
            while (getline(file, line)) {
                lineCount++;
                if (lineCount <= 2 || line.empty()) continue;
                
                Sale sale;
                try{
                    if (line.length() >= 105) {
                        string saleIdStr = line.substr(0, 8);
                        string bookIdStr = line.substr(8, 8);
                        string bookTitle = line.substr(16, 25);
                        string qtyStr = line.substr(41, 5);
                        string unitPriceStr = line.substr(46, 12);
                        string totalPriceStr = line.substr(58, 12);
                        string date = line.substr(70, 20);
                        string soldBy = line.substr(90, 15);
                        
                        saleIdStr.erase(saleIdStr.find_last_not_of(" \t") + 1);
                        bookIdStr.erase(bookIdStr.find_last_not_of(" \t") + 1);
                        bookTitle.erase(bookTitle.find_last_not_of(" \t") + 1);
                        qtyStr.erase(qtyStr.find_last_not_of(" \t") + 1);
                        unitPriceStr.erase(unitPriceStr.find_last_not_of(" \t") + 1);
                        totalPriceStr.erase(totalPriceStr.find_last_not_of(" \t") + 1);
                        date.erase(date.find_last_not_of(" \t") + 1);
                        soldBy.erase(soldBy.find_last_not_of(" \t") + 1);
                        
                        sale.saleId = stoi(saleIdStr);
                        sale.bookId = stoi(bookIdStr);
                        sale.bookTitle = bookTitle;
                        sale.quantity = stoi(qtyStr);
                        sale.unitPrice = stod(unitPriceStr);
                        sale.totalPrice = stod(totalPriceStr);
                        sale.date = date;
                        sale.soldBy = soldBy;
                        
                        sales.push_back(sale);
                        if (sale.saleId >= nextSaleId) {
                            nextSaleId = sale.saleId + 1;
                        }
                    }
                } catch (const exception& e) {
                    cout << "Error loading sales data: " << e.what() << endl;
                }
            }
            file.close();
        }
    }

    // Add sample books 
    void addSampleBooks() {
        books.push_back(Book(1, "The Great Gatsby", "F. Scott Fitzgerald", "Classic Literature", 15.99, 25));
        books.push_back(Book(2, "To Kill a Mockingbird", "Harper Lee", "Classic Literature", 18.50, 30));
        books.push_back(Book(3, "1984", "George Orwell", "Dystopian Fiction", 16.75, 20));
        books.push_back(Book(4, "Pride and Prejudice", "Jane Austen", "Romance", 14.99, 15));
        books.push_back(Book(5, "The Catcher in the Rye", "J.D. Salinger", "Coming-of-age", 17.25, 18));
        books.push_back(Book(6, "Harry Potter Sorcerer", "J.K. Rowling", "Fantasy", 19.99, 40));
        books.push_back(Book(7, "The Lord of the Rings", "J.R.R. Tolkien", "Fantasy", 24.99, 12));
        books.push_back(Book(8, "The Da Vinci Code", "Dan Brown", "Mystery/Thriller", 16.50, 22));
        nextBookId = 9;
        saveBooksToFile();
    }

    // Utility functions 
    void clearScreen() {
        #ifdef _WIN32
            system("cls");
        #else
            system("clear");
        #endif
    }

    void clearInputBuffer() {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    void pauseScreen() {
        cout << "\nPress Enter to continue...";
        cin.get();
    }

    int getValidIntInput(const string& prompt) {
        int value;
        while (true) {
            cout << prompt;
            if (cin >> value && value > 0) {
                clearInputBuffer();
                return value;
            } else {
                cout << "Please enter a valid positive number." << endl;
                cin.clear();
                clearInputBuffer();
            }
        }
    }

    double getValidDoubleInput(const string& prompt) {
        double value;
        while (true) {
            cout << prompt;
            if (cin >> value && value > 0) {
                clearInputBuffer();
                return value;
            } else {
                cout << "Please enter a valid positive number." << endl;
                cin.clear();
                clearInputBuffer();
            }
        }
    }

    string getCurrentDate() {
        time_t now = time(0);
        tm* ltm = localtime(&now);
        stringstream ss;
        ss << 1900 + ltm->tm_year << "-"
           << setw(2) << setfill('0') << (1 + ltm->tm_mon) << "-"
           << setw(2) << setfill('0') << ltm->tm_mday << " "
           << setw(2) << setfill('0') << ltm->tm_hour << ":"
           << setw(2) << setfill('0') << ltm->tm_min << ":"
           << setw(2) << setfill('0') << ltm->tm_sec;
        return ss.str();
    }

    // Check if current user is admin
    bool isAdmin() {
        return currentUserType == "admin";
    }

    // view book 
    void viewAllBooks() {
        cout << "\n=== BOOK CATALOG ===" << endl;
        cout << string(110, '=') << endl;
        cout << left << setw(5) << "ID" 
             << setw(25) << "Title" 
             << setw(18) << "Author"
             << setw(15) << "Genre" 
             << setw(12) << "Price ($)" 
             << setw(8) << "Stock" 
             << setw(12) << "Status" << endl;
        cout << string(110, '-') << endl;

        if (books.empty()) {
            cout << "No books available in the catalog." << endl;
        } else {
            for (const auto& book : books) {
                string status = (book.stock > 0) ? "Available" : "Out of Stock";
                cout << left << setw(5) << book.id 
                     << setw(25) << book.title.substr(0, 23)
                     << setw(18) << book.author.substr(0, 16) 
                     << setw(15) << book.genre.substr(0, 13)
                     << setw(12) << fixed << setprecision(2) << book.price
                     << setw(8) << book.stock 
                     << setw(12) << status << endl;
            }
        }
        cout << string(110, '=') << endl;
        cout << "Total Books: " << books.size() << endl;
    }

    // Search books 
    void searchBooks() {
        if (books.empty()) {
            cout << "\nNo books available to search." << endl;
            return;
        }
        
        clearScreen();
        cout << "\n=== SEARCH BOOKS ===" << endl;
        cout << "1. Search by Title" << endl;
        cout << "2. Search by Author" << endl;
        cout << "3. Search by Genre" << endl;
        cout << "4. Back to Main Menu" << endl;
        cout << "Enter your choice (1-4): ";

        int choice;
        if (!(cin >> choice)) {
            cout << "Invalid input." << endl;
            cin.clear();
            clearInputBuffer();
            return;
        }
        clearInputBuffer();

        if (choice == 4) return;
        
        if (choice < 1 || choice > 4) {
            cout << "Invalid choice. Please select 1-4." << endl;
            return;
        }
        
        string searchTerm;
        cout << "Enter search term: ";
        getline(cin, searchTerm);
        
        if (searchTerm.empty()) {
            cout << "Search term cannot be empty." << endl;
            return;
        }
        
        transform(searchTerm.begin(), searchTerm.end(), searchTerm.begin(), ::tolower);
        vector<Book> results;

        for (const auto& book : books) {
            string searchField;
            switch (choice) {
                case 1: searchField = book.title; break;
                case 2: searchField = book.author; break;
                case 3: searchField = book.genre; break;
                default: continue;
            }

            transform(searchField.begin(), searchField.end(), searchField.begin(), ::tolower);

            if (searchField.find(searchTerm) != string::npos) {
                results.push_back(book);
            }
        }

        // Display search results 
        clearScreen();
        cout << "\n===+ SEARCH RESULTS +===" << endl;
        if (results.empty()) {
            cout << "No books found matching your search term: '" << searchTerm << "'" << endl;
        } else {
            cout << string(110, '-') << endl;
            cout << left << setw(5) << "ID" 
                 << setw(25) << "Title" 
                 << setw(18) << "Author"
                 << setw(15) << "Genre" 
                 << setw(12) << "Price ($)" 
                 << setw(8) << "Stock" 
                 << setw(12) << "Status" << endl;
            cout << string(110, '-') << endl;

            for (const auto& book : results) {
                string status = (book.stock > 0) ? "Available" : "Out of Stock";
                cout << left << setw(5) << book.id 
                     << setw(25) << book.title.substr(0, 23)
                     << setw(18) << book.author.substr(0, 16) 
                     << setw(15) << book.genre.substr(0, 13)
                     << setw(12) << fixed << setprecision(2) << book.price
                     << setw(8) << book.stock 
                     << setw(12) << status << endl;
            }
            cout << string(110, '-') << endl;
            cout << "Found " << results.size() << " book(s) matching '" << searchTerm << "'" << endl;
        }
        cout << string(110, '=') << endl;
    }

    // ADMIN ONLY: Add new book
    void addBook() {
        if (!isAdmin()) {
            cout << "\nACCESS DENIED: Only administrators can add books." << endl;
            return;
        }

        cout << "\n=== ADD NEW BOOK ===" << endl;
        cout << string(35, '=') << endl;

        Book newBook;
        newBook.id = nextBookId++;

        cout << "Book ID: " << newBook.id << " (Auto-generated)" << endl;
        clearInputBuffer();

        cout << "Enter book title: ";
        getline(cin, newBook.title);

        cout << "Enter author name: ";
        getline(cin, newBook.author);

        cout << "Enter genre: ";
        getline(cin, newBook.genre);

        newBook.price = getValidDoubleInput("Enter price: $");
        newBook.stock = getValidIntInput("Enter stock quantity: ");

        books.push_back(newBook);
        saveBooksToFile();

        cout << "\nBook added successfully!" << endl;
        cout << string(35, '-') << endl;
        cout << "Book ID: " << newBook.id << endl;
        cout << "Title: " << newBook.title << endl;
        cout << "Author: " << newBook.author << endl;
        cout << "Genre: " << newBook.genre << endl;
        cout << "Price: $" << fixed << setprecision(2) << newBook.price << endl;
        cout << "Stock: " << newBook.stock << endl;
        cout << "Added by: " << currentUser << endl;
        cout << string(35, '=') << endl;
    }

    // ADMIN ONLY: Update book
    void updateBook() {
        if (!isAdmin()) {
            cout << "\nACCESS DENIED: Only administrators can update books." << endl;
            return;
        }

        if (books.empty()) {
            cout << "\nNo books available to update." << endl;
            return;
        }

        viewAllBooks();
        int bookId = getValidIntInput("\nEnter Book ID to update: ");

        auto it = find_if(books.begin(), books.end(),
                         [bookId](const Book& book) { return book.id == bookId; });

        if (it != books.end()) {
            clearScreen();
            cout << "\n=== UPDATE BOOK ===" << endl;
            cout << "Current details:" << endl;
            cout << string(35, '-') << endl;
            cout << "Title: " << it->title << endl;
            cout << "Author: " << it->author << endl;
            cout << "Genre: " << it->genre << endl;
            cout << "Price: $" << fixed << setprecision(2) << it->price << endl;
            cout << "Stock: " << it->stock << endl;
            cout << string(35, '-') << endl;
            cout << "\nEnter new details (press Enter to keep current value):" << endl;

            string input;
            cout << "New title: ";
            getline(cin, input);
            if (!input.empty()) it->title = input;

            cout << "New author: ";
            getline(cin, input);
            if (!input.empty()) it->author = input;

            cout << "New genre: ";
            getline(cin, input);
            if (!input.empty()) it->genre = input;

            cout << "New price (current: $" << it->price << "): ";
            getline(cin, input);
            if (!input.empty()) {
                try {
                    double newPrice = stod(input);
                    if (newPrice > 0) it->price = newPrice;
                    else cout << "Invalid price. Keeping current price." << endl;
                } catch (...) {
                    cout << "Invalid price format. Keeping current price." << endl;
                }
            }

            cout << "New stock (current: " << it->stock << "): ";
            getline(cin, input);
            if (!input.empty()) {
                try {
                    int newStock = stoi(input);
                    if (newStock >= 0) it->stock = newStock;
                    else cout << "Invalid stock. Keeping current stock." << endl;
                } catch (...) {
                    cout << "Invalid stock format. Keeping current stock." << endl;
                }
            }

            saveBooksToFile();
            cout << "\nBook updated successfully!" << endl;
            cout << "Updated by: " << currentUser << endl;
        } else {
            cout << "\nBook with ID " << bookId << " not found." << endl;
        }
    }

    // ADMIN ONLY: Delete book
    void deleteBook() {
        if (!isAdmin()) {
            cout << "\nACCESS DENIED: Only administrators can delete books." << endl;
            return;
        }

        if (books.empty()) {
            cout << "\nNo books available to delete." << endl;
            return;
        }

        viewAllBooks();
        int bookId = getValidIntInput("\nEnter Book ID to delete: ");

        auto it = find_if(books.begin(), books.end(),
                         [bookId](const Book& book) { return book.id == bookId; });

        if (it != books.end()) {
            clearScreen();
            cout << "\n=== DELETE BOOK ===" << endl;
            cout << "WARNING: This action cannot be undone!" << endl;
            cout << string(35, '-') << endl;
            cout << "ID: " << it->id << endl;
            cout << "Title: " << it->title << endl;
            cout << "Author: " << it->author << endl;
            cout << "Genre: " << it->genre << endl;
            cout << "Price: $" << fixed << setprecision(2) << it->price << endl;
            cout << "Stock: " << it->stock << endl;
            cout << string(35, '-') << endl;

            char confirm;
            cout << "\nAre you sure you want to delete this book? (y/n): ";
            cin >> confirm;
            clearInputBuffer();

            if (confirm == 'y' || confirm == 'Y') {
                string bookTitle = it->title;
                books.erase(it);
                saveBooksToFile();
                cout << "\nBook '" << bookTitle << "' deleted successfully!" << endl;
                cout << "Deleted by: " << currentUser << endl;
            } else {
                cout << "\nDeletion cancelled." << endl;
            }
        } else {
            cout << "\nBook with ID " << bookId << " not found." << endl;
        }
    }

    // sales processing
    void processSale() {
        if (books.empty()) {
            cout << "\nNo books available for sale." << endl;
            return;
        }

        viewAllBooks();
        int bookId = getValidIntInput("\nEnter Book ID to sell: ");

        auto bookIt = find_if(books.begin(), books.end(),
                             [bookId](const Book& book) { return book.id == bookId; });

        if (bookIt != books.end()) {
            if (bookIt->stock <= 0) {
                cout << "\nSorry, '" << bookIt->title << "' is out of stock." << endl;
                return;
            }

            // process to sale
            clearScreen();
            cout << "\n=== PROCESS SALE ===" << endl;
            cout << string(35, '=') << endl;
            cout << "Book: " << bookIt->title << endl;
            cout << "Author: " << bookIt->author << endl;
            cout << "Price: $" << fixed << setprecision(2) << bookIt->price << endl;
            cout << "Available Stock: " << bookIt->stock << endl;
            cout << string(35, '-') << endl;

            int quantity = getValidIntInput("Enter quantity to sell: ");

            if (quantity > bookIt->stock) {
                cout << "\nInsufficient stock! Available: " << bookIt->stock << endl;
                return;
            }

            double totalPrice = quantity * bookIt->price;

            //sales confirmation
            clearScreen();
            cout << "\n=== SALES CONFIRMATION ===" << endl;
            cout << "Book: " << bookIt->title << endl;
            cout << "Quantity: " << quantity << endl;
            cout << "Unit Price: $" << fixed << setprecision(2) << bookIt->price << endl;
            cout << "Total Price: $" << fixed << setprecision(2) << totalPrice << endl;
            cout << "Sold by: " << currentUser << endl;

            char confirm;
            cout << "\nConfirm sale? (y/n): ";
            cin >> confirm;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            if (confirm == 'y' || confirm == 'Y') {

                // Create sale record
                Sale newSale(nextSaleId++, bookIt->id, bookIt->title, quantity,
                           bookIt->price, totalPrice, getCurrentDate(), currentUser);
                sales.push_back(newSale);

                // Update book stock
                bookIt->stock -= quantity;

                // Save data
                saveBooksToFile();
                saveSalesToFile();

                //sales receipt
                clearScreen();
                cout << "\n=== SALES RECEIPT ===" << endl;
                cout << "Sale ID: " << newSale.saleId << endl;
                cout << "Book: " << newSale.bookTitle << endl;
                cout << "Quantity Sold: " << newSale.quantity << endl;
                cout << "Total Amount: $" << fixed << setprecision(2) << newSale.totalPrice << endl;
                cout << "Remaining Stock: " << bookIt->stock << endl;
                cout << "Sale Date: " << newSale.date << endl;
                cout << "Processed by: " << newSale.soldBy << endl;
                cout << string(35, '=') << endl;
            } else {
                cout << "\nSale cancelled." << endl;
            }
        } else {
            cout << "\nBook with ID " << bookId << " not found." << endl;
        }
    }
     
   // View sales history 
    void viewSales() {
    cout << "\n=== SALES HISTORY ===" << endl;
    cout << string(120, '=') << endl;
    cout << left << setw(8) << "Sale ID" 
         << setw(8) << "Book ID" 
         << setw(25) << "Book Title"
         << setw(10) << "Quantity" 
         << setw(12) << "Unit Price" 
         << setw(12) << "Total Price"
         << setw(20) << "Date" 
         << setw(15) << "Sold By" << endl;
    cout << string(120, '-') << endl;

    if (sales.empty()) {
        cout << "No sales records found." << endl;
    } else {
        double totalRevenue = 0.0;
        int recordsShown = 0;
        
        for (const auto& sale : sales) {
            // If not admin, only show sales by current user
            if (!isAdmin() && sale.soldBy != currentUser) continue;
            
            cout << left << setw(8) << sale.saleId 
                 << setw(8) << sale.bookId
                 << setw(25) << sale.bookTitle.substr(0, 23) 
                 << setw(10) << sale.quantity
                 << setw(12) << fixed << setprecision(2) << sale.unitPrice
                 << setw(12) << fixed << setprecision(2) << sale.totalPrice
                 << setw(20) << sale.date.substr(0, 18)
                 << setw(15) << sale.soldBy << endl;
            
            totalRevenue += sale.totalPrice;
            recordsShown++;
        }
        cout << string(120, '=') << endl;
        cout << "Records shown: " << recordsShown << endl;
        cout << "Total Revenue: $" << fixed << setprecision(2) << totalRevenue << endl;
        cout << string(120, '=') << endl;
    }
}

    // View top selling books 
    void viewTopSellingBooks() {
        clearScreen();
        cout << "\n=== TOP SELLING BOOKS ===" << endl;
        cout << string(50, '=') << endl;

        if (sales.empty()) {
            cout << "No sales data available to determine top selling books." << endl;
            return;
        }

        map<string, int> booksSoldCount;
        for (const auto& sale : sales) {
            booksSoldCount[sale.bookTitle] += sale.quantity;
        }

        vector<pair<string, int>> sortedBooks(booksSoldCount.begin(), booksSoldCount.end());
        sort(sortedBooks.begin(), sortedBooks.end(),
             [](const pair<string, int>& a, const pair<string, int>& b) {
                 return a.second > b.second;
             });

        int count = 0;
        for (const auto& book : sortedBooks) {
            if (count >= 5) break; // Show top 5
            cout << (count + 1) << ". " << book.first << " (" << book.second << " sold)" << endl;
            count++;
        }
        cout << string(50, '=') << endl;
    }


    // ADMIN ONLY: Generate sales report   
    void generateSalesReport() {
        if (!isAdmin()) {
            cout << "\nACCESS DENIED: Only administrators can generate reports." << endl;
            return;
        }

        // sales report
        cout << "\n=== SALES REPORT ===" << endl;
        cout << string(50, '=') << endl;
        cout << "Generated on: " << getCurrentDate() << endl;
        cout << "Generated by: " << currentUser << endl;
        cout << string(50, '-') << endl;

        if (sales.empty()) {
            cout << "No sales data available." << endl;
            return;
        }

        // Calculate statistics
        double totalRevenue = 0.0;
        int totalBooksSold = 0;
        map<string, int> booksSoldCount;
        map<string, double> userSales;

        for (const auto& sale : sales) {
            totalRevenue += sale.totalPrice;
            totalBooksSold += sale.quantity;
            booksSoldCount[sale.bookTitle] += sale.quantity;
            userSales[sale.soldBy] += sale.totalPrice;
        }

        cout << "SUMMARY:" << endl;
        cout << "Total Sales: " << sales.size() << endl;
        cout << "Total Books Sold: " << totalBooksSold << endl;
        cout << "Total Revenue: $" << fixed << setprecision(2) << totalRevenue << endl;
        cout << "Average Sale Amount: $" << fixed << setprecision(2) << (sales.empty() ? 0.0 : totalRevenue / sales.size()) << endl;

        // Sales by user
        cout << "\nSALES BY USER:" << endl;
        cout << string(50, '=') << endl;
        for (const auto& user : userSales) {
            cout << user.first << ": $" << fixed << setprecision(2) << user.second << endl;
        }

        cout << string(50, '=') << endl;
    }

    // ADMIN ONLY: User management

    void manageUsers() {
        if (!isAdmin()) {
            cout << "\nACCESS DENIED: Only administrators can manage users." << endl;
            return;
        }

        while (true) {
        	clearScreen();
            cout << "\n=== USER MANAGEMENT ===" << endl;
            cout << "1. View All Users" << endl;
            cout << "2. Create Admin User" << endl;
            cout << "3. Delete User" << endl;
            cout << "4. Reset User Password" << endl;
            cout << "5. Back to Main Menu" << endl;
            cout << "Enter your choice (1-5): ";

            int choice;
            if (!(cin >> choice)) {
                cout << "Invalid input." << endl;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); 

            switch (choice) {
                case 1:
                	clearScreen();
                    viewAllUsers();
                    break;
                case 2:
                	clearScreen();
                    createAdminUser();
                    break;
                case 3:
                    deleteUser();
                    break;
                case 4:
                    resetUserPassword();
                    break;
                case 5:
                    return;
                default:
                    cout << "Invalid choice. Please select 1-5." << endl;
            }
            pauseScreen();
        }
    }

    // view all users
    void viewAllUsers() {
        clearScreen();
        cout << "\n=== ALL USERS ===" << endl;
        cout << string(80, '=') << endl;
        cout << left << setw(15) << "Username" << setw(25) << "Full Name" << setw(20) << "Email"
             << setw(10) << "Type" << setw(15) << "Reg. Date" << endl;
        cout << string(80, '-') << endl;

        for (const auto& user : users) {
            cout << left << setw(15) << user.username << setw(25) << user.fullName.substr(0, 23)
                 << setw(20) << user.email.substr(0, 18) << setw(10) << user.userType
                 << setw(15) << user.registrationDate.substr(0, 13) << endl;
        }
        cout << string(80, '=') << endl;
        cout << "Total Users: " << users.size() << endl;
    }

    // create admin
    void createAdminUser() {
        cout << "\n=== CREATE ADMIN USER ===" << endl;
        User newUser;
        cout << "Enter username: ";
        getline(cin, newUser.username);


    // Check if username exists
        for (const auto& user : users) {
            if (user.username == newUser.username) {
                cout << "Username already exists!" << endl;
                return;
            }
        }

        cout << "Enter password: ";
        getline(cin, newUser.password);

        cout << "Enter full name: ";
        getline(cin, newUser.fullName);
        cout << "Enter email: ";
        getline(cin, newUser.email);
        newUser.userType = "admin";
        newUser.registrationDate = getCurrentDate();
        users.push_back(newUser);
        saveUsersToFile();

        cout << "Admin user created successfully!" << endl;
    }

    // delete user
    void deleteUser() {
        if (users.size() <= 1) {
            cout << "Cannot delete user. At least one user must remain." << endl;
            return;
        }
        viewAllUsers();
        string username;
        cout << "Enter username to delete: ";
        cin >> username;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (username == currentUser) {
            cout << "Cannot delete currently logged in user!" << endl;
            return;
        }

        auto it = find_if(users.begin(), users.end(),
                         [&username](const User& user) { return user.username == username; });

        if (it != users.end()) {
            cout << "Are you sure you want to delete user '" << username << "'? (y/n): ";
            char confirm;
            cin >> confirm;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            if (confirm == 'y' || confirm == 'Y') {
                users.erase(it);
                saveUsersToFile();
                cout << "User deleted successfully!" << endl;
            } else {
                cout << "Deletion cancelled." << endl;
            }
        } else {
            cout << "User not found!" << endl;
        }
    }

    // reset password
    void resetUserPassword() {
        viewAllUsers();
        string username;
        cout << "Enter username to reset password: ";
        cin >> username;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        auto it = find_if(users.begin(), users.end(),
                         [&username](const User& user) { return user.username == username; });

        if (it != users.end()) {
            string newPassword;
            string confirmPassword;
            cout << "Enter new password: ";
            cin >> newPassword;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            if (newPassword.length() < 6) {
                cout << "Password must be at least 6 characters long!" << endl;
                return;
            }

            cout << "Confirm new password: ";
            cin >> confirmPassword;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            if (newPassword == confirmPassword) {
                it->password = newPassword;
                saveUsersToFile();
                cout << "Password reset successfully!" << endl;
            } else {
                cout << "Passwords do not match!" << endl;
            }
        } else {
            cout << "User not found!" << endl;
        }
    }
    // Company information
     void viewCompanyInfo() {
    cout << string(50, '=') << endl;
    cout << "       GENIUS BOOKS STORE       " << endl;
    cout << string(50, '=') << endl;
    cout << " Founded: 2015 " << endl;
    cout << " Founder: Muhammathu Nowshad Hiyaul Fiqri " << endl;
    cout << " Locations: 42/2,Thaikka Mosque Road,Sammanthurai " << endl;
    cout << " Contact: +94 76 163 0191 " << endl;
    cout << " Email: info@geniusbooks.com " << endl;
    cout << string(50, '=') << endl;
}
    // Main menu system
    void displayMainMenu() {
    	clearScreen();
        cout << "\n" << string(60, '=') << endl;
        cout << "           GENIUS BOOKS MANAGEMENT SYSTEM" << endl;
        cout << string(60, '=') << endl;
        cout << "Welcome, " << currentUser << " (" << currentUserType << ")" << endl;
        cout << "Current Date&Time: " << getCurrentDate() << endl;
        cout << string(60, '-') << endl;

        if (isAdmin()) {

            cout << "BOOK OPERATIONS:" << endl;
            cout << "1. View All Books" << endl;
            cout << "2. Search Books" << endl;
            cout << "3. Add New Book" << endl;
            cout << "4. Update Book" << endl;
            cout << "5. Delete Book" << endl;
            cout << "\nSALES OPERATIONS:" << endl;
            cout << "6. Process Sale" << endl;
            cout << "7. Top Selling Books" << endl;
			cout << "\nADMIN OPERATIONS:" << endl; 
            cout << "8. Manage Users" << endl; 
            cout << "\nREPORTS & HISTORY:" << endl;
            cout << "9. View Sales History" << endl; 
            cout << "10. Generate Sales Report" << endl; 
            cout << "\nSYSTEM:" << endl;
            cout << "11. Change Password" << endl; 
            cout << "12. Logout" << endl; 
            cout << "13. Exit System" << endl; 
            cout << string(60, '=') << endl;
            cout << "Enter your choice: ";
        }
		else {

            cout << "1. View All Books" << endl;
            cout << "2. Search Books" << endl;
            cout << "3. Process Sale" << endl;
            cout << "4. View Sales History" << endl;
            cout << "5. View Top Selling Books" << endl; 
            cout << "6. View Company Details" << endl;
            cout << "7. Logout" << endl;
            cout << "8. Exit" << endl; 

        cout << string(60, '=') << endl;
        cout << "Enter your choice: ";
        }
}
    void changePassword() {
        cout << "\n=== CHANGE PASSWORD ===" << endl;
        string currentPassword, newPassword, confirmPassword;

        cout << "Enter current password: ";
        cin >> currentPassword;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        // Find current user

        auto it = find_if(users.begin(), users.end(),
                         [this](const User& user) { return user.username == currentUser; });

        if (it != users.end() && it->password == currentPassword) {
            cout << "Enter new password: ";
            cin >> newPassword;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            if (newPassword.length() < 6) {
                cout << "Password must be at least 6 characters long!" << endl;
                return;
            }

            cout << "Confirm new password: ";
            cin >> confirmPassword;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            if (newPassword == confirmPassword) {
                it->password = newPassword;
                saveUsersToFile();
                cout << "Password changed successfully!" << endl;
            } else {
                cout << "Passwords do not match!" << endl;
            }
        } else {
            cout << "Current password is incorrect!" << endl;
        }
    }
    // Main program loop
    void run() {
        while (true) {
            if (isFirstRunFlag) {
                cout << "\n" << string(60, '=') << endl;
                cout << "        WELCOME TO GENIUS BOOKS MANAGEMENT SYSTEM" << endl;
                cout << endl;
                cout << "  \"From chaos to clarity, your ultimate book solution\"      " << endl;
                cout << string(60, '=') << endl;
                isFirstRunFlag = false; 
            } else {
                clearScreen(); 
            }

            if (!authenticateUser()) {
                break; 
            }

            while (isLoggedIn) {
                displayMainMenu();

                int choice;
                if (!(cin >> choice)) {
                    cout << "Invalid input. Please enter a number." << endl;
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    pauseScreen();
                    continue;
                }
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                if (isAdmin()) {
                    switch (choice) {
                        case 1:
                            clearScreen();
                            viewAllBooks();
                            pauseScreen();
                            break;
                        case 2:
                            clearScreen();
                            searchBooks();
                            pauseScreen();
                            break;
                        case 3:
                            clearScreen();
                            addBook();
                            pauseScreen();
                            break;
                        case 4:
                            clearScreen();
                            updateBook();
                            pauseScreen();
                            break;
                        case 5:
                            clearScreen();
                            deleteBook();
                            pauseScreen();
                            break;
                        case 6:
                            clearScreen();
                            processSale();
                            pauseScreen();
                            break;
                        case 7:
                            clearScreen();
                            viewTopSellingBooks();
                            pauseScreen();
                            break;
                        case 8: 
                            clearScreen();
                            manageUsers();
                            pauseScreen();
                            break;
                        case 9: 
                            clearScreen();
                            viewSales();
                            pauseScreen();
                            break;
                        case 10: 
                            clearScreen();
                            generateSalesReport();
                            pauseScreen();
                            break;
                        case 11: 
                            clearScreen();
                            changePassword();
                            pauseScreen();
                            break;
                        case 12: 
                            clearScreen();
                            logout();
                            break; 
                        case 13: 
                            clearScreen();
                            cout << "\nThank you for using Genius Books System!" << endl;
                            cout << "System shutting down..." << endl;
                            return; 
                        default:
                            cout << "Invalid choice. Please try again." << endl;
                            pauseScreen();
                            break;
                    }
                } else { // Customer user
                    switch (choice) {
                        case 1:
                            clearScreen();
                            viewAllBooks();
                            pauseScreen();
                            break;
                        case 2:
                            clearScreen();
                            searchBooks();
                            pauseScreen();
                            break;
                        case 3:
                            clearScreen();
                            processSale();
                            pauseScreen();
                            break;
                        case 4:
                            clearScreen();
                            viewSales();
                            pauseScreen();
                            break;
                        case 5: 
                            clearScreen();
                            viewTopSellingBooks();
                            pauseScreen();
                            break;
                        case 6: 
                            clearScreen();
                            viewCompanyInfo();
                            pauseScreen();
                            break;
                        case 7:
                            clearScreen();
                            logout(); 
                            break; 
                        case 8: 
                            clearScreen();
                            cout << "\nThank you for using Genius Books System!" << endl;
                            cout << "System shutting down..." << endl;
                            return; 
                        default:
                            cout << "Invalid choice. Please try again." << endl;
                            pauseScreen();
                            break;
                    }
                }
            }
        }
    }
};


// Main function
int main() {
    try {
        GeniusBooksSystem system;
        system.run();
    } catch (const exception& e) {
        cout << "System Error: " << e.what() << endl;
        cout << "Please contact administrator." << endl;
    }

    return 0;
}