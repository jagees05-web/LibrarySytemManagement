#include <iostream>
#include <string>

#include <mysql_driver.h>
#include <mysql_connection.h>

#include <cppconn/prepared_statement.h>
#include <cppconn/resultset.h>
#include <cppconn/statement.h>
#include <cppconn/exception.h>

using namespace std;

// from connectdb.cpp
sql::Connection* connectDB();


// ======================
// Return Book
// ======================
void returnBook()
{
    sql::Connection* con = connectDB();
    if (con == nullptr) return;

    int borrowID;
    int memberID;
    int bookID;
    string returnDate;

    cout << "Borrow ID: ";
    cin >> borrowID;

    cout << "Member ID: ";
    cin >> memberID;

    cout << "Book ID: ";
    cin >> bookID;

    cin.ignore();

    cout << "Return Date (YYYY-MM-DD): ";
    getline(cin, returnDate);

    try
    {
        sql::PreparedStatement* pstmt =
            con->prepareStatement(
                "INSERT INTO ReturnBook "
                "(borrow_id, member_id, book_id, return_date) "
                "VALUES (?, ?, ?, ?)"
            );

        pstmt->setInt(1, borrowID);
        pstmt->setInt(2, memberID);
        pstmt->setInt(3, bookID);
        pstmt->setString(4, returnDate);

        pstmt->execute();

        cout << "\nBook Returned Successfully!\n";

        delete pstmt;
    }
    catch (sql::SQLException& e)
    {
        cout << "Return Error: "
            << e.what()
            << endl;
    }

    delete con;
}


// ======================
// View Returned Books
// ======================
void viewReturnedBooks()
{
    sql::Connection* con = connectDB();
    if (con == nullptr) return;

    try
    {
        sql::Statement* stmt =
            con->createStatement();

        sql::ResultSet* res =
            stmt->executeQuery(
                "SELECT * FROM ReturnBook"
            );

        cout << "\n===== RETURNED BOOKS =====\n";

        while (res->next())
        {
            cout
                << "\nReturn ID : "
                << res->getInt("return_id")

                << "\nBorrow ID : "
                << res->getInt("borrow_id")

                << "\nMember ID : "
                << res->getInt("member_id")

                << "\nBook ID   : "
                << res->getInt("book_id")

                << "\nReturn Date : "
                << res->getString("return_date")

                << "\n------------------------\n";
        }

        delete res;
        delete stmt;
    }
    catch (sql::SQLException& e)
    {
        cout << "View Error: "
            << e.what()
            << endl;
    }

    delete con;
}


// ======================
// Return Menu
// ======================
void returnMenu()
{
    int choice;

    do
    {
        cout << "\n===== RETURN MANAGEMENT =====\n";

        cout << "1. Return Book\n";
        cout << "2. View Returned Books\n";
        cout << "0. Back\n";

        cout << "Choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            returnBook();
            break;

        case 2:
            viewReturnedBooks();
            break;
        }

    } while (choice != 0);
}
