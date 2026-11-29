
#include<iostream>
#include<iomanip>
#include<string>
using namespace std;

struct Passenger {
    int ID;
    string name;
    int departure;
    string ticketClass;
};

// Checks which passenger should come first
bool comesFirst(Passenger a, Passenger b) {

    if(a.departure < b.departure) {
        return true;
    }

    else if(a.departure == b.departure) {

        if(a.ticketClass == "Business" &&
           b.ticketClass == "Economy") {
            return true;
        }
    }

    return false;
}

// Merge function
void merge(Passenger arr[], int low, int mid, int high) {

    int n1 = mid - low + 1;
    int n2 = high - mid;

    Passenger L1[n1], L2[n2];

    for(int i=0; i<n1; i++) {
        L1[i] = arr[low+i];
    }

    for(int i=0; i<n2; i++) {
        L2[i] = arr[mid+1+i];
    }

    int i=0, j=0, k=low;

    while(i<n1 && j<n2) {

        if(comesFirst(L1[i], L2[j])) {
            arr[k++] = L1[i++];
        }

        else if(comesFirst(L2[j], L1[i])) {
            arr[k++] = L2[j++];
        }

        else {
            // Equal priority: preserve original order
            arr[k++] = L1[i++];
        }
    }

    while(i<n1) {
        arr[k++] = L1[i++];
    }

    while(j<n2) {
        arr[k++] = L2[j++];
    }
}

// Merge Sort
void mergeSort(Passenger arr[], int low, int high) {

    if(low < high) {

        int mid = low + (high-low)/2;

        mergeSort(arr, low, mid);
        mergeSort(arr, mid+1, high);

        merge(arr, low, mid, high);
    }
}

// Display sorted reservations
void display(Passenger arr[], int n) {

    cout << "\nSorted Passenger Reservations:" << endl;

    for(int i=0; i<n; i++) {

        cout << arr[i].ID << " "
             << arr[i].name << " "
             << setw(4) << setfill('0') << arr[i].departure
             << " " << arr[i].ticketClass << endl;
    }

    cout << setfill(' ');
}

// Boarding Schedule
void boardingSchedule(Passenger arr[], int n, int start, int end) {

    int totalPassengers = 0;

    int busiestTime = -1;
    int maxPassengers = 0;

    cout << "\nBoarding Schedule:" << endl;

    int i=0;

    while(i<n) {

        // Ignore passengers outside the range
        if(arr[i].departure < start || arr[i].departure > end) {
            i++;
            continue;
        }

        int currentTime = arr[i].departure;

        int business = 0;
        int economy = 0;

        int count = 0;

        cout << "\nDeparture Time: "
             << setw(4) << setfill('0') << currentTime
             << setfill(' ') << endl;

        cout << "Passengers: ";

        // Group passengers with identical departure times
        while(i<n && arr[i].departure == currentTime) {

            cout << arr[i].name << " ";

            if(arr[i].ticketClass == "Business") {
                business++;
            }
            else {
                economy++;
            }

            count++;
            totalPassengers++;
            i++;
        }

        cout << "\nBusiness Class: " << business << endl;
        cout << "Economy Class: " << economy << endl;

        // Update busiest departure time
        // Strictly greater preserves earlier time in a tie
        if(count > maxPassengers) {
            maxPassengers = count;
            busiestTime = currentTime;
        }
    }

    cout << "\nTotal Passengers Within Time Range: "
         << totalPassengers << endl;

    if(maxPassengers > 0) {

        cout << "Busiest Departure Time: "
             << setw(4) << setfill('0') << busiestTime
             << setfill(' ') << endl;

        cout << "Total Passengers: " << maxPassengers << endl;
    }
    else {
        cout << "No passengers found in the given range." << endl;
    }
}

int main() {

    int n;

    cout << "Number of Passengers: ";
    cin >> n;

    Passenger arr[100];

    cout << "ID Name Departure Class" << endl;

    for(int i=0; i<n; i++) {

        cin >> arr[i].ID
            >> arr[i].name
            >> arr[i].departure
            >> arr[i].ticketClass;
    }

    // Part A: Merge Sort
    mergeSort(arr, 0, n-1);

    display(arr, n);

    // Part B: Boarding Schedule
    int start, end;

    cout << "\nDeparture Time Range: ";
    cin >> start >> end;

    boardingSchedule(arr, n, start, end);

    return 0;
}
