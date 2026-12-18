#include<bits/stdc++.h>
using namespace std;

struct Node {
    int data;
    Node* next;

    Node(int val) {
        data = val;
        next = nullptr;
    }
};


Node* convertArrayToLL(vector<int>& arr) {
    Node* head = new Node(arr[0]);
    Node* temp = head;
    int count = 1;

    for(int i = 1; i < arr.size(); i++) {
        Node* ptr = new Node(arr[i]);
        count++;
        temp->next = ptr;
        temp = ptr;
    }

    cout<< "Count : " << count << endl;

    return head;
}   

int main() {
    Node* temp = new Node(5);
    cout<< temp->data << endl;

    vector<int> v = {1, 2, 3, 4};
    Node* head = convertArrayToLL(v);
    Node* ptr = head;

    while(ptr != nullptr) {
        cout<< ptr->data << " ";
        ptr = ptr->next;
    }
    return 0;
}