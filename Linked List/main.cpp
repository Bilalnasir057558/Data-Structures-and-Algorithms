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
    /*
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

    */

    Node* slow = head;
    Node* fast = head;

    while(fast != nullptr && fast->next != nullptr) {
        slow = slow->next;
        fast = fast->next->next;
    }

    return slow;
}

Node* merge(Node* list1, Node* list2) {

    Node dummy(0);
    Node* tail = &dummy;

    while(list1 != nullptr && list2 != nullptr) {
        if(list1->data <= list2->data) {
            tail->next = list1;
            list1 = list1->next;
        } else {
            tail->next = list2;
            list2 = list2->next;
        }

        tail = tail->next;
    }
    

    if(list1 != nullptr) {
        tail->next = list1;
    } else {
        tail->next = list2;
    }

    tail = tail->next;
    

    return dummy.next;
}

bool hasCycle(Node *head) {
    
    /*
    // Using hash maps
    unordered_map<Node* , int> mp;

    Node* ptr = head;
    while(ptr != nullptr) {

        if(mp.find(ptr) != mp.end()) {
            return true;
        }

        mp[ptr]++;
    }

    return false;
    */

    // Optimal Approach 
    // Fast and slow pointer
    Node* slow = head;
    Node* fast = head;

    while(fast != nullptr && fast->next != nullptr) {

        if(slow == fast) {
            return true;
        }

        slow = slow->next;
        fast = fast->next->next;
    } 

    return false;

}

int main()
{
    Node *temp = new Node(1);
    cout << temp->data << endl;

    vector<int> v = {10, 20, 40};
    vector<int> w = {10, 30, 50};
    Node* head = convertArrayToLL(v);
    Node* head2 = convertArrayToLL(w);

    // Node* newHead = reverseList(head);
    // Node* middle = middleNode(head);
    Node* mergedHead = merge(head, head2);
    Node* ptr = mergedHead;

    while (ptr != nullptr)
    {
        cout << ptr->data << " ";
        ptr = ptr->next;
    }
    return 0;
}