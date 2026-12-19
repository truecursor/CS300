/*
 * Andrew Robert
 * CS 300 - Module 7, Project Two
 * December 12, 2026
 * ABCU course planner
 */

#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

using std::cin;
using std::cout;
using std::string;
using std::vector;

struct Course {
    string number;
    string title;
    vector<string> prerequisites;
};

string trim(const string& text) {
    const string spaces = " \t\r\n";
    const auto first = text.find_first_not_of(spaces);
    if (first == string::npos) {
        return "";
    }
    return text.substr(first, text.find_last_not_of(spaces) - first + 1);
}

// use the same spelling for course numbers from the file and the keyboard
string courseKey(string number) {
    number = trim(number);
    for (char& ch : number) {
        ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
    }
    return number;
}

const Course* findCourse(const vector<Course>& courses, const string& number) {
    for (const Course& course : courses) {
        if (course.number == number) {
            return &course;
        }
    }
    return nullptr;
}

// read one row and report any problems before adding it to the catalog
bool parseCourse(const string& line, size_t lineNumber, Course& course) {
    std::istringstream row(line);
    string field;
    std::getline(row, field, ',');
    course.number = courseKey(field);
    std::getline(row, course.title, ',');
    course.title = trim(course.title);
    if (course.number.empty() || course.title.empty()) {
        cout << "Line " << lineNumber << " needs a course number and title.\n";
        return false;
    }

    while (std::getline(row, field, ',')) {
        string key = courseKey(field);
        // the supplied file leaves unused prerequisite slots blank
        if (key.empty()) {
            continue;
        }
        const auto& listed = course.prerequisites;
        if (key == course.number) {
            cout << "Line " << lineNumber << ": a course cannot require itself.\n";
            return false;
        }
        if (std::find(listed.begin(), listed.end(), key) != listed.end()) {
            cout << "Line " << lineNumber << ": repeated prerequisite " << key << ".\n";
            return false;
        }
        course.prerequisites.push_back(key);
    }
    return true;
}

// keep the current catalog until the whole replacement file checks out
bool loadCourses(const string& path, vector<Course>& courses) {
    std::ifstream file(path);
    if (!file) {
        cout << "Could not open the course file. Check the file name or path.\n";
        return false;
    }

    vector<Course> pending;
    string line;
    size_t lineNumber = 0;
    while (std::getline(file, line)) {
        ++lineNumber;
        // some spreadsheet exports put a utf-8 marker before the first number
        if (lineNumber == 1 && line.compare(0, 3, "\xEF\xBB\xBF") == 0) {
            line.erase(0, 3);
        }
        Course course;
        if (!parseCourse(line, lineNumber, course)) {
            return false;
        }
        if (findCourse(pending, course.number)) {
            cout << "Line " << lineNumber << ": duplicate course " << course.number << ".\n";
            return false;
        }
        pending.push_back(std::move(course));
    }
    if (file.bad() || !file.eof()) {
        cout << "Could not finish reading the file.\n";
        return false;
    }
    if (pending.empty()) {
        cout << "The course file is empty.\n";
        return false;
    }

    // a prerequisite might show up farther down in the file
    for (const Course& course : pending) {
        for (const string& key : course.prerequisites) {
            if (!findCourse(pending, key)) {
                cout << course.number << " lists a missing prerequisite: " << key << ".\n";
                return false;
            }
        }
    }
    courses.swap(pending);
    return true;
}

// split the list in half until each part has at most one course
void sortCourseList(vector<const Course*>& list, size_t first, size_t end) {
    if (end - first < 2) {
        return;
    }
    const size_t middle = first + (end - first) / 2;
    sortCourseList(list, first, middle);
    sortCourseList(list, middle, end);

    // merge both sorted halves by course number
    vector<const Course*> merged(end - first);
    std::merge(list.begin() + first, list.begin() + middle,
               list.begin() + middle, list.begin() + end, merged.begin(),
               [](const Course* a, const Course* b) {
                   return a->number < b->number;
               });
    std::copy(merged.begin(), merged.end(), list.begin() + first);
}

void printCourseList(const vector<Course>& courses) {
    // sort pointers so we don't copy the records or change the file order
    vector<const Course*> ordered;
    for (const Course& course : courses) {
        ordered.push_back(&course);
    }
    sortCourseList(ordered, 0, ordered.size());
    cout << "\nHere is a sample schedule:\n";
    for (const Course* course : ordered) {
        cout << course->number << ", " << course->title << '\n';
    }
}

void printCourse(const vector<Course>& courses, const string& number) {
    const Course* course = findCourse(courses, courseKey(number));
    if (!course) {
        cout << "Course not found. Check the course number.\n";
        return;
    }
    cout << course->number << ", " << course->title << '\n';
    if (course->prerequisites.empty()) {
        cout << "Prerequisites: None\n";
        return;
    }

    // we already checked that each prerequisite exists when loading the file
    cout << "Prerequisites:\n";
    for (const string& key : course->prerequisites) {
        const Course* prerequisite = findCourse(courses, key);
        cout << "  " << key << ", " << prerequisite->title << '\n';
    }
}

int main() {
    vector<Course> courses;
    cout << "Welcome to the course planner.\n";
    while (true) {
        cout << "\n1. Load Data Structure.\n"
             << "2. Print Course List.\n"
             << "3. Print Course.\n"
             << "9. Exit\n\n"
             << "What would you like to do? ";
        string choice;
        if (!std::getline(cin, choice)) {
            break;
        }
        choice = trim(choice);
        if (choice == "9") {
            break;
        }
        if (choice == "1") {
            cout << "Enter the course file name or path: ";
            string path;
            if (!std::getline(cin, path)) {
                break;
            }
            path = trim(path);
            // windows can add quotes when you copy a file path
            if (path.size() >= 2 && path.front() == '"' && path.back() == '"') {
                path = path.substr(1, path.size() - 2);
            }
            if (loadCourses(path, courses)) {
                cout << "Courses loaded: " << courses.size() << '\n';
            } else if (!courses.empty()) {
                cout << "The previous catalog is still available.\n";
            }
        } else if (choice == "2" || choice == "3") {
            if (courses.empty()) {
                cout << "Please load a course file with option 1 first.\n";
            } else if (choice == "2") {
                printCourseList(courses);
            } else {
                cout << "What course do you want to know about? ";
                string number;
                if (!std::getline(cin, number)) {
                    break;
                }
                printCourse(courses, number);
            }
        } else {
            cout << (choice.empty() ? "Blank input" : choice) << " is not a valid option.\n";
        }
    }
    cout << "Thank you for using the course planner!\n";
    return 0;
}
