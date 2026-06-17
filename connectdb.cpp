#include <iostream>

#include <mysql_driver.h>
#include <mysql_connection.h>

#include <cppconn/exception.h>

using namespace std;

sql::Connection* connectDB()
{
    try
    {
        sql::mysql::MySQL_Driver* driver =
            sql::mysql::get_mysql_driver_instance();

        sql::Connection* con =
            driver->connect("tcp://127.0.0.1:3306", "root", "");

        con->setSchema("library_db");

        return con;
    }
    catch (sql::SQLException& e)
    {
        cout << "DB Connection Error: " << e.what() << endl;
        return nullptr;
    }
}