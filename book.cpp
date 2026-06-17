#include <iostream>
#include <string>

#include <mysql_driver.h>
#include <mysql_connection.h>

#include <cppconn/prepared_statement.h>
#include <cppconn/resultset.h>
#include <cppconn/statement.h>
#include <cppconn/exception.h>

using namespace std;

// Function from connectdb.cpp
sql::Connection* connectDB();


// ======================
// Add Book
// ======================
void addBook()
{
    sql::Connection* con = connectDB();

    if (con == nullptr)
        return;

    string title;
    string author;
    int categoryID;

    cin.ignore();

    cout << "Book Title: ";
    getline(cin, title);

    cout << "Author: ";
    getline(cin, author);

    cout << "Category ID: ";
    cin >> categoryID;

    try
    {
        sql::PreparedStatement* pstmt =
            con->prepareStatement(
                "INSERT INTO Books(title, author, category_id) "
                "VALUES(?,?,?)"
            );

        pstmt->setString(1, title);
        pstmt->setString(2, author);
        pstmt->setInt(3, categoryID);

        pstmt->execute();

        cout << "\nBook Added Successfully!\n";

        delete pstmt;
    }
    catch (sql::SQLException& e)
    {
        cout << e.what() << endl;
    }

    delete con;
}


// ======================
// View Books
// ======================
void viewBooks()
{
    sql::Connection* con = connectDB();

    if (con == nullptr)
        return;

    try
    {
        sql::Statement* stmt =
            con->createStatement();

        sql::ResultSet* res =
            stmt->executeQuery(
                "SELECT * FROM Books"
            );

        cout << "\n========== BOOK LIST ==========\n";

        while (res->next())
        {
            cout
                << "\nBook ID     : "
                << res->getInt("book_id")

                << "\nTitle       : "
                << res->getString("title")

                << "\nAuthor      : "
                << res->getString("author")

                << "\nCategory ID : "
                << res->getInt("category_id")

                << "\n------------------------------\n";
        }

        delete res;
        delete stmt;
    }
    catch (sql::SQLException& e)
    {
        cout << e.what() << endl;
    }

    delete con;
}


// ======================
// Search Book
// ======================
void searchBook()
{
    sql::Connection* con = connectDB();

    if (con == nullptr)
        return;

    int id;

    cout << "Enter Book ID: ";
    cin >> id;

    try
    {
        sql::PreparedStatement* pstmt =
            con->prepareStatement(
                "SELECT * FROM Books "
                "WHERE book_id=?"
            );

        pstmt->setInt(1, id);

        sql::ResultSet* res =
            pstmt->executeQuery();

        if (res->next())
        {
            cout << "\nBook Found\n";

            cout
                << "\nBook ID     : "
                << res->getInt("book_id")

                << "\nTitle       : "
                << res->getString("title")

                << "\nAuthor      : "
                << res->getString("author")

                << "\nCategory ID : "
                << res->getInt("category_id")
                << endl;
        }
        else
        {
            cout << "\nBook Not Found\n";
        }

        delete res;
        delete pstmt;
    }
    catch (sql::SQLException& e)
    {
        cout << e.what() << endl;
    }

    delete con;
}


// ======================
// Update Book
// ======================
void updateBook()
{
    sql::Connection* con = connectDB();

    if (con == nullptr)
        return;

    int id;
    string title;
    string author;
    int categoryID;

    cout << "Book ID: ";
    cin >> id;

    cin.ignore();

    cout << "New Title: ";
    getline(cin, title);

    cout << "New Author: ";
    getline(cin, author);

    cout << "New Category ID: ";
    cin >> categoryID;

    try
    {
        sql::PreparedStatement* pstmt =
            con->prepareStatement(
                "UPDATE Books "
                "SET title=?, author=?, category_id=? "
                "WHERE book_id=?"
            );

        pstmt->setString(1, title);
        pstmt->setString(2, author);
        pstmt->setInt(3, categoryID);
        pstmt->setInt(4, id);

        pstmt->execute();

        cout << "\nBook Updated Successfully!\n";

        delete pstmt;
    }
    catch (sql::SQLException& e)
    {
        cout << e.what() << endl;
    }

    delete con;
}


// ======================
// Delete Book
// ======================
void deleteBook()
{
    sql::Connection* con = connectDB();

    if (con == nullptr)
        return;

    int id;

    cout << "Book ID: ";
    cin >> id;

    try
    {
        sql::PreparedStatement* pstmt =
            con->prepareStatement(
                "DELETE FROM Books "
                "WHERE book_id=?"
            );

        pstmt->setInt(1, id);

        pstmt->execute();

        cout << "\nBook Deleted Successfully!\n";

        delete pstmt;
    }
    catch (sql::SQLException& e)
    {
        cout << e.what() << endl;
    }

    delete con;
}


// ======================
// Book Menu
// ======================
void bookMenu()
{
    int choice;

    do
    {
        cout << "\n===== BOOK MANAGEMENT =====\n";

        cout << "1. Add Book\n";
        cout << "2. View Books\n";
        cout << "3. Search Book\n";
        cout << "4. Update Book\n";
        cout << "5. Delete Book\n";
        cout << "0. Back\n";

        cout << "Choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            addBook();
            break;

        case 2:
            viewBooks();
            break;

        case 3:
            searchBook();
            break;

        case 4:
            updateBook();
            break;

        case 5:
            deleteBook();
            break;
        }

    } while (choice != 0);
}