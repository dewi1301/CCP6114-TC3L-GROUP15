/* Milestones1.cpp of Programming Fundamentals CCP6114 T2530

This program will create one attendance sheet (represents the table) and view the sheet name
- Sheet supports two data types (INT for student ID, TEXT for student name/attendance status), up to ten columns
- Insert attendance rows into the sheet
- View attendance sheet in CSV mode
- Use of arrays and functions
- Basic error handling

Section: TC3L /TT9L
List of Students:
1. DEWI LUTFIANA SARI BINTI TATOK SAMPURNO (253UC240N6) | 253UC240N6@student.mmu.edu.my | +60104261692
2. MOHAMMAD, FATEMA (253UC255X8) | MOHAMMAD.FATEMA@student.mmu.edu.my | +963935397840
3. ETHAN NG YANQI (253UC242D7) | ETHAN.NG.YANQI1@student.mmu.edu.my | +601158979697
4. SHACHIN A/L SIVAKUMAR (252UC243CW) | SHACHIN.SIVAKUMAR1@student.mmu.edu.my | +60137076184

References:
- https://medium.com/@ryan_forrester_/how-to-create-csv-file-using-c-d227c2b765f9

Backups:
Google Drive: https://drive.google.com/drive/folders/11SDtFPMqrNXF801xFE5MegWAZQLR3NTP
Microsoft One Drive: https://mmuedumy-my.sharepoint.com/:f:/g/personal/253uc240n6_student_mmu_edu_my/IgDrZBBTtjGpQ4iqD1sZ3GY0AYxesCKVLuXxHQqOk8NJ8nU?e=1UdGnG
Github: https://github.com/dewi1301/CCP6114-TC3L-GROUP15
*/

#include <iostream>
#include <fstream> // Required for file operations
#include <string> // Required for string manipulation
#include <limits> // Required when using vectors to store data
#include <cctype>
using namespace std;

/* From here and on, the code is made by Dewi Lutfiana Sari binti Tatok Sampurno */
// === FUNCTIONS ===
void equals()
{
    for (int i = 0; i < 43; i++) {
        cout << "=";
    }
    cout << endl;
}

void dash()
{
    for (int i = 0; i < 43; i++) {
        cout << "-";
    }
    cout << endl;
}

/* From here and on, the code is made by Shachin A/L Sivakumar */
// Checks if string contains only digits (any length, empty = false)
bool isValidInt(const string& input) {
    if (input.empty()) return false;
    for (char ch : input) {
        if (!isdigit(ch)) return false;
    }
    return true;
}

// For the final demo - keeps 4-digit restriction only here
int getValidInt(const string& prompt) {
    string input;
    while (true) {
        cout << prompt;
        if (!getline(cin, input)) {
            cin.clear();
            cin.ignore(10000, '\n');
            input = "";
        }
        if (input.length() == 4 && isValidInt(input)) {
            return stoi(input);
        }
        else {
            cout << "Error: Invalid INT value. Please enter a FOUR-DIGIT number only (e.g. 1234)." << endl;
        }
    }
}

/* From here and on, the code is made by Dewi Lutfiana Sari binti Tatok Sampurno */
int main()
{
    string sheetName;
    string columnName[10];
    string columnType[10];

    equals();
    cout << "STUDENT ATTENDANCE TRACKER - MILESTONE 1" << endl;
    equals();

    cout << "Enter attendance sheet name: ";
    getline(cin, sheetName);
    sheetName += ".csv";

    ofstream outputFile(sheetName);
    if (!outputFile.is_open()) {
        cout << "Error: Unable to create file!" << endl;
        return 1;
    }

    cout << "Attendance sheet " << sheetName << " created successfully.\n" << endl;

    int numColumn;
    cout << "Define number of columns (max 10): ";
    cin >> numColumn;
    cin.ignore();
    if (numColumn < 1 || numColumn > 10) {
        cout << "Error: Number of columns must be between 1 and 10." << endl;
        outputFile.close();
        return 1;
    }
    for (int i = 0; i < numColumn; ++i)
    {
        cout << "Enter column " << (i + 1) << " name: ";
        getline(cin, columnName[i]);
        outputFile << columnName[i];
        if (i < numColumn - 1) outputFile << ",";
    }
    outputFile << endl;

    cout << "\nSheet structure created successfully.\n";

    /* From here and on, the code is made by Mohammad, Fatema */
    cout << "\nEnter data type for each column (INT or TEXT):" << endl;
    for (int i = 0; i < numColumn; i++)
    {
        cout << "Column " << (i + 1) << " (" << columnName[i] << ") type: ";
        getline(cin, columnType[i]);
    }
    cout << endl;
    string fields[10];
    while (true)
    {
        dash();
        cout << "Insert New Attendance Row" << endl;
        dash();

        cout << "\n##### NEW STUDENT #####\n";
        cout << "\nLeave blank on Column 1 and hit the 'ENTER' button when your done :) !!" << endl;
        while (true)
        {
            cout << "Column "<< columnName[0] <<" " <<"[" <<columnType[0]<<"] : " ;
            getline(cin, fields[0]);
            if (fields[0].empty())
            {
                cout << "Finished adding students. Saving file..." << endl;
                goto done_adding;
            }

            if (columnType[0] == "INT" || columnType[0] == "int")
            {
                if (isValidInt(fields[0]))
                {
                    break;
                }
                else
                {
                    cout << "   *** Error: Please enter numbers only for INT column! ***" << endl;
                }
            }
            else if (columnType[0] == "TEXT" || columnType[0] == "text")
            {
                if (isValidInt(fields[0]) && !fields[0].empty())
                {
                    cout << "   *** Error: Please enter name or status, not just numbers for TEXT column! ***" << endl;
                }
                else
                {
                    break;
                }
            }
            else
            {
                break;
            }
        }
        for (int i = 1; i < numColumn; i++)
        {
            while (true)
            {
                cout << "Column " << columnName[i] <<" [" << columnType[i] << "] : ";
                getline(cin, fields[i]);
                if (columnType[i] == "INT" || columnType[i] == "int")
                {
                    if (isValidInt(fields[i]))
                    {
                        break;
                    }
                    else
                    {
                        cout << "   *** Error: Please enter numbers only for INT column! and make it only 4 DIGITS! ***" << endl;
                    }
                }
                else if (columnType[i] == "TEXT" || columnType[i] == "text")
                {
                    if ((isValidInt(fields[i]) && !fields[i].empty()) )
                    {
                        cout << "   *** Error: Please enter name or status, not just numbers for TEXT column! ***" << endl;
                    }
                    else
                    { break; }
                }
            }
        }
        for (int i = 0; i < numColumn; i++)
        {
            outputFile << fields[i];
            if (i < numColumn - 1)
                outputFile << ",";
        }
        outputFile << endl;
        cout << "Student added successfully!" << endl;
    }
done_adding:
     outputFile.close();

    /* From here and on, the code is made by Ethan Ng Yanqi */
    dash();
    cout << "View Attendance Sheet (CSV Mode)" << endl;
    dash();

    ifstream inputFile(sheetName);
    if (!inputFile.is_open()) {
        cout << "Error: Could not open file for viewing!" << endl;
        return 1;
    }

    string line;
    while (getline(inputFile, line)) {
        cout << line << endl;
    }
    inputFile.close();

    /* From here and on, the code is made by Shachin A/L Sivakumar */
    dash();
    cout << "Basic Error Handling Demo" << endl;
    dash();

    int StudentID = getValidInt("Enter StudentID: ");
    cout << "Valid StudentID entered: " << StudentID << endl;

    dash();
    cout << "End of Milestone 1 Output" << endl;
    dash();

    return 0;
}
