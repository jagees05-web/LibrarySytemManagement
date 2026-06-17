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
// Add Category
// ======================
void addCategory()
{
    sql::Connection* con = connectDB();
    if (con == nullptr) return;

    string categoryName;

    cin.ignore();

    cout << "Category Name: ";
    getline(cin, categoryName);

    try
    {
        sql::PreparedStatement* pstmt =
            con->prepareStatement(
                "INSERT INTO Categories(category_name) VALUES(?)"
            );

        pstmt->setString(1, categoryName);

        pstmt->execute();

        cout << "\nCategory Added Successfully!\n";

        delete pstmt;
    }
    catch (sql::SQLException& e)
    {
        cout << "Add Error: " << e.what() << endl;
    }

    delete con;
}


// ======================
// View Categories
// ======================
void viewCategories()
{
    sql::Connection* con = connectDB();
    if (con == nullptr) return;

    try
    {
        sql::Statement* stmt = con->createStatement();

        sql::ResultSet* res =
            stmt->executeQuery(
                "SELECT * FROM Categories"
            );

        cout << "\n===== CATEGORY LIST =====\n";

        while (res->next())
        {
            cout
                << "\nCategory ID   : "
                << res->getInt("category_id")

                << "\nCategory Name : "
                << res->getString("category_name")

                << "\n--------------------------\n";
        }

        delete res;
        delete stmt;
    }
    catch (sql::SQLException& e)
    {
        cout << "View Error: " << e.what() << endl;
    }

    delete con;
}


// ======================
// Search Category
// ======================
void searchCategory()
{
    sql::Connection* con = connectDB();
    if (con == nullptr) return;

    int id;

    cout << "Category ID: ";
    cin >> id;

    try
    {
        sql::PreparedStatement* pstmt =
            con->prepareStatement(
                "SELECT * FROM Categories WHERE category_id=?"
            );

        pstmt->setInt(1, id);

        sql::ResultSet* res = pstmt->executeQuery();

        if (res->next())
        {
            cout << "\nCategory Found\n";
            cout << "ID   : " << res->getInt("category_id") << endl;
            cout << "Name : " << res->getString("category_name") << endl;
        }
        else
        {
            cout << "\nCategory Not Found\n";
        }

        delete res;
        delete pstmt;
    }
    catch (sql::SQLException& e)
    {
        cout << "Search Error: " << e.what() << endl;
    }

    delete con;
}


// ======================
// Category Menu
// ======================
void categoryMenu()
{
    int choice;

    do
    {
        cout << "\n===== CATEGORY MANAGEMENT =====\n";

        cout << "1. Add Category\n";
        cout << "2. View Categories\n";
        cout << "3. Search Category\n";
        cout << "0. Back\n";

        cout << "Choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            addCategory();
            break;

        case 2:
            viewCategories();
            break;

        case 3:
            searchCategory();
            break;
        }

    } while (choice != 0);
}