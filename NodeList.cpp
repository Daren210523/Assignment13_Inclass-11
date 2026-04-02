#include <iostream>
#include <string>

using namespace std;

struct ListNode {
    int id;
    string name;
    ListNode* next;
};

class NodeList {
private:
    ListNode* head;
    int count;

public:
    NodeList() : head(nullptr), count(0) {}

    //Destructor
    ~NodeList() {
        while (head) {
            ListNode* temp = head;
            head = head->next;
            delete temp;
        }
    }

    //Copy Constructor
    NodeList(const NodeList& other) : head(nullptr), count(0) {
        if (!other.head) return;
        
        head = new ListNode{other.head->id, other.head->name, nullptr};
        ListNode* currNew = head;
        ListNode* currOld = other.head->next;
        count++;

        while (currOld) {
            currNew->next = new ListNode{currOld->id, currOld->name, nullptr};
            currNew = currNew->next;
            currOld = currOld->next;
            count++;
        }
    }

    //Assignment Operator
    NodeList& operator=(const NodeList& other) {
        if (this == &other) return *this; //Self-assignment check

        //Clear existing list
        while (head) {
            ListNode* temp = head;
            head = head->next;
            delete temp;
        }
        count = 0;

        //Copy new list
        if (!other.head) return *this;
        
        head = new ListNode{other.head->id, other.head->name, nullptr};
        ListNode* currNew = head;
        ListNode* currOld = other.head->next;
        count++;

        while (currOld) {
            currNew->next = new ListNode{currOld->id, currOld->name, nullptr};
            currNew = currNew->next;
            currOld = currOld->next;
            count++;
        }
        return *this;
    }

    void addNode(int id, string name) {
        ListNode* n = new ListNode{id, name, head};
        head = n;
        count++;
    }

    void removeNode(int id) {
        ListNode* prev = nullptr;
        ListNode* curr = head;
        while (curr && curr->id != id) {
            prev = curr;
            curr = curr->next;
        }
        if (!curr) return;
        if (prev) prev->next = curr->next;
        else head = curr->next;
        
        delete curr;
        count--;
    }

    void display() const {
        ListNode* curr = head;
        while (curr) {
            cout << "[" << curr->id << ": " << curr->name << "] -> ";
            curr = curr->next;
        }
        cout << "null" << endl;
    }
};