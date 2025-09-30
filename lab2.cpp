#include <iostream>
#include <string>
using namespace std;

struct User{
    string username;
    string password;
    string role;
    User *next;


    User(const string& u, const string& p, const string& r = "viewer"){
        username = u;
        password = p;
        role = r;
        next = nullptr;
    }
};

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

bool authorize(User *head, const string& username, const string& action){
    User *userNode = findUser(head, username);
    if(userNode == nullptr){
        return false;
    }
    
    string role = userNode-> role;

    if(role == "admin"){
        return true;
    }

    if(role == "editor"){
        if(action == "view" || action == "edit" || action == "create"){
            return true;
        }
    }

    if(role == "viewer"){
        if(action == "view"){
            return true;
        }
    }

    return false;

}