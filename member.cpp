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
// Register Member
// ======================
void registerMember()
{
    sql::Connection* con = connectDB();

    if (con == nullptr)
        return;

    string name;
    string gmail;
    string phone;

    cin.ignore();

    cout << "Member Name: ";
    getline(cin, name);

    cout << "Gmail Address: ";
    getline(cin, gmail);

    cout << "Phone Number: ";
    getline(cin, phone);

    try
    {
        sql::PreparedStatement* pstmt =
            con->prepareStatement(
                "INSERT INTO Members(member_name, gmail_address, phone_no) VALUES(?,?,?)"
            );

        pstmt->setString(1, name);
        pstmt->setString(2, gmail);
        pstmt->setString(3, phone);

        pstmt->execute();

        cout << "\nMember Registered Successfully!\n";

        delete pstmt;
    }
    catch (sql::SQLException& e)
    {
        cout << e.what() << endl;
    }

    delete con;
}


// ======================
// View Members
// ======================
void viewMembers()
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
                "SELECT * FROM Members"
            );

        cout << "\n========== MEMBER LIST ==========\n";

        while (res->next())
        {
            cout
                << "\nMember ID : "
                << res->getInt("member_id")

                << "\nName      : "
                << res->getString("member_name")

                << "\nGmail Address   : "
                << res->getString("gmail_address")

                << "\nPhone No  : "
                << res->getString("phone_no")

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
// Search Member
// ======================
void searchMember()
{
    sql::Connection* con = connectDB();

    if (con == nullptr)
        return;

    int id;

    cout << "Enter Member ID: ";
    cin >> id;

    try
    {
        sql::PreparedStatement* pstmt =
            con->prepareStatement(
                "SELECT * FROM Members "
                "WHERE member_id=?"
            );

        pstmt->setInt(1, id);

        sql::ResultSet* res =
            pstmt->executeQuery();

        if (res->next())
        {
            cout << "\nMember Found\n";

            cout
                << "\nMember ID : "
                << res->getInt("member_id")

                << "\nName      : "
                << res->getString("member_name")

                << "\nGmail Address   : "
                << res->getString("gmail_address")

                << "\nPhone No  : "
                << res->getString("phone_no")
                << endl;
        }
        else
        {
            cout << "\nMember Not Found\n";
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
// Update Member
// ======================
void updateMember()
{
    sql::Connection* con = connectDB();

    if (con == nullptr)
        return;

    int id;
    string name;
    string gmail;
    string phone;

    cout << "Member ID: ";
    cin >> id;

    cin.ignore();

    cout << "New Name: ";
    getline(cin, name);

    cout << "New Gmail Address: ";
    getline(cin, gmail);

    cout << "New Phone Number: ";
    getline(cin, phone);

    try
    {
        sql::PreparedStatement* pstmt =
            con->prepareStatement(
                "UPDATE Members "
                "SET member_name=?, gmail_address=?, phone_no=? "
                "WHERE member_id=?"
            );

        pstmt->setString(1, name);
        pstmt->setString(2, gmail);
        pstmt->setString(3, phone);
        pstmt->setInt(4, id);

        pstmt->execute();

        cout << "\nMember Updated Successfully!\n";

        delete pstmt;
    }
    catch (sql::SQLException& e)
    {
        cout << e.what() << endl;
    }

    delete con;
}


// ======================
// Delete Member
// ======================
void deleteMember()
{
    sql::Connection* con = connectDB();

    if (con == nullptr)
        return;

    int id;

    cout << "Member ID: ";
    cin >> id;

    try
    {
        sql::PreparedStatement* pstmt =
            con->prepareStatement(
                "DELETE FROM Members "
                "WHERE member_id=?"
            );

        pstmt->setInt(1, id);

        pstmt->execute();

        cout << "\nMember Deleted Successfully!\n";

        delete pstmt;
    }
    catch (sql::SQLException& e)
    {
        cout << e.what() << endl;
    }

    delete con;
}


// ======================
// Member Menu
// ======================
void memberMenu()
{
    int choice;

    do
    {
        cout << "\n===== MEMBER MANAGEMENT =====\n";

        cout << "1. Register Member\n";
        cout << "2. View Members\n";
        cout << "3. Search Member\n";
        cout << "4. Update Member\n";
        cout << "5. Delete Member\n";
        cout << "0. Back\n";

        cout << "Choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            registerMember();
            break;

        case 2:
            viewMembers();
            break;

        case 3:
            searchMember();
            break;

        case 4:
            updateMember();
            break;

        case 5:
            deleteMember();
            break;
        }

    } while (choice != 0);
}