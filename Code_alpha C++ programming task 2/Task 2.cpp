#include <iostream>
#include <vector>
#include <fstream>

using namespace std;

class Task {
public:
    string title;
    bool completed;

    Task(string t, bool c = false) {
        title = t;
        completed = c;
    }
};

vector<Task> tasks;

// Save tasks
void saveTasks() {
    ofstream file("tasks.txt");

    for (int i = 0; i < tasks.size(); i++) {
        file << tasks[i].title << endl;
        file << tasks[i].completed << endl;
    }

    file.close();
}

// Load tasks
void loadTasks() {
    ifstream file("tasks.txt");

    if (!file.is_open()) {
        return;
    }

    string title;
    bool completed;

    while (getline(file, title)) {
        if (!(file >> completed)) break;
        file.ignore();
        tasks.push_back(Task(title, completed));
    }

    file.close();
}

// Add task
void addTask() {
    string title;

    cin.ignore();

    cout << "\nEnter Task Name: ";
    getline(cin, title);

    tasks.push_back(Task(title));

    saveTasks();

    cout << "Task Added Successfully!\n";
}

// View tasks
void viewTasks() {
    if (tasks.size() == 0) {
        cout << "\nNo Tasks Available!\n";
        return;
    }

    cout << "\n====== TO-DO LIST ======\n";

    for (int i = 0; i < tasks.size(); i++) {
        cout << i + 1 << ". ";

        if (tasks[i].completed)
            cout << "[Completed] ";
        else
            cout << "[Pending] ";

        cout << tasks[i].title << endl;
    }
}

// Complete task
void completeTask() {
    if (tasks.size() == 0) {
        cout << "\nNo Tasks Available!\n";
        return;
    }

    viewTasks();

    int taskNumber;

    cout << "\nEnter Task Number: ";
    cin >> taskNumber;

    if (taskNumber < 1 || taskNumber > tasks.size()) {
        cout << "Invalid Task Number!\n";
        return;
    }

    tasks[taskNumber - 1].completed = true;

    saveTasks();

    cout << "Task Completed!\n";
}

int main() {
    loadTasks();

    int choice;

    while (true) {

        cout << "\n============================\n";
        cout << " TO-DO LIST APPLICATION\n";
        cout << "============================\n";

        cout << "1. Add Task\n";
        cout << "2. View Tasks\n";
        cout << "3. Complete Task\n";
        cout << "4. Exit\n";

        cout << "\nEnter Choice: ";
        cin >> choice;

        if (choice == 1) {
            addTask();
        }
        else if (choice == 2) {
            viewTasks();
        }
        else if (choice == 3) {
            completeTask();
        }
        else if (choice == 4) {
            cout << "Exiting Program...\n";
            break;
        }
        else {
            cout << "Invalid Choice!\n";
        }
    }

    return 0;
}
