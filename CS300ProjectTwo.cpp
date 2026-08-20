// ProjectTwo.cpp
// CS 300 - Course Planner (BST implementation)

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

struct Course {
    string courseNumber;
    string courseTitle;
    vector<string> prerequisites;
};

struct Node {
    Course course;
    Node* left;
    Node* right;

    Node(Course aCourse) {
        course = aCourse;
        left = nullptr;
        right = nullptr;
    }
};

class CourseTree {

private:
    Node* root;

    // Recursively inserts a course into the BST while preserving BST ordering.
    // Compares course numbers to decide whether to descend left (smaller)
    // or right (larger), then attaches the new node once an empty spot is found.
    Node* AddNode(Node* node, Course course) {
		if (node == nullptr) {
			return new Node(course);
		}
		if (course.courseNumber < node->course.courseNumber) {
			node->left = AddNode(node->left, course);
		}
		else if (course.courseNumber > node->course.courseNumber) {
			node->right = AddNode(node->right, course);
		}
        return node;
    }

    // In-order traversal (left -> node -> right). Because of the BST
    // property, every value in a node's left subtree is smaller and every
    // value in its right subtree is larger, so this traversal naturally
    // visits courses in ascending alphanumeric order without needing a
    // separate sort step.
    void PrintInOrder(Node* node) {
		if (node == nullptr) {
			return;
		}
		PrintInOrder(node->left);
		cout << node->course.courseNumber << ", " << node->course.courseTitle << endl;
		PrintInOrder(node->right);
	}

    // Recursive BST search. Mirrors the logic in AddNode, walking left or
    // right based on comparison, but returns the matching node (or nullptr
    // if not found) instead of inserting.
    Node* FindNode(Node* node, string courseNumber) {
		if (node == nullptr) {
			return nullptr;
		}
		if (courseNumber < node->course.courseNumber) {
			return FindNode(node->left, courseNumber);
		}
		if (courseNumber > node->course.courseNumber) {
			return FindNode(node->right, courseNumber);
		}
		return node;
	}

public:
    CourseTree() {
        root = nullptr;
    }

    void Insert(Course course) {
        root = AddNode(root, course);
    }

    void PrintCourseList() {
        PrintInOrder(root);
    }

    Node* Search(string courseNumber) {
        return FindNode(root, courseNumber);
    }
};

void LoadCourses(string fileName, CourseTree* tree) {

    ifstream file(fileName);

    if (!file.is_open()) {
        cout << "Error: could not open file " << fileName << endl;
        return;
    }

    string line;
    while (getline(file, line)) {
        if (line.empty()) {
            continue;
        }

        stringstream ss(line);
        string token;
        vector<string> tokens;

        // Split the current line on commas. The first token is always the
        // course number, the second is always the title, and any remaining
        // tokens (zero or more) are prerequisite course numbers.
        while (getline(ss, token, ',')) {
            tokens.push_back(token);
        }

        // Defensive check: a valid course line needs at minimum a course
        // number and a title. Lines that don't meet this are skipped with a
        // warning instead of causing a crash or inserting bad data.
        if (tokens.size() < 2) {
            cout << "Skipping malformed line: " << line << endl;
            continue;
        }

		Course course;
		course.courseNumber = tokens[0];
		course.courseTitle = tokens[1];
		for (size_t i = 2; i < tokens.size(); i++) {
			course.prerequisites.push_back(tokens[i]);
		}
		tree->Insert(course);
    }

    file.close();
    cout << "Courses loaded successfully." << endl;
}

void PrintCourseInfo(Node* node) {
    if (node == nullptr) {
        cout << "Course not found." << endl;
        return;
    }

    cout << node->course.courseNumber << ", " << node->course.courseTitle << endl;
    cout << "Prerequisites: ";
    if (node->course.prerequisites.empty()) {
        cout << "None";
    }
    else {
        for (size_t i = 0; i < node->course.prerequisites.size(); i++) {
            cout << node->course.prerequisites[i];
            if (i != node->course.prerequisites.size() - 1) cout << ", ";
        }
    }
    cout << endl;
}

string ToUpper(string s) {
    transform(s.begin(), s.end(), s.begin(), ::toupper);
    return s;
}

int main() {

    CourseTree courseTree;
    bool dataLoaded = false;
    int choice = 0;

    cout << "Welcome to the course planner." << endl;

    while (choice != 9) {

        cout << endl;
        cout << "1. Load Data Structure." << endl;
        cout << "2. Print Course List." << endl;
        cout << "3. Print Course." << endl;
        cout << "9. Exit" << endl;
        cout << endl;
        cout << "What would you like to do? ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            choice = 0;
        }

        switch (choice) {

        case 1: {
            string fileName;
            cout << "Enter the file name: ";
            cin >> fileName;
            LoadCourses(fileName, &courseTree);
            dataLoaded = true;
            break;
        }

        case 2: {
			if (!dataLoaded) {
				cout << "Please load the data first (option 1)." << endl;
				break;
			}
			cout << "Here is a sample schedule: " << endl;
			courseTree.PrintCourseList();
            break;
        }

        case 3: {
            if (!dataLoaded) {
                cout << "Please load the data first (option 1)." << endl;
                break;
            }
            string courseNumber;
            cout << "What course do you want to know about? ";
            cin >> courseNumber;
            courseNumber = ToUpper(courseNumber);
            Node* result = courseTree.Search(courseNumber);
            PrintCourseInfo(result);
            break;
        }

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