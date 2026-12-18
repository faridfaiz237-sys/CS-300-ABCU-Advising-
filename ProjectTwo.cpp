//============================================================================
// Name        : ProjectTwo.cpp
// Author      : Faiz Farid
// Description : ABCU Advising Assistance Program. Loads the Computer Science
//               courses from a file into a vector, then prints the course
//               list in alphanumeric order or the details of one course.
//============================================================================

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

// Holds the information for one course (one line of the file)
struct Course {
    string courseNumber;
    string courseTitle;
    vector<string> prerequisites;
};

//============================================================================
// Helper functions
//============================================================================

// Split a line at each comma and return the pieces.
// Empty pieces are skipped, because some lines end with ",," and those
// are not real prerequisites.
vector<string> splitLine(string line) {
    vector<string> tokens;
    stringstream ss(line);
    string token;

    while (getline(ss, token, ',')) {
        if (token != "") {
            tokens.push_back(token);
        }
    }
    return tokens;
}

// Return a copy of the text in uppercase, so "csci400" matches "CSCI400"
string toUpperCase(string text) {
    for (unsigned int i = 0; i < text.length(); i++) {
        text[i] = toupper(text[i]);
    }
    return text;
}

// Check if a course number is in the list of course numbers
bool courseExists(vector<string>& courseNumbers, string number) {
    for (unsigned int i = 0; i < courseNumbers.size(); i++) {
        if (courseNumbers[i] == number) {
            return true;
        }
    }
    return false;
}

//============================================================================
// Reading the file and loading the courses
//============================================================================

// Open the file, read each line, split it, and check for format errors.
// Returns true if the file has no errors. The split lines are saved in fileLines.
bool readFile(string fileName, vector<vector<string>>& fileLines) {
    bool valid = true;
    vector<string> courseNumbers;

    ifstream file(fileName);
    if (!file.is_open()) {
        cout << "Error: could not open the file " << fileName << endl;
        return false;
    }

    string line;
    while (getline(file, line)) {
        // Remove the extra '\r' at the end of lines in files made on Windows
        if (line != "" && line[line.length() - 1] == '\r') {
            line.erase(line.length() - 1);
        }

        // Skip blank lines
        if (line == "") {
            continue;
        }

        vector<string> tokens = splitLine(line);

        // Every line needs at least a course number and a title
        if (tokens.size() < 2) {
            cout << "Error: this line is missing a course number or title: " << line << endl;
            valid = false;
        }
        else {
            fileLines.push_back(tokens);
            courseNumbers.push_back(tokens[0]);
        }
    }
    file.close();

    // Every prerequisite has to be a course in the file.
    // This is checked after reading the whole file, because a prerequisite
    // can show up before the line for that course.
    for (unsigned int i = 0; i < fileLines.size(); i++) {
        for (unsigned int j = 2; j < fileLines[i].size(); j++) {
            if (!courseExists(courseNumbers, fileLines[i][j])) {
                cout << "Error: prerequisite " << fileLines[i][j] << " of "
                     << fileLines[i][0] << " is not a course in the file" << endl;
                valid = false;
            }
        }
    }

    return valid;
}

// Create a Course object for each line and add it to the vector
void loadCourses(vector<vector<string>>& fileLines, vector<Course>& courses) {
    for (unsigned int i = 0; i < fileLines.size(); i++) {
        Course course;
        course.courseNumber = fileLines[i][0];
        course.courseTitle = fileLines[i][1];

        // Anything after the title is a prerequisite
        for (unsigned int j = 2; j < fileLines[i].size(); j++) {
            course.prerequisites.push_back(fileLines[i][j]);
        }

        courses.push_back(course);
    }
}

//============================================================================
// Sorting the courses (quicksort by course number)
//============================================================================

// Use the middle course as the pivot, move smaller course numbers to the
// left, and return the pivot's final position
int partition(vector<Course>& courses, int begin, int end) {
    int middle = begin + (end - begin) / 2;
    swap(courses[middle], courses[end]);         // move the pivot to the end
    string pivot = courses[end].courseNumber;

    int idx = begin - 1;
    for (int j = begin; j < end; j++) {
        if (courses[j].courseNumber <= pivot) {
            idx++;
            swap(courses[j], courses[idx]);
        }
    }

    idx++;
    swap(courses[end], courses[idx]);            // put the pivot in its final spot
    return idx;
}

// Sort the courses from lowest to highest course number
void quickSort(vector<Course>& courses, int begin, int end) {
    if (begin < end) {
        int pivotIndex = partition(courses, begin, end);
        quickSort(courses, begin, pivotIndex - 1);
        quickSort(courses, pivotIndex + 1, end);
    }
}

//============================================================================
// Printing
//============================================================================

// Option 2: sort the courses and print them in alphanumeric order
void printCourseList(vector<Course>& courses) {
    quickSort(courses, 0, courses.size() - 1);

    cout << "Here is a sample schedule:" << endl << endl;
    for (unsigned int i = 0; i < courses.size(); i++) {
        cout << courses[i].courseNumber << ", " << courses[i].courseTitle << endl;
    }
}

// Option 3: print one course's title and its prerequisites
void printCourse(vector<Course>& courses, string courseNumber) {
    courseNumber = toUpperCase(courseNumber);

    for (unsigned int i = 0; i < courses.size(); i++) {
        if (courses[i].courseNumber == courseNumber) {
            cout << courses[i].courseNumber << ", " << courses[i].courseTitle << endl;

            if (courses[i].prerequisites.size() == 0) {
                cout << "Prerequisites: None" << endl;
                return;
            }

            // Print the prerequisite course numbers on one line
            cout << "Prerequisites: ";
            for (unsigned int j = 0; j < courses[i].prerequisites.size(); j++) {
                if (j > 0) {
                    cout << ", ";
                }
                cout << courses[i].prerequisites[j];
            }
            cout << endl;

            // Then print each prerequisite's title by finding it in the vector
            for (unsigned int j = 0; j < courses[i].prerequisites.size(); j++) {
                for (unsigned int k = 0; k < courses.size(); k++) {
                    if (courses[k].courseNumber == courses[i].prerequisites[j]) {
                        cout << "    " << courses[k].courseNumber << ", "
                             << courses[k].courseTitle << endl;
                    }
                }
            }
            return;
        }
    }

    cout << "Course " << courseNumber << " was not found." << endl;
}

//============================================================================
// Menu
//============================================================================

void displayMenu() {
    cout << endl;
    cout << "  1. Load Data Structure." << endl;
    cout << "  2. Print Course List." << endl;
    cout << "  3. Print Course." << endl;
    cout << "  9. Exit" << endl;
    cout << endl;
    cout << "What would you like to do? ";
}

int main() {
    vector<Course> courses;
    bool dataLoaded = false;
    int choice = 0;
    string fileName;
    string courseNumber;

    cout << "Welcome to the course planner." << endl;

    while (choice != 9) {
        displayMenu();
        cin >> choice;

        // If the user typed something that is not a number, clear the error
        // so cin works again, and skip the rest of what they typed
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "That is not a valid option." << endl;
            choice = 0;
            continue;
        }

        switch (choice) {
        case 1:
            cout << "Enter the file name: ";
            cin.ignore(1000, '\n');        // skip the Enter left over from the menu choice
            getline(cin, fileName);        // getline reads the whole name, even with spaces
            {
                vector<vector<string>> fileLines;
                if (readFile(fileName, fileLines)) {
                    courses.clear();                 // remove any courses loaded before
                    loadCourses(fileLines, courses);
                    dataLoaded = true;
                    cout << courses.size() << " courses loaded." << endl;
                }
                else {
                    cout << "The courses were not loaded." << endl;
                }
            }
            break;

        case 2:
            if (dataLoaded) {
                printCourseList(courses);
            }
            else {
                cout << "Please load the data first (option 1)." << endl;
            }
            break;

        case 3:
            if (dataLoaded) {
                cout << "What course do you want to know about? ";
                cin >> courseNumber;
                printCourse(courses, courseNumber);
            }
            else {
                cout << "Please load the data first (option 1)." << endl;
            }
            break;

        case 9:
            cout << "Thank you for using the course planner!" << endl;
            break;

        default:
            cout << choice << " is not a valid option." << endl;
            break;
        }
    }

    return 0;
}
