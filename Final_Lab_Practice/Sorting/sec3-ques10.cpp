
#include<iostream>
#include<iomanip>
using namespace std;

class Node {
public:
    int patientID;
    int waitingTime;
    Node* next;

    Node(int id, int time) {
        patientID = id;
        waitingTime = time;
        next = NULL;
    }
};

// Insert patient at the end
void insertEnd(Node*& head, int id, int time) {
    Node* newNode = new Node(id, time);

    if (head == NULL) {
        head = newNode;
        return;
    }

    Node* temp = head;

    while (temp->next != NULL) {
        temp = temp->next;
    }

    temp->next = newNode;
}

// Display linked list
void display(Node* head) {
    Node* temp = head;

    while (temp != NULL) {
        cout << temp->patientID << "("
             << temp->waitingTime << ") -> ";
        temp = temp->next;
    }

    cout << "NULL\n";
}

// Find middle and divide the linked list
void splitList(Node* head, Node*& first, Node*& second) {
    Node* slow = head;
    Node* fast = head->next;

    while (fast != NULL && fast->next != NULL) {
        slow = slow->next;
        fast = fast->next->next;
    }

    first = head;
    second = slow->next;
    slow->next = NULL;
}

// Merge two sorted linked lists
Node* merge(Node* first, Node* second) {
    if (first == NULL)
        return second;

    if (second == NULL)
        return first;

    Node* result = NULL;

    // Descending waiting time
    // Use >= to preserve original order for equal times
    if (first->waitingTime >= second->waitingTime) {
        result = first;
        result->next = merge(first->next, second);
    }
    else {
        result = second;
        result->next = merge(first, second->next);
    }

    return result;
}

// Recursive Merge Sort
Node* mergeSort(Node* head) {
    if (head == NULL || head->next == NULL) {
        return head;
    }

    Node* first;
    Node* second;

    splitList(head, first, second);

    first = mergeSort(first);
    second = mergeSort(second);

    return merge(first, second);
}

// Calculate total waiting time and patient count
void calculateStats(Node* head, int& count, int& total) {
    count = 0;
    total = 0;

    Node* temp = head;

    while (temp != NULL) {
        count++;
        total += temp->waitingTime;
        temp = temp->next;
    }
}

// Delete all remaining nodes
void deleteList(Node*& head) {
    while (head != NULL) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
}

int main() {
    Node* head = NULL;

    int n;
    cout << "Number of Patients: ";
    cin >> n;

    cout << "Patient ID Waiting Time\n";

    for (int i = 0; i < n; i++) {
        int id, time;
        cin >> id >> time;

        insertEnd(head, id, time);
    }

    cout << "\nOriginal Linked List:\n";
    display(head);

    // Sort the linked list
    head = mergeSort(head);

    cout << "\nSorted Appointment List:\n";
    display(head);

    int k;
    cout << "\nAvailable Appointments: ";
    cin >> k;

    // Select first K patients
    Node* selected = head;
    Node* remaining = head;

    int selectedCount = 0;
    int selectedTotal = 0;

    while (selectedCount < k && remaining != NULL) {
        selectedTotal += remaining->waitingTime;
        selectedCount++;

        remaining = remaining->next;
    }

    // Separate selected and remaining lists
    Node* temp = selected;

    if (temp != NULL) {
        for (int i = 1; i < selectedCount; i++) {
            temp = temp->next;
        }

        temp->next = NULL;
    }

    head = remaining;

    // Display selected patients
    cout << "\nSelected Patients:\n";

    temp = selected;
    while (temp != NULL) {
        cout << "Patient " << temp->patientID
             << " - " << temp->waitingTime
             << " minutes\n";

        temp = temp->next;
    }

    // Display remaining patients
    cout << "\nRemaining Waiting List:\n";
    display(head);

    // Selected average
    cout << fixed << setprecision(2);

    if (selectedCount > 0) {
        cout << "\nAverage Waiting Time of Selected Patients:\n"
             << (double)selectedTotal / selectedCount
             << " minutes\n";
    }

    // Remaining statistics
    int remainingCount, remainingTotal;

    calculateStats(head, remainingCount, remainingTotal);

    if (remainingCount > 0) {
        cout << "\nAverage Waiting Time of Remaining Patients:\n"
             << (double)remainingTotal / remainingCount
             << " minutes\n";

        // Since the list is sorted in descending order,
        // the first remaining patient has the longest waiting time.
        cout << "\nLongest Remaining Waiting Time:\n"
             << head->waitingTime << " minutes\n";
    }
    else {
        cout << "\nNo patients remaining.\n";
    }

    cout << "\nTotal Patients Accommodated: "
         << selectedCount << endl;

    cout << "Total Patients Remaining: "
         << remainingCount << endl;

    // Free allocated memory
    deleteList(selected);
    deleteList(head);

    return 0;
}
