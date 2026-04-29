#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
using namespace std;

int main() {
    string title;
    string header_1, header_2;
    vector<string> authors;
    vector<int> novels;


    cout << "Enter a title for the data:" << endl;
    getline(cin, title);
    cout << "You entered: " << title << endl;

    cout << "Enter the column 1 header:" << endl;
    getline(cin, header_1);
    cout << "You entered: " << header_1 << endl;

    cout << "Enter the column 2 header:" << endl;
    getline(cin, header_2);
    cout << "You entered: " << header_2 << endl;

    //data
    while (true) {
        cout << "Enter a data point (-1 to stop input):" << endl;
        string data;
        getline(cin, data);

        if (data == "-1") {
            break;
        }

        size_t comma = data.find(",");

        if (comma == string::npos) {
            cout << "Error: No comma in string." << endl;
            continue;
        }
        if (data.find(",", comma + 1) != string::npos) {
            cout << "Error: Too many commas in input." << endl;
            continue;
        }

        string before_comma = data.substr(0, comma);
        string after_comma = data.substr(comma + 1);

        before_comma.erase(0, before_comma.find_first_not_of(" "));
        before_comma.erase(before_comma.find_last_not_of(" ") + 1);
        after_comma.erase(0, after_comma.find_first_not_of(" "));
        after_comma.erase(after_comma.find_last_not_of(" ") + 1);

        if (before_comma.length() > 50) {
            cout << "Warning: Author name is unusually long!" << endl;
        }

        try {
            int novel_count = stoi(after_comma);
            authors.push_back(before_comma);
            novels.push_back(novel_count);

            cout << "Data string: " << before_comma << endl;
            cout << "Data integer: " << novel_count << endl;
        } catch (invalid_argument&) {
            cout << "Error: Comma not followed by an integer." << endl;
            continue;
        }
    }

    //table
    cout << endl;
    cout << right << setw(33) << title << endl;
    cout << left << setw(20) << header_1 << " | " << right << setw(23) << header_2 << endl;
    cout << setfill('-') << setw(44) << "-" << setfill(' ') << endl;

    for (size_t i = 0; i < authors.size(); ++i) {
        cout << left << setw(20) << authors[i] << " | " << right << setw(23) << novels[i] << endl;
    }

    //display
    cout << endl;
    for (size_t i = 0; i < authors.size(); ++i) {
        cout << right << setw(20) << authors[i] << " ";
        for (int j = 0; j < novels[i]; ++j) {
            cout << "*";
        }
        cout << endl;
    }

    return 0;
}
