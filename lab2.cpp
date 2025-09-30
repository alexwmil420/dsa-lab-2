#include <iostream>
#include <string>
using namespace std;

struct User{
    string username;
    string password;
    string role;
    User *next;

    //constructor initalizes username, password and role
    //Defaut user set to  "viewer" if not specified 
    User(const string& u, const string& p, const string& r = "viewer"){
        username = u;
        password = p;
        role = r;
        next = nullptr;
    }
};

//role added to insertUser
bool insertUser(User*& head, const string& username, const string& password, const string& role = "viewer"){
    // 1. Handle the empty list case.
    if (head == nullptr) {
        head = new User(username, password, role);
        return true;
    }

    // 2. Traverse the list to check for duplicates and find the last node.
    User* current = head;
    while (current->next != nullptr) {
        if (current->username == username) {
            // Found a duplicate, return false.
            return false;
        }
        // Move to the next node.
        current = current->next;
    }
    
    // 3. After the loop, 'current' is the last node.
    // Check the last node itself for a duplicate.
    if (current->username == username) {
        return false;
    }

    // 4. No duplicates found; create and insert the new node at the end.
    current->next = new User(username, password, role);
    
    // 5. Indicate successful insertion.
    return true;

}

// Returns pointer to the node with matching username; otherwise nullptr.
User* findUser(User* head, const string& username) {
    // TODO: implement
    User* current = head;
    while(current!= nullptr)
    {
        if(current->username == username)
        {
            return current;
        }

        current = current->next;
    }
    return nullptr;
}

//checks to see if the user is authorized to perform specific tasks
bool authorize(User *head, const string& username, const string& action){
    User *userNode = findUser(head, username);
    if(userNode == nullptr){
        return false;
    }
    
    string role = userNode-> role;
      
    if(role == "admin"){
        return true; //admin allowed to perorm any action
    }

    if(role == "editor"){
        if(action == "view" || action == "edit" || action == "create"){
            return true; //editor allowed to view, edit, and create
        }
    }

    if(role == "viewer"){
        if(action == "view"){
            return true; //viewers only allowed to view
        }
    }

    return false;

}

int main() {
    User *head = nullptr;

    // Insert users with different roles
    insertUser(head, "Bill", "Pass123", "viewer");
    insertUser(head, "Jill", "Pass1234", "viewer");
    insertUser(head, "Alice", "Pass1235", "editor");
    insertUser(head, "James", "Pass1232", "admin");
    
    cout << "Role-Based Authorization Tests" << endl;

    // Test cases
    cout << "Alice is trying to 'edit': " 
         << (authorize(head, "Alice", "edit") ? "Allowed" : "Denied") << endl;
    cout << "Bill is trying to 'create': " 
         << (authorize(head, "Bill", "create") ? "Allowed" : "Denied") << endl;
    cout << "Jill is trying to 'edit': " 
         << (authorize(head, "Jill", "edit") ? "Allowed" : "Denied") << endl;
    cout << "James is trying to 'create': " 
         << (authorize(head, "James", "create") ? "Allowed" : "Denied") << endl;

    return 0;
}