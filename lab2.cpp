#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct User{
    string username;
    string password;
    vector<string> permissions;
    User *next;

//constructor now initalizes permissions and defualts "view" if none provided
    User(const string& u, const string& p, const vector<string>& perm = {"view"}){
        username = u;
        password = p;
        permissions = perm;
        next = nullptr;
    }
};

bool insertUser(User*& head, const string& username, const string& password, const vector<string>& perm = {"view"}){
    // 1. Handle the empty list case.
    if (head == nullptr) {
        head = new User(username, password, perm);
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
    current->next = new User(username, password, perm);
    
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

//checks if a user is authorized to perform a specific action
bool authorize(User *head, const string& username, const string& action){
    User *userNode = findUser(head, username);
    if(userNode == nullptr){
        return false; //user does not exist
    }

    if(userNode->permissions.empty()){
        return false; //No permissions assigned, all actions denied
    }

    for(const string& perm : userNode->permissions){
        if(perm == action){
            return true; //action is allowed
        }
    }

    return false;

}

//testing authorization
int main() {
  
    // Write code here to test your implementation
    User *head = nullptr;

    insertUser(head,"Bill","Pass123",{"view"});
    insertUser(head,"Jill","Pass1234",{});
    insertUser(head,"Alice","Pass1235",{"view", "edit"});
    insertUser(head,"James","Pass1232",{"create", "edit", "view"});
    
    cout<< "Authorization Tests";

    cout<<"Alice is trying to 'edit': "<< (authorize(head, "Alice", "edit") ? "Allowed" : "Denied") <<endl;
    cout<<"Bill is trying to 'create': "<< (authorize(head, "Bill", "create") ? "Allowed" : "Denied") <<endl;
    cout<<"Jill is trying to 'edit': "<< (authorize(head, "Jill", "edit") ? "Allowed" : "Denied") <<endl;
    cout<<"James is trying to 'create': "<< (authorize(head, "James", "create") ? "Allowed" : "Denied") <<endl;

    return 0;

}
