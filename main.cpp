#include <iostream>
#include <string>
#include <ctime>
#include <vector>
#include <algorithm>
using namespace std;

// Ryan Ely
// Final Project
// File System

class File {
public:
    string name;
    string contents;
    time_t creationTime;

    File(string name, string contents)
        :  name(name), contents(contents) {
        creationTime = time(0);
    }

    void display() {
        cout << "-------------" << endl;
        cout << "Name: " << name << endl;
        cout << "Created at: " << ctime(&creationTime) << endl;
        cout << "Contents: " << contents << endl;
        cout << "-------------" << endl;
    }
};

class Directory {
public:
    string name;
    Directory* parent;
    vector<File*> files;
    vector<Directory*> subdirs;

    Directory(string name, Directory* parent = nullptr)
        : name(name), parent(parent){}

    // add file
    bool addFile(File* f) {
        if (files.size() >= 8) {
            cout << "Error: Directory full (max 8 files).\n";
            return false;
        }
        files.push_back(f);
        return true;
    }

    // add subdirectory
    bool addDir(Directory* d) {
        if (subdirs.size() >= 8) {
            cout << "Error: Directory full (max 8 subdirectories).\n";
            return false;
        }
        subdirs.push_back(d);
        return true;
    }

    File* getFile(string filename) {
        for (auto f : files)
            if (f->name == filename)
                return f;
        return nullptr;
    }

    Directory* getSubdir(string dirname) {
        for (auto d : subdirs)
            if (d->name == dirname)
                return d;
        return nullptr;
    }

    void listContents() {
        cout << "\nContents of [" << name << "]\n";
        cout << "Directories:\n";
        for (auto d : subdirs)
            cout << " [DIR] " << d->name << endl;
        cout << "\nFiles:\n";
        for (auto f : files)
            cout << " " << f->name << endl;
        cout << endl;
    }

    bool removeFile(string filename) {
        for (int i = 0; i < files.size(); i++) {
            if (files[i]->name == filename) {
                delete files[i];
                files.erase(files.begin() + i);
                return true;
            }
        }
        return false;
    }

    bool removeDir(string dirname) {
        for (int i = 0; i < subdirs.size(); i++) {
             if (subdirs[i]->name == dirname) {
                delete subdirs[i];
                subdirs.erase(subdirs.begin() + i);
                return true;
            }
        }
        return false;
    }
};


int main() {
    Directory* root = new Directory("root");
    Directory* current = root;

    cout << "Simple File System Simulator\nType 'help' for commands.\n";

    string command;
    while (true) {
        cout << current->name << " > ";
        getline(cin, command);

        if (command == "quit") {
            cout << "Exiting...\n";
            break;
        }
        else if (command == "help") {
            cout << "\nAvailable Commands:\n";
            cout << "create - create a file\n";
            cout << "read - read a file\n";
            cout << "update - update a file\n";
            cout << "delete - delete a file\n";
            cout << "mkdir - create a subdirectory\n";
            cout << "rmdir - delete a subdirectory\n";
            cout << "cd - change directory\n";
            cout << "ls - list directory contents\n";
            cout << "quit - quit program\n\n";
        }
        else if (command == "create") {
            string fname, content;
            cout << "Enter filename: ";
            getline(cin, fname);
            cout << "Enter contents: ";
            getline(cin, content);

            File* f = new File(fname, content);
            current->addFile(f);
        }
        else if (command == "read") {
            string fname;
            cout << "Enter filename to read: ";
            getline(cin, fname);

            File* f = current->getFile(fname);
            if (f == nullptr)
                cout << "File not found.\n";
            else
                f->display();
        }
        else if (command == "update") {
            string fname;
            cout << "Enter filename to update: ";
            getline(cin, fname);

            File* f = current->getFile(fname);
            if (f == nullptr) {
                cout << "File not found.\n";
            } else {
                string newText;
                cout << "Enter new contents: ";
                getline(cin,newText);
                f->contents = newText;
                cout << "File updated.\n";
            }
        }
        else if (command == "delete") {
            string fname;
            cout << "Enter filename to delete: ";
            getline(cin, fname);

            if (!current->removeFile(fname))
                cout << "File not found.\n";
            else
                cout << "File deleted.\n";
        }
        else if (command == "mkdir") {
            string dirname;
            cout << "Enter directory name: ";
            getline(cin, dirname);

            Directory* d = new Directory(dirname, current);
            current->addDir(d);
        }
        else if (command == "rmdir") {
            string dirname;
            cout << "Enter directory to remove: ";
            getline(cin, dirname);

            if (!current->removeDir(dirname))
                cout << "Directory not found.\n";
            else
                cout << "Directory removed.\n";
        }
        else if (command == "cd") {
            string dirname;
            cout << "Enter directory: ";
            getline(cin, dirname);

            if (dirname == "..") {
                if (current->parent != nullptr)
                    current = current->parent;
            }
            else {
                Directory* next = current->getSubdir(dirname);
                if (next == nullptr)
                    cout << "Directory not found.\n";
                else
                    current = next;
            }
        }
        else if (command == "ls") {
            current->listContents();
        }
        else {
            cout << "Unknown command. Type 'help'.\n";
        }
    }

    return 0;
}