#include <iostream>
#include <queue>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;

// ---------------- VEHICLE ----------------
struct Vehicle {
    int id;
    string type;
    int priority;
    int weight;

    Vehicle(int i, string t, int p, int w) {
        id = i;
        type = t;
        priority = p;
        weight = w;
    }
};

// Priority Comparator
struct Compare {
    bool operator()(Vehicle a, Vehicle b) {
        return a.priority < b.priority;
    }
};

// ---------------- LANE ----------------
class Lane {
public:
    string name;
    queue<Vehicle> normal;
    priority_queue<Vehicle, vector<Vehicle>, Compare> priorityQ;

    int waitingTime = 0;
    int passed = 0;

    Lane(string n) { name = n; }

    void addVehicle(Vehicle v) {
        if (v.priority > 1) {
            priorityQ.push(v);
            cout << "🚑 Priority Vehicle " << v.id << " added to " << name << endl;
        } else {
            normal.push(v);
            cout << "🚗 Vehicle " << v.id << " added to " << name << endl;
        }
    }

    int size() {
        return normal.size() + priorityQ.size();
    }

    int totalWeight() {
        int sum = 0;
        queue<Vehicle> temp = normal;
        while (!temp.empty()) {
            sum += temp.front().weight;
            temp.pop();
        }
        priority_queue<Vehicle, vector<Vehicle>, Compare> tempP = priorityQ;
        while (!tempP.empty()) {
            sum += tempP.top().weight;
            tempP.pop();
        }
        return sum;
    }

    void passVehicle() {
        if (!priorityQ.empty()) {
            cout << "🚑 Passed: " << priorityQ.top().type << " ID:" << priorityQ.top().id << endl;
            priorityQ.pop();
        } else if (!normal.empty()) {
            cout << "🚗 Passed: " << normal.front().type << " ID:" << normal.front().id << endl;
            normal.pop();
        }
        passed++;
    }
};

// ---------------- SYSTEM ----------------
class TrafficSystem {
private:
    vector<Lane> lanes;
    int idCounter;

public:
    TrafficSystem() {
        lanes.push_back(Lane("North"));
        lanes.push_back(Lane("South"));
        lanes.push_back(Lane("East"));
        lanes.push_back(Lane("West"));
        idCounter = 1;
    }

    int getPriority(string type) {
        if (type == "Ambulance") return 5;
        if (type == "Fire") return 4;
        return 1;
    }

    int getWeight(string type) {
        if (type == "Bike") return 1;
        if (type == "Car") return 2;
        if (type == "Bus") return 3;
        if (type == "Truck") return 4;
        if (type == "Ambulance") return 10;
        return 2;
    }

    void addVehicle(int lane, string type) {
        int p = getPriority(type);
        int w = getWeight(type);
        lanes[lane].addVehicle(Vehicle(idCounter++, type, p, w));
    }

    // Emergency override
    int emergencyLane() {
        for (int i = 0; i < lanes.size(); i++) {
            if (!lanes[i].priorityQ.empty()) return i;
        }
        return -1;
    }

    int selectLane() {
        int eLane = emergencyLane();
        if (eLane != -1) return eLane;

        int best = 0;
        double maxScore = -1;

        for (int i = 0; i < lanes.size(); i++) {
            double score = lanes[i].totalWeight() + lanes[i].waitingTime * 2;
            if (score > maxScore) {
                maxScore = score;
                best = i;
            }
        }
        return best;
    }

    void control() {
        int laneIndex = selectLane();
        Lane &lane = lanes[laneIndex];

        cout << "\n🚦 GREEN: " << lane.name << endl;

        int greenTime = min(6, 2 + lane.size()/2);

        for (int i = 0; i < greenTime; i++) {
            if (lane.size() > 0)
                lane.passVehicle();
        }

        for (int i = 0; i < lanes.size(); i++) {
            if (i == laneIndex) lanes[i].waitingTime = 0;
            else lanes[i].waitingTime++;
        }
    }void display() {
        cout << "\n=== STATUS ===\n";
        for (auto &l : lanes) {
            cout << l.name << " | Vehicles: " << l.size()
                 << " | Waiting: " << l.waitingTime << endl;
        }
    }

    void stats() {
        cout << "\n=== STATISTICS ===\n";
        for (auto &l : lanes) {
            cout << l.name << " passed: " << l.passed << endl;
        }
    }

    // Search vehicle
    void search(int id) {
        for (auto &l : lanes) {
            queue<Vehicle> temp = l.normal;
            while (!temp.empty()) {
                if (temp.front().id == id) {
                    cout << "Found in " << l.name << endl;
                    return;
                }
                temp.pop();
            }
        }
        cout << "Vehicle not found\n";
    }

    // Simulation mode
    void simulate(int rounds) {
        string types[] = {"Car","Bike","Bus","Truck","Ambulance"};

        for (int i = 0; i < rounds; i++) {
            int lane = rand() % 4;
            string type = types[rand() % 5];
            addVehicle(lane, type);
            control();
        }
    }
};

// ---------------- MAIN ----------------
int main() {
    srand(time(0));
    TrafficSystem sys;

    int choice;

    while (true) {
        cout << "\n===========SMART TRAFFIC CONTROL MENU============\n 1.Add vehicle\n 2.Control traffic\n 3.Display\n 4.State\n 5.Search\n 6.Simulate\n 7.Exit\n";
        cin >> choice;

        if (choice == 1) {
            int lane; string type;
            cout << "Lane(0-north, 1-south, 2-east ,3-west): ";
            cin >> lane;
            cout << "Type(Car, bike ,bus,Ambulance, fire ): ";
            cin >> type;
            sys.addVehicle(lane, type);
        }
        else if (choice == 2) sys.control();
        else if (choice == 3) sys.display();
        else if (choice == 4) sys.stats();
        else if (choice == 5) {
            int id; cin >> id;
            sys.search(id);
        }
        else if (choice == 6) sys.simulate(5);
        else break;
    }
} 
