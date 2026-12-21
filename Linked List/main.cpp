#include <bits/stdc++.h>
using namespace std;

struct Node
{
    int data;
    Node *next;

    Node(int val)
    {
        data = val;
        next = nullptr;
    }
};

Node *convertArrayToLL(vector<int> &arr)
{
    Node *head = new Node(arr[0]);
    Node *temp = head;
    int count = 1;

    for (int i = 1; i < arr.size(); i++)
    {
        Node *ptr = new Node(arr[i]);
        count++;
        temp->next = ptr;
        temp = ptr;
    }

    cout << "Count : " << count << endl;

    return head;
}

Node *reverseList(Node *head)
{

    // empty or single element
    if (head == nullptr || head->next == nullptr)
    {
        return head;
    };

    Node* ptr = head;
    Node* newNext = nullptr;
    Node* newPrev = nullptr;
    while(ptr != nullptr) {
        newPrev = ptr->next;
        ptr->next = newNext;
        newNext = ptr;

        if(newPrev == nullptr) {
            head = ptr;
            return head;
        } else {
            ptr = newPrev;
        }
    }
    return nullptr;
}

Node* middleNode(Node* head) {
    int count = 0;

    Node* ptr = head;
    while(ptr != nullptr) {
        count++;
        ptr = ptr->next;
    }

    
    int nodeToReturn = count / 2;

    Node* temp = head;
    int nodeCount = 0;
    while(temp != nullptr) {
        if(nodeCount == nodeToReturn) {
            return temp;
        }
        nodeCount++;
        temp = temp->next;
    }

    return nullptr;  
}

int main()
{
    Node *temp = new Node(1);
    cout << temp->data << endl;

    vector<int> v = {1, 2, 3, 4, 5};
    Node *head = convertArrayToLL(v);
    // Node* newHead = reverseList(head);
    Node* middle = middleNode(head);
    Node *ptr = middle;

    while (ptr != nullptr)
    {
        cout << ptr->data << " ";
        ptr = ptr->next;
    }
    return 0;
}