#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
using namespace std;

struct FileEntry {
    string title;
    string content;
};

vector<FileEntry> entries;
string filename = "notes.txt";

void createNewFile() {
    cout << "\n--- Create New Note File ---\n";
    cout << "Enter filename (with .txt extension): ";
    cin.ignore();
    getline(cin, filename);
    
    ofstream file(filename, ios::app);
    if (file.is_open()) {
        cout << "File " << filename << " created successfully!\n";
        file.close();
    } else {
        cout << "Error creating file!\n";
    }
}

void addEntry() {
    FileEntry newEntry;
    cout << "\n--- Add New Entry ---\n";
    cout << "Enter title: ";
    cin.ignore();
    getline(cin, newEntry.title);
    cout << "Enter content:\n";
    getline(cin, newEntry.content);
    
    entries.push_back(newEntry);
    cout << "Entry added to memory!\n";
}

void saveToFile() {
    ofstream file(filename);
    if (!file.is_open()) {
        cout << "Error opening file!\n";
        return;
    }
    
    for (const auto& entry : entries) {
        file << "[" << entry.title << "]\n";
        file << entry.content << "\n";
        file << "---\n";
    }
    
    file.close();
    cout << entries.size() << " entries saved to " << filename << "!\n";
}

void loadFromFile() {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Error opening file! File may not exist.\n";
        return;
    }
    
    entries.clear();
    string line;
    FileEntry entry;
    bool readingContent = false;
    
    while (getline(file, line)) {
        if (line[0] == '[' && line[line.length()-1] == ']') {
            if (!entry.title.empty()) {
                entries.push_back(entry);
            }
            entry.title = line.substr(1, line.length()-2);
            entry.content = "";
            readingContent = true;
        } else if (line == "---") {
            if (!entry.title.empty()) {
                entries.push_back(entry);
                entry.title = "";
                entry.content = "";
            }
        } else if (readingContent) {
            entry.content += line + "\n";
        }
    }
    
    file.close();
    cout << entries.size() << " entries loaded from " << filename << "!\n";
}

void displayAllEntries() {
    cout << "\n===== All Entries =====";
    if (entries.empty()) {
        cout << "\nNo entries found!\n";
        return;
    }
    
    for (int i = 0; i < entries.size(); i++) {
        cout << "\n[Entry " << (i+1) << "] " << entries[i].title << "\n";
        cout << entries[i].content;
        cout << "---\n";
    }
}

void searchEntry() {
    string keyword;
    cout << "\n--- Search Entry ---\n";
    cout << "Enter keyword to search: ";
    cin.ignore();
    getline(cin, keyword);
    
    bool found = false;
    for (const auto& entry : entries) {
        if (entry.title.find(keyword) != string::npos || 
            entry.content.find(keyword) != string::npos) {
            cout << "\nFound: " << entry.title << "\n";
            cout << entry.content << "\n";
            found = true;
        }
    }
    if (!found) cout << "No entries found with that keyword!\n";
}

void deleteEntry() {
    int index;
    cout << "\n--- Delete Entry ---\n";
    cout << "Enter entry number to delete: ";
    cin >> index;
    
    if (index > 0 && index <= entries.size()) {
        entries.erase(entries.begin() + index - 1);
        cout << "Entry deleted successfully!\n";
    } else {
        cout << "Invalid entry number!\n";
    }
}

void displayMenu() {
    cout << "\n===== File Handler & Note Manager =====";
    cout << "\n1. Create New File";
    cout << "\n2. Add Entry";
    cout << "\n3. Display All Entries";
    cout << "\n4. Search Entry";
    cout << "\n5. Delete Entry";
    cout << "\n6. Save to File";
    cout << "\n7. Load from File";
    cout << "\n8. Exit";
    cout << "\nEnter your choice: ";
}

int main() {
    int choice;
    cout << "Welcome to File Handler & Note Manager!\n";
    cout << "Default file: " << filename << "\n";
    
    while (true) {
        displayMenu();
        cin >> choice;
        
        switch (choice) {
            case 1:
                createNewFile();
                break;
            case 2:
                addEntry();
                break;
            case 3:
                displayAllEntries();
                break;
            case 4:
                searchEntry();
                break;
            case 5:
                deleteEntry();
                break;
            case 6:
                saveToFile();
                break;
            case 7:
                loadFromFile();
                break;
            case 8:
                cout << "Thank you for using File Handler!\n";
                return 0;
            default:
                cout << "Invalid choice!\n";
        }
    }
}
