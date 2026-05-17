#include <iostream>
#include <string>
#include <cctype>

using namespace std;

string hashString(string text) {

    for (size_t i = 0; i < text.length(); i++) {
        text[i] += 3;
    }

    return text;
}

class Exception {

protected:
    string text;
    int line;
    string source;

public:

    Exception(
        string text,
        int line,
        string source
    ) {
        this->text = text;
        this->line = line;
        this->source = source;
    }

    string getText() {
        return text;
    }

    int getLine() {
        return line;
    }

    string getSource() {
        return source;
    }

    virtual void show() {

        cout << "\n========== Exception ==========\n";

        cout << "Text   : " << text << endl;
        cout << "Line   : " << line << endl;
        cout << "Source : " << source << endl;

        cout << "===============================\n";
    }

    virtual ~Exception() {}
};

class DatabaseException : public Exception {

public:

    DatabaseException(
        string text,
        int line,
        string source
    )
        : Exception(text, line, source) {
    }
};

class InvalidArgumentException : public Exception {

public:

    InvalidArgumentException(
        string text,
        int line,
        string source
    )
        : Exception(text, line, source) {
    }
};

class User {

    int id;
    string username;
    string password;
    string name;
    string surname;

public:

    User() {
        id = 0;
    }

    User(
        int id,
        string username,
        string password,
        string name,
        string surname
    ) {
        this->id = id;
        this->username = username;
        this->password = password;
        this->name = name;
        this->surname = surname;
    }

    int getId() const {
        return id;
    }

    string getUsername() const {
        return username;
    }

    string getPassword() const {
        return password;
    }

    string getName() const {
        return name;
    }

    string getSurname() const {
        return surname;
    }

    void show() const {

        cout << "\n========== USER ==========\n";

        cout << "ID       : " << id << endl;
        cout << "Username : " << username << endl;
        cout << "Password : " << password << endl;
        cout << "Name     : " << name << endl;
        cout << "Surname  : " << surname << endl;

        cout << "==========================\n";
    }
};

class Database {

    User** users;
    int user_count;

public:

    Database() {
        users = nullptr;
        user_count = 0;
    }

    ~Database() {

        for (int i = 0; i < user_count; i++) {
            delete users[i];
        }

        delete[] users;
    }

    void addUser(const User& user) {

        User** newUsers = new User * [user_count + 1];

        for (int i = 0; i < user_count; i++) {
            newUsers[i] = users[i];
        }

        newUsers[user_count] = new User(user);

        delete[] users;

        users = newUsers;

        user_count++;
    }

    User& getUserByUsername(string username) {

        for (int i = 0; i < user_count; i++) {

            if (users[i]->getUsername() == username) {
                return *users[i];
            }
        }

        throw DatabaseException(
            "User not found",
            __LINE__,
            __FILE__
        );
    }

    void showUsers() const {

        if (user_count == 0) {
            cout << "\nNo users found!\n";
            return;
        }

        for (int i = 0; i < user_count; i++) {
            users[i]->show();
        }
    }
};

class Registration {

    Database& _database;

public:

    Registration(Database& database)
        : _database(database) {
    }

    bool hasUppercase(string text) {

        for (char c : text) {

            if (isupper(c)) {
                return true;
            }
        }

        return false;
    }

    void signIn(string username, string password) {

        password = hashString(password);

        User& user = _database.getUserByUsername(username);

        if (user.getPassword() != password) {

            throw InvalidArgumentException(
                "Invalid password",
                __LINE__,
                __FILE__
            );
        }

        cout << "\nSuccessfully signed in!\n";
    }

    void signUp(
        string username,
        string password,
        string name,
        string surname
    ) {

        if (username.length() < 6) {

            throw InvalidArgumentException(
                "Username must be at least 6 characters long",
                __LINE__,
                __FILE__
            );
        }

        if (hasUppercase(username)) {

            throw InvalidArgumentException(
                "Username must not contain uppercase letters",
                __LINE__,
                __FILE__
            );
        }

        if (password.length() < 8) {

            throw InvalidArgumentException(
                "Password must be at least 8 characters long",
                __LINE__,
                __FILE__
            );
        }

        if (name.length() < 3) {

            throw InvalidArgumentException(
                "Name must be at least 3 characters long",
                __LINE__,
                __FILE__
            );
        }

        if (surname.length() < 3) {

            throw InvalidArgumentException(
                "Surname must be at least 3 characters long",
                __LINE__,
                __FILE__
            );
        }

        bool exists = false;

        try {

            _database.getUserByUsername(username);

            exists = true;
        }
        catch (DatabaseException&) {

            exists = false;
        }

        if (exists) {

            throw InvalidArgumentException(
                "Username already exists",
                __LINE__,
                __FILE__
            );
        }

        password = hashString(password);

        static int id = 1;

        User user(
            id++,
            username,
            password,
            name,
            surname
        );

        _database.addUser(user);

        cout << "\nSuccessfully signed up!\n";
    }
};

class StartUp {

public:

    static void Start() {

        Database db;

        Registration twitter(db);

        int choice;

        while (true) {

            try {

                cout << "\n1. Sign Up\n";
                cout << "2. Sign In\n";
                cout << "3. Show Users\n";
                cout << "0. Exit\n";

                cout << "\nChoice: ";
                cin >> choice;

                cin.ignore();

                if (choice == 0) {
                    break;
                }

                if (choice == 1) {

                    string username;
                    string password;
                    string name;
                    string surname;

                    cout << "Username: ";
                    getline(cin, username);

                    cout << "Password: ";
                    getline(cin, password);

                    cout << "Name: ";
                    getline(cin, name);

                    cout << "Surname: ";
                    getline(cin, surname);

                    twitter.signUp(
                        username,
                        password,
                        name,
                        surname
                    );
                }

                else if (choice == 2) {

                    string username;
                    string password;

                    cout << "Username: ";
                    getline(cin, username);

                    cout << "Password: ";
                    getline(cin, password);

                    twitter.signIn(
                        username,
                        password
                    );
                }

                else if (choice == 3) {

                    db.showUsers();
                }

                else {

                    cout << "\nInvalid choice!\n";
                }
            }

            catch (Exception& ex) {

                ex.show();
            }
        }
    }
};

int main() {

    StartUp::Start();

    system("pause");

    return 0;
}