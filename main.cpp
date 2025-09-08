#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
using namespace std;

// Structure for time (hours and minutes)
struct Time {
    int hours, minutes;
    // Convert time to minutes for calculations
    int toMinutes() const { return hours * 60 + minutes; }
};

// Structure for train schedule
struct Train {
    int trainNumber;
    string destination;
    int distance;
    Time departure;
    Time arrival;
    int travelTime; // in minutes
};

// Structure for television
struct Television {
    string manufacturer;
    int screenSize; // in inches
    int price;     // in UAH

    // Member function to sort televisions by screen size (ascending) and price (descending)
    static void sortTelevisions(vector<Television>& tvs) {
        int n = tvs.size();

        // Shell Sort by screen size (ascending)
        for (int gap = n / 2; gap > 0; gap /= 2) {
            for (int i = gap; i < n; i++) {
                Television temp = tvs[i];
                int j;
                for (j = i; j >= gap && tvs[j - gap].screenSize > temp.screenSize; j -= gap) {
                    tvs[j] = tvs[j - gap];
                }
                tvs[j] = temp;
            }
        }

        // Gnome Sort by price (descending) within each screen size group
        int start = 0;
        for (int i = 1; i <= n; i++) {
            if (i == n || tvs[i].screenSize != tvs[start].screenSize) {
                // Gnome Sort for the range [start, i-1]
                int pos = start;
                while (pos <= i - 1) {
                    if (pos == start || tvs[pos].price <= tvs[pos - 1].price) {
                        pos++;
                    } else {
                        swap(tvs[pos], tvs[pos - 1]);
                        pos--;
                    }
                }
                start = i;
            }
        }
    }
};

// Function to calculate travel time in minutes
int calculateTravelTime(const Time& departure, const Time& arrival) {
    int depMinutes = departure.toMinutes();
    int arrMinutes = arrival.toMinutes();
    // Handle cases where arrival is on the next day
    int diff = arrMinutes - depMinutes;
    if (diff < 0) diff += 24 * 60;
    return diff;
}

// Quick Sort for trains by travel time (descending)
void quickSort(vector<Train>& trains, int low, int high) {
    if (low < high) {
        // Partition
        int pivot = trains[high].travelTime;
        int i = low - 1;
        for (int j = low; j < high; j++) {
            if (trains[j].travelTime >= pivot ) {
                i++;
                swap(trains[i], trains[j]);
            }
        }
        swap(trains[i + 1], trains[high]);
        int pi = i + 1;

        // Recursive calls
        quickSort(trains, low, pi - 1);
        quickSort(trains, pi + 1, high);
    }
}

// Generate random train data
void generateTrainData(vector<Train>& trains) {
    string destinations[] = {"Kyiv", "Lviv", "Odesa", "Kharkiv", "Dnipro"};
    for (int i = 0; i < trains.size(); i++) {
        trains[i].trainNumber = 100 + rand() % 900; // Train number: 100-999
        trains[i].destination = destinations[rand() % 5];
        trains[i].distance = 100 + rand() % 901; // Distance: 100-1000 km
        trains[i].departure.hours = rand() % 24; // Departure hour: 0-23
        trains[i].departure.minutes = rand() % 60; // Departure minute: 0-59
        // Arrival time: departure + 1 to 12 hours
        int travelHours = 1 + rand() % 12;
        int travelMinutes = rand() % 60;
        int totalMinutes = trains[i].departure.toMinutes() + travelHours * 60 + travelMinutes;
        trains[i].arrival.hours = (totalMinutes / 60) % 24;
        trains[i].arrival.minutes = totalMinutes % 60;
        trains[i].travelTime = calculateTravelTime(trains[i].departure, trains[i].arrival);
    }
}

// Generate random television data
void generateTelevisionData(vector<Television>& tvs) {
    string manufacturers[] = {"Samsung", "LG", "Sony", "TCL", "Philips"};
    int screenSizes[] = {32, 45, 60};
    for (int i = 0; i < tvs.size(); i++) {
        tvs[i].manufacturer = manufacturers[rand() % 5];
        tvs[i].screenSize = screenSizes[rand() % 3];
        tvs[i].price = 5000 + rand() % 45001; // Price: 5000-50000 UAH
    }
}

string formatTime(int hours, int minutes) {
    string result;
    if (hours < 10) result += "0";
    result += to_string(hours) + ":";
    if (minutes < 10) result += "0";
    result += to_string(minutes);
    return result;
}


int main() {
    // Initialize random seed
    srand(static_cast<unsigned>(time(nullptr)));

    // Task 1: Train Schedule
    int n = 5 + rand() % 6; // Random number of trains: 5-10
    vector<Train> trains(n);
    generateTrainData(trains);

    // Output generated train data
    cout << "Generated train data:\n";
    for (const auto& train : trains) {
        cout << "Train " << train.trainNumber << ": " << train.destination
             << ", Distance: " << train.distance << " km, Departure: "
             << formatTime(train.departure.hours, train.departure.minutes)
             // << train.departure.hours << ":" << train.departure.minutes
             << ", Arrival: " << train.arrival.hours << ":" << train.arrival.minutes
             << ", Travel time: " << train.travelTime << " minutes\n";
    }

    // a) Find train with longest travel time
    int maxTime = -1, maxIndex = -1;
    for (int i = 0; i < n; i++) {
        if (trains[i].travelTime > maxTime) {
            maxTime = trains[i].travelTime;
            maxIndex = i;
        }
    }
    cout << "\nTrain with longest travel time:\n";
    cout << "Train number: " << trains[maxIndex].trainNumber << ", Destination: "
         << trains[maxIndex].destination << ", Travel time: " << trains[maxIndex].travelTime << " minutes\n";

    // b) Quick Sort to find train with max travel time
    quickSort(trains, 0, n - 1);
    cout << "\nAfter Quick Sort (longest travel time):\n";
    cout << "Train number: " << trains[0].trainNumber << ", Destination: "
         << trains[0].destination << ", Travel time: " << trains[0].travelTime << " minutes\n";

    // Task 2: Televisions
    int m = 5 + rand() % 6; // Random number of televisions: 5-10
    vector<Television> tvs(m);
    generateTelevisionData(tvs);

    // Output generated television data
    cout << "\nGenerated television data:\n";
    for (const auto& tv : tvs) {
        cout << "Manufacturer: " << tv.manufacturer << ", Screen size: " << tv.screenSize
             << " inches, Price: " << tv.price << " UAH\n";
    }

    // Sort televisions using the member function
    Television::sortTelevisions(tvs);

    // Output sorted televisions
    cout << "\nSorted televisions (by screen size ascending, price descending):\n";
    for (const auto& tv : tvs) {
        cout << "Manufacturer: " << tv.manufacturer << ", Screen size: " << tv.screenSize
             << " inches, Price: " << tv.price << " UAH\n";
    }

    return 0;
}