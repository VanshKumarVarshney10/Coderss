#include <iostream>
#include <vector>
#include <string>
#include <ctime>
using namespace std;

struct Task {
    int taskID;
    string taskName;
    string description;
    bool isCompleted;
    string dueDate;
    int priority; // 1: High, 2: Medium, 3: Low
};

vector<Task> tasks;
int taskCounter = 1;

void addTask() {
    Task newTask;
    newTask.taskID = taskCounter++;
    
    cout << "\n--- Add New Task ---\n";
    cout << "Enter Task Name: ";
    cin.ignore();
    getline(cin, newTask.taskName);
    cout << "Enter Description: ";
    getline(cin, newTask.description);
    cout << "Enter Due Date (DD/MM/YYYY): ";
    getline(cin, newTask.dueDate);
    cout << "Enter Priority (1=High, 2=Medium, 3=Low): ";
    cin >> newTask.priority;
    
    newTask.isCompleted = false;
    tasks.push_back(newTask);
    cout << "Task added successfully! Task ID: " << newTask.taskID << "\n";
}

void displayAllTasks() {
    cout << "\n===== All Tasks =====";
    if (tasks.empty()) {
        cout << "\nNo tasks added yet!\n";
        return;
    }
    
    for (const auto& task : tasks) {
        cout << "\nTask ID: " << task.taskID;
        cout << "\nName: " << task.taskName;
        cout << "\nDescription: " << task.description;
        cout << "\nDue Date: " << task.dueDate;
        cout << "\nPriority: " << (task.priority == 1 ? "High" : task.priority == 2 ? "Medium" : "Low");
        cout << "\nStatus: " << (task.isCompleted ? "Completed" : "Pending");
        cout << "\n---\n";
    }
}

void markTaskComplete() {
    int taskID;
    cout << "\n--- Mark Task Complete ---\n";
    cout << "Enter Task ID: ";
    cin >> taskID;
    
    for (auto& task : tasks) {
        if (task.taskID == taskID) {
            task.isCompleted = true;
            cout << "Task marked as completed!\n";
            return;
        }
    }
    cout << "Task not found!\n";
}

void deleteTask() {
    int taskID;
    cout << "\n--- Delete Task ---\n";
    cout << "Enter Task ID: ";
    cin >> taskID;
    
    for (auto it = tasks.begin(); it != tasks.end(); it++) {
        if (it->taskID == taskID) {
            tasks.erase(it);
            cout << "Task deleted successfully!\n";
            return;
        }
    }
    cout << "Task not found!\n";
}

void displayHighPriorityTasks() {
    cout << "\n===== High Priority Tasks =====";
    bool found = false;
    
    for (const auto& task : tasks) {
        if (task.priority == 1 && !task.isCompleted) {
            cout << "\nTask ID: " << task.taskID;
            cout << "\nName: " << task.taskName;
            cout << "\nDue Date: " << task.dueDate;
            cout << "\n---\n";
            found = true;
        }
    }
    if (!found) cout << "No high priority pending tasks!\n";
}

void displayMenu() {
    cout << "\n===== To-Do List Manager =====";
    cout << "\n1. Add Task";
    cout << "\n2. Display All Tasks";
    cout << "\n3. Mark Task Complete";
    cout << "\n4. Delete Task";
    cout << "\n5. Show High Priority Tasks";
    cout << "\n6. Exit";
    cout << "\nEnter your choice: ";
}

int main() {
    int choice;
    while (true) {
        displayMenu();
        cin >> choice;
        
        switch (choice) {
            case 1:
                addTask();
                break;
            case 2:
                displayAllTasks();
                break;
            case 3:
                markTaskComplete();
                break;
            case 4:
                deleteTask();
                break;
            case 5:
                displayHighPriorityTasks();
                break;
            case 6:
                cout << "Thank you for using To-Do List Manager!\n";
                return 0;
            default:
                cout << "Invalid choice!\n";
        }
    }
}
