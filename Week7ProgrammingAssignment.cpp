// This program takes in the user data for: Their name; How many days they birded; How many hours they birded; How many birds they saw; and if it is winter or not.
// This program outputs if the user had a good or bad birding day as well as a table of the user's statistics.
//

#include <iostream>
#include <string>
#include <iomanip>
#include <fstream>
#include <windows.h>

using namespace std;
HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
enum season { Winter, Spring, Summer, Fall };

struct BirdStats {
    string username;
    int daysbirding = 0;
    double hoursbirding;
    int birdsseen;
    double hourlybirds;
    bool daycheck[7];
    bool winter = false;
};

season convertenum(const string& seasonAnswer);

void printtable(const BirdStats& user, int day, const int week);

int main()
{
    BirdStats user;
    int day;
    const int week = 7;
    string seasonanswer;
    season seasonentered;

    // ********** USER INPUT STATEMENTS **********

    cout << "Welcome! Please input your first name!\n";
    cin >> user.username;

    for (day = 0; day < week; day++) {
        cout << "Did you go birding today? Type 1 if Yes Type 0 if No\n";
        cin >> user.daycheck[day];
        user.daysbirding = user.daysbirding + user.daycheck[day];
    }

    do {
        cout << "How many hours did you go birding?\n";
        cin >> user.hoursbirding;
    } while (user.hoursbirding <= 0 || user.hoursbirding >= 168);

    cout << "How many birds did you see in total?\n";
    cin >> user.birdsseen;
    while (user.birdsseen <= 0) {
        cin.clear();
        cin.ignore(200, '\n');
        cout << "Enter a number: \n";
        cin >> user.birdsseen;
        "\n";
    }

    cout << "Enter the current season (Winter, Spring, Summer, or Fall):\n";
    cin >> seasonanswer;

    // ********** SWITCH STATEMENT **********

    seasonentered = convertenum(seasonanswer);
    switch (seasonanswer == "Winter") {
    case true:
        user.winter = !user.winter;
        break;
    case false:
        user.winter = user.winter;
        break;
    }

    // ********** CALCULATIONS **********

    user.hourlybirds = user.birdsseen / user.hoursbirding;

    cout << fixed << setprecision(2);

    // ********** OUTPUT STATEMENT **********

    if (user.hourlybirds >= 10 && user.winter == true) {
        cout << "You had a good birding day, even though it was winter!" << endl;
    }
    else if (user.hourlybirds <= 10 && user.winter == true) {
        cout << "Winter is a tough time for birding, it's okay." << endl;
    }
    else if (user.hourlybirds >= 10 && user.winter == false) {
        cout << "You had a good birding day!" << endl;
    }
    else if (user.hourlybirds <= 10 && user.winter == false) {
        cout << "You had a bad birding day." << endl;
    }

    // ********** PRINTTABLE FUNCTION **********

    printtable(user, day, week);

    // ********** RETURN VALUE **********

    return 0;
}

// ********** PRINTTABLE OUTPUT **********

void printtable(const BirdStats& user, int day, const int week) {

    SetConsoleTextAttribute(hConsole, 13);
    cout << setw(30) << setfill('*') << "" << setfill(' ') << endl;
    SetConsoleTextAttribute(hConsole, 7);
    cout << "   " << setw(1) << "User's Name :" << setw(11) << user.username << endl;
    cout << "   " << setw(1) << "Days Birding :" << setw(10) << user.daysbirding << endl;
    cout << "   " << setw(1) << "Hours Birding :" << setw(9) << user.hoursbirding << endl;
    cout << "   " << setw(1) << "Bird Seen :" << setw(13) << user.birdsseen << endl;
    cout << "   " << setw(1) << "Average Birds :" << setw(9) << user.hourlybirds << endl;
    SetConsoleTextAttribute(hConsole, 13);
    cout << setw(30) << setfill('*') << "" << endl;
    SetConsoleTextAttribute(hConsole, 7);

    for (day = 0; day < week; day++) {
        cout << "Day: " << day + 1 << " ";
        if (user.daycheck[day] == 1) {
            cout << "Went Birding\n";
        }
        else {
            cout << "Did Not Go Birding\n";
        }
    }

    // ********** OUTPUT DATA **********

    ofstream outFile;

    outFile.open("report.txt");
    outFile << setw(30) << setfill('*') << "" << setfill(' ') << endl;
    outFile << "   " << setw(1) << "User's Name :" << setw(11) << user.username << endl;
    outFile << "   " << setw(1) << "Days Birding :" << setw(10) << user.daysbirding << endl;
    outFile << "   " << setw(1) << "Hours Birding :" << setw(9) << user.hoursbirding << endl;
    outFile << "   " << setw(1) << "Bird Seen :" << setw(13) << user.birdsseen << endl;
    outFile << "   " << setw(1) << "Average Birds :" << setw(9) << user.hourlybirds << endl;
    outFile << setw(30) << setfill('*') << "" << endl;
    outFile.close();
}

// ********** ENUM DATA **********

season convertenum(const string& seasonAnswer) {
    if (seasonAnswer == "Winter") {
        return Winter;
    }
    else if (seasonAnswer == "Spring") {
        return Spring;
    }
    else if (seasonAnswer == "Summer") {
        return Summer;
    }
    else if (seasonAnswer == "Fall") {
        return Fall;
    }
}