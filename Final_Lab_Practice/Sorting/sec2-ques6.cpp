
#include <iostream>
using namespace std;

struct Bid {
    int bidderID;
    int amount;
};

int partitionCount = 0;

// Compare two bids according to ranking rules
// Higher amount comes first
// If amounts are equal, smaller bidder ID comes first

bool isHigher(Bid a, Bid b) {

    if (a.amount > b.amount) {
        return true;
    }
    else if (a.amount == b.amount && a.bidderID < b.bidderID) {
        return true;
    }

    return false;
}

// Lomuto Partition
int partition(Bid arr[], int low, int high) {

    Bid pivot = arr[high];

    int i = low - 1;

    for (int j = low; j < high; j++) {

        if (isHigher(arr[j], pivot)) {
            i++;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[i+1], arr[high]);
    return i + 1;
}

// Quick Sort in descending ranking order
void quickSort(Bid arr[], int low, int high) {

    if (low < high) {

        int pivotIndex = partition(arr, low, high);

        quickSort(arr, low, pivotIndex - 1);
        quickSort(arr, pivotIndex + 1, high);
    }
}

// Quickselect
// K is the required rank (1-based)

int quickSelect(Bid arr[], int low, int high, int K) {

    if (low <= high) {

        int pivotIndex = partition(arr, low, high);

        partitionCount++;

        // Convert pivot index into its rank
        int rank = pivotIndex + 1;

        if (rank == K) {
            return pivotIndex;
        }

        else if (K < rank) {
            return quickSelect(arr, low, pivotIndex - 1, K);
        }

        else {
            return quickSelect(arr, pivotIndex + 1, high, K);
        }
    }

    return -1;
}

int main() {

    int n;

    cout << "Number of Bidders: ";
    cin >> n;

    Bid arr[1000];
    Bid original[1000];

    cout << "Bidder ID Amount" << endl;

    for (int i = 0; i < n; i++) {

        cin >> arr[i].bidderID >> arr[i].amount;

        // Preserve original unsorted records
        original[i] = arr[i];
    }

    // Part A: Quick Sort

    quickSort(arr, 0, n - 1);

    cout << "\nAuction Leaderboard:" << endl;
    cout << "Rank Bidder ID Amount" << endl;

    for (int i = 0; i < n; i++) {

        cout << i + 1 << " "
             << arr[i].bidderID << " "
             << arr[i].amount << endl;
    }

    cout << "Highest Bid: " << arr[0].amount << endl;
    cout << "Winning Bidder: " << arr[0].bidderID << endl;

    // Part B: Quickselect

    int K;

    cout << "\nRequired Rank: ";
    cin >> K;

    partitionCount = 0;

    int index = quickSelect(original, 0, n - 1, K);

    cout << "\nQuickselect Result:" << endl;
    cout << "Required Rank: " << K << endl;

    if (index != -1) {

        cout << "Bidder ID: "
             << original[index].bidderID << endl;

        cout << "Bidding Amount: "
             << original[index].amount << endl;
    }

    cout << "Partition Operations: "
         << partitionCount << endl;

    return 0;
}
