#include <iostream>
#include <string>
using namespace std;

string category[5] = {"Computer Science", "Literature", "Biological Sciences",
                      "Mathematics", "Human Psychology"};

// All books in one array: 10 books of each category, in order
string books[100] = {
    "Introduction to Computer Science", "Programming in C++",
    "Object-Oriented Programming (OOP)", "Data Structures and Algorithms",
    "Database Management Systems (DBMS)", "Computer Networks", "Operating Systems",
    "Software Engineering", "Artificial Intelligence", "Web Development and Design",

    "Aangan ---by Khadija Mastoor", "Raja Gidh ---by Bano Qudsia",
    "Peer-e-Kamil ---by Umera Ahmed", "Khuda Ki Basti ---by Shaukat Siddiqui",
    "Zavia ---by Ashfaq Ahmed", "Pride and Prejudice ---by Jane Austen",
    "The Alchemist ---by Paulo Coelho", "The Great Gatsby ---by F. Scott Fitzgerald",
    "To Kill a Mockingbird ---by Harper Lee",
    "The Old Man and the Sea ---by Ernest Hemingway",

    "Campbell Biology ---by Neil", "Biology ---by Raven & Johnson",
    "Molecular Biology of the Cell ---by Bruce Alberts",
    "The Selfish Gene ---by Richard Dawkins",
    "The Origin of Species ---by Charles Darwin",
    "Human Physiology ---by Lauralee Sherwood",
    "Genetics: A Conceptual Approach ---by Benjamin",
    "Microbiology ---by Gerard J. Tortora", "Principles of Biochemistry ---by Lehninger",
    "The Double Helix ---by James D. Watson",

    "Engineering Mathematics ---by K.A. Stroud",
    "Higher Engineering Mathematics ---by B.S. Grewal", "Calculus ---by James Stewart",
    "Introduction to Linear Algebra ---by Gilbert Strang",
    "Discrete Mathematics and Its Applications ---by Kenneth H. Rosen",
    "College Algebra ---by Michael Sullivan",
    "Elementary Number Theory ---by David M. Burton",
    "Probability and Statistics ---by Morris H. DeGroot",
    "Mathematical Methods for Physics and Engineering ---by Riley, Hobson & Bence",
    "The Joy of x ---by Steven Strogatz",

    "Thinking, Fast and Slow ---by Daniel Kahneman",
    "The Psychology of Money ---by Morgan Housel",
    "Man's Search for Meaning ---by Viktor E. Frankl",
    "Influence: The Psychology of Persuasion ---by Robert B. Cialdini",
    "The Power of Habit ---by Charles Duhigg", "Emotional Intelligence ---by Daniel Goleman",
    "The Interpretation of Dreams ---by Sigmund Freud",
    "The Laws of Human Nature ---by Robert Greene",
    "Predictably Irrational ---by Dan Ariely",
    "How to Win Friends and Influence People ---by Dale Carnegie"
};
int bookCategory[100];     // 0 to 4
int issued[100];           // issue code, 0 = available
int nextCode = 1001;
int issueDay[100];         // date of issue, stored as a day number
int bookCount = 50;

// Accounts: 0-19 are admins, 20-39 are users
string names[40], passwords[40];
int accounts[2] = {0, 0};

int input(string message) {
    int n;
    cout << message;
    cin >> n;
    return n;
}

string inputText(string message) {
    string text;
    cout << message;
    cin >> text;
    return text;
}

// Asks for a date and turns it into a day number, so dates can be subtracted
int inputDate(string message) {
    int monthDays[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    while (true) {
        cout << message << " (day month year, e.g. 13 12 2026): ";
        int d, m, y;
        cin >> d >> m >> y;
        if (y % 4 == 0) monthDays[1] = 29;     // leap year
        else monthDays[1] = 28;
        if (m >= 1 && m <= 12 && d >= 1 && d <= monthDays[m - 1]) {
            int total = y * 365 + (y - 1) / 4 + d;
            for (int i = 0; i < m - 1; i++)
                total += monthDays[i];
            return total;
        }
        cout << "Invalid date, try again.\n";
    }
}

// ---------- Book functions ----------
int  viewBooks() {
    for (int c = 0; c < 5; c++) {
        cout << "\n----- " << category[c] << " -----\n";
        for (int i = 0; i < bookCount; i++)
            if (bookCategory[i] == c) {
                cout << i + 1 << ". " << books[i];
                if (issued[i] != 0) cout << "  [Issued]";
                cout << endl;
            }
    }
}

int addBook() {
    if (bookCount == 100) { cout << "Library is full!\n"; 
	return 0; }
    for (int c = 0; c < 5; c++)
        cout << c + 1 << ". " << category[c] << endl;
    int c = input("Select category: ") - 1;
    if (c < 0 || c > 4) { cout << "Invalid category!\n"; return 0; }
    books[bookCount] = inputText("Book name (use _ for space): ");
    bookCategory[bookCount] = c;
    issued[bookCount] = 0;
    bookCount++;
    cout << "Book added!\n";
}

int removeBook() {
    viewBooks();
    int n = input("Book number to remove: ") - 1;
    if (n < 0 || n >= bookCount || issued[n] != 0) {
        cout << "Cannot remove this book!\n";
        return 0;
    }
    for (int i = n; i < bookCount - 1; i++) {
        books[i] = books[i + 1];
        bookCategory[i] = bookCategory[i + 1];
        issued[i] = issued[i + 1];
        issueDay[i] = issueDay[i + 1];
    }
    bookCount--;
    cout << "Book removed!\n";
}

// Rs. 100 per book, 10% discount on more than 5 books
int issueBooks() {
    viewBooks();
    int available = 0;
    for (int i = 0; i < bookCount; i++)
        if (issued[i] == 0) available++;

    int count = input("\nHow many books do you want to issue? ");
    if (count < 1 || count > available) {
        cout << "Enter a number from 1 to " << available << "\n";
        return 0;
    }
    int date = inputDate("Date of issue");
    for (int i = 1; i <= count; i++) {
        cout << "Book " << i << " of " << count << ". ";
        int n = input("Enter book number: ") - 1;
        if (n >= 0 && n < bookCount && issued[n] == 0) {
            issued[n] = nextCode;
            issueDay[n] = date;
            cout << "Book issued!\n";
        } else {
            cout << "Not available, try again.\n";
            i--;            // ask for this book again
        }
    }
    cout << "\nYour return code is " << nextCode << "  (keep it safe)\n"
         << "Return within 5 days, late fine is Rs. 30 per day.\n"
         << "You will get your bill on return.\n";
    nextCode++;
}

// One code returns all books issued together and prints the bill
int returnBooks() {
    int code = input("Enter your return code: ");
    int found = 0, start = 0;
    for (int i = 0; i < bookCount; i++)
        if (code != 0 && issued[i] == code) {
            start = issueDay[i];
            found++;
        }
    if (found == 0) { cout << "Invalid code!\n"; return 0; }

    int end = inputDate("Date of return");
    while (end < start) {
        cout << "Return date cannot be before issue date.\n";
        end = inputDate("Date of return");
    }

    cout << "\n========== BILL ==========\n";
    for (int i = 0; i < bookCount; i++)
        if (issued[i] == code) {
            cout << books[i] << "  Rs.100\n";
            issued[i] = 0;
        }
    int days = end - start;
    int total = found * 100, discount = 0, fine = 0;
    if (found > 5) discount = total * 10 / 100;
    if (days > 5) fine = (days - 5) * 30;
    cout << "--------------------------\n"
         << "Books: " << found << "   Days kept: " << days
         << "\nBook charges: Rs." << total
         << "\nDiscount:     Rs." << discount
         << "\nLate fine:    Rs." << fine
         << "\nTOTAL PAYABLE: Rs." << total - discount + fine
         << "\nBooks returned successfully!\n";
}

// ---------- Panels ----------
int adminPanel() {
    int choice = 0;
    while (choice != 4) {
        choice = input("\n== ADMIN PANEL ==\n1.Add  2.Remove  3.View  4.Logout\nChoice: ");
        if (choice == 1) addBook();
        else if (choice == 2) removeBook();
        else if (choice == 3) viewBooks();
        else if (choice != 4) cout << "Invalid choice!\n";
    }
}

int userPanel() {
    int choice = 0;
    while (choice != 4) {
        choice = input("\n== USER PANEL ==\n1.View  2.Issue  3.Return  4.Logout\nChoice: ");
        if (choice == 1) viewBooks();
        else if (choice == 2) issueBooks();
        else if (choice == 3) returnBooks();
        else if (choice != 4) cout << "Invalid choice!\n";
    }
}

// ---------- Signup and Login (role 0 = admin, 1 = user) ----------
int accountMenu(int role) {
    int start = role * 20;     // where this role's accounts begin
    int choice = 0;
    while (choice != 3) {
        choice = input("\n1.Sign Up  2.Login  3.Back\nChoice: ");
        if (choice == 1) {
            if (accounts[role] == 20) cout << "Account limit reached!\n";
            else {
                names[start + accounts[role]] = inputText("Username: ");
                passwords[start + accounts[role]] = inputText("Password: ");
                accounts[role]++;
                cout << "Account created!\n";
            }
        } else if (choice == 2) {
            string name = inputText("Username: ");
            string pass = inputText("Password: ");
            bool ok = false;
            for (int i = start; i < start + accounts[role]; i++)
                if (names[i] == name && passwords[i] == pass) ok = true;
            if (!ok) cout << "Wrong username or password!\n";
            else if (role == 0) adminPanel();
            else userPanel();
        } else if (choice != 3) cout << "Invalid choice!\n";
    }
}

int main() {
    for (int i = 0; i < 50; i++)
        bookCategory[i] = i / 10;   // first 10 are category 0, next 10 are 1, ...

    int choice = 0;
    while (choice != 3) {
        cout << "\n==============================================\n"
             << "      RIPHAH INTERNATIONAL UNIVERSITY\n"
             << "          LIBRARY MANAGEMENT SYSTEM\n"
             << "==============================================\n";
        choice = input("1.Admin  2.User  3.Exit\nChoice: ");
        if (choice == 1) accountMenu(0);
        else if (choice == 2) accountMenu(1);
        else if (choice != 3) cout << "Invalid choice!\n";
    }
    cout << "Thank you for using the Library Management System!\n";
    return 0;
}
