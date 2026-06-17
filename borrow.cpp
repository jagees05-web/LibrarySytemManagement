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
// Borrow Book
// ======================
void borrowBook()
{
    sql::Connection* con = connectDB();
    if (con == nullptr) return;

    int memberID;
    int bookID;
    string borrowDate;

    cin.ignore();

    cout << "Member ID: ";
    cin >> memberID;

    cout << "Book ID: ";
    cin >> bookID;

    cin.ignore();

    cout << "Borrow Date (YYYY-MM-DD): ";
    getline(cin, borrowDate);

    try
    {
        sql::PreparedStatement* pstmt =
            con->prepareStatement(
                "INSERT INTO Borrowing(member_id, book_id, borrow_date) "
                "VALUES(?,?,?)"
            );

        pstmt->setInt(1, memberID);
        pstmt->setInt(2, bookID);
        pstmt->setString(3, borrowDate);

        pstmt->execute();

        cout << "\nBook Borrowed Successfully!\n";

        delete pstmt;
    }
    catch (sql::SQLException& e)
    {
        cout << "Borrow Error: " << e.what() << endl;
    }

    delete con;
}


// ======================
// View Borrow History
// ======================
void viewBorrowHistory()
{
    sql::Connection* con = connectDB();
    if (con == nullptr) return;

    try
    {
        sql::Statement* stmt =
            con->createStatement();

        sql::ResultSet* res =
            stmt->executeQuery(
                "SELECT b.borrow_id, "
                "b.member_id, "
                "b.book_id, "
                "b.borrow_date, "
                "r.return_date "
                "FROM Borrowing b "
                "LEFT JOIN ReturnBook r "
                "ON b.borrow_id = r.borrow_id"
            );

        cout << "\n===== BORROW HISTORY =====\n";

        while (res->next())
        {
            cout
                << "\nBorrow ID   : "
                << res->getInt("borrow_id")

                << "\nMember ID   : "
                << res->getInt("member_id")

                << "\nBook ID     : "
                << res->getInt("book_id")

                << "\nBorrow Date : "
                << res->getString("borrow_date");

            // Check if return_date is NULL
            if (res->isNull("return_date"))
            {
                cout << "\nReturn Date : Not Returned Yet";
            }
            else
            {
                cout << "\nReturn Date : "
                    << res->getString("return_date");
            }

            cout << "\n--------------------------\n";
        }

        delete res;
        delete stmt;
    }
    catch (sql::SQLException& e)
    {
        cout << "Error: "
            << e.what()
            << endl;
    }

    delete con;
}


// ======================
// Borrow Menu
// ======================
void borrowMenu()
{
    int choice;

    do
    {
        cout << "\n===== BORROWING MANAGEMENT =====\n";

        cout << "1. Borrow Book\n";
        cout << "2. View Borrow History\n";
        cout << "0. Back\n";

        cout << "Choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            borrowBook();
            break;

        case 2:
            viewBorrowHistory();
            break;
        }

    } while (choice != 0);
}