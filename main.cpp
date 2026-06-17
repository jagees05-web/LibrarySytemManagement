#include <iostream>

using namespace std;

void bookMenu();
void memberMenu();
void borrowMenu();
void returnMenu();
void categoryMenu();

int main()
{
    int choice;

    do
    {
        cout << "\n===== LIBRARY MANAGEMENT SYSTEM =====\n";

        cout << "1. Book Management\n";
        cout << "2. Member Management\n";
        cout << "3. Borrowing Management\n";
        cout << "4. Return Management\n";
        cout << "5. Category Management\n";
        cout << "0. Exit\n";

        cout << "Choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            bookMenu();
            break;

        case 2:
            memberMenu();
            break;

        case 3:
            borrowMenu();
            break;

        case 4:
            returnMenu();
            break;

        case 5:
            categoryMenu();
            break;
        }

    } while (choice != 0);

    return 0;

}
