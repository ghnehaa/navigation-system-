#include <bits/stdc++.h>
using namespace std;

class City {
public:
    int code;
    string name;
    int popularity;

    City() {}
    City(int c, string n, int p) {
        code = c;
        name = n;
        popularity = p;
    }
};

class TravelSystem {
private:
    vector<City> cities;
    unordered_map<int, vector<pair<int, int>>> adj;
    int cityCount;

public:
    TravelSystem() {
        cityCount = 0;
    }

    bool cityExists(int code) {
        for (auto &c : cities)
            if (c.code == code) return true;
        return false;
    }

    string getCityName(int code) {
        for (auto &c : cities)
            if (c.code == code) return c.name;
        return "Unknown";
    }

    void addCity() {
        int code, popularity;
        string name;
        cout << "\nEnter city code: ";
        cin >> code;
        if (cityExists(code)) {
            cout << "City with this code already exists!\n";
            return;
        }
        cout << "Enter city name: ";
        cin.ignore();
        getline(cin, name);
        cout << "Enter popularity score: ";
        cin >> popularity;
        cities.push_back(City(code, name, popularity));
        cityCount++;
        cout << "City added successfully!\n";
    }

    void deleteCity() {
        if (cities.empty()) {
            cout << "No cities to delete.\n";
            return;
        }
        int code;
        cout << "\nEnter city code to delete: ";
        cin >> code;
        bool found = false;
        for (int i = 0; i < cities.size(); i++) {
            if (cities[i].code == code) {
                cities.erase(cities.begin() + i);
                adj.erase(code);
                found = true;
                break;
            }
        }
        for (auto &c : adj) {
            auto &roads = c.second;
            roads.erase(remove_if(roads.begin(), roads.end(),
                                  [code](const pair<int, int> &p) { return p.first == code; }),
                        roads.end());
        }
        if (found) {
            cityCount--;
            cout << "City deleted successfully!\n";
        } else {
            cout << "City not found!\n";
        }
    }

    void addRoad() {
        if (cityCount < 2) {
            cout << "\nAt least 2 cities are needed to add a road.\n";
            return;
        }
        int code1, code2, distance;
        cout << "\nEnter source city code: ";
        cin >> code1;
        cout << "Enter destination city code: ";
        cin >> code2;
        cout << "Enter distance between them: ";
        cin >> distance;
        if (!cityExists(code1) || !cityExists(code2)) {
            cout << "One or both city codes are invalid!\n";
            return;
        }
        adj[code1].push_back({code2, distance});
        adj[code2].push_back({code1, distance});
        cout << "Road added successfully!\n";
    }

    void displayMap() {
        cout << "\n========== CITY MAP ==========\n";
        if (cities.empty()) {
            cout << "No cities added yet.\n";
            return;
        }
        cout << "\nCities:\n";
        for (auto &c : cities) {
            cout << "Code: " << c.code << " | Name: " << c.name
                 << " | Popularity: " << c.popularity << endl;
        }
        cout << "\nRoads:\n";
        if (adj.empty()) {
            cout << "No roads added yet.\n";
        } else {
            for (auto &c : adj) {
                cout << "From " << getCityName(c.first) << " → ";
                for (auto &road : c.second) {
                    cout << getCityName(road.first) << "(" << road.second << " km), ";
                }
                cout << endl;
            }
        }
        cout << "=================================\n";
    }

    void DFSUtil(int cityCode, unordered_set<int> &visited) {
        visited.insert(cityCode);
        cout << getCityName(cityCode) << " ";
        for (auto &neighbor : adj[cityCode]) {
            if (visited.find(neighbor.first) == visited.end()) {
                DFSUtil(neighbor.first, visited);
            }
        }
    }

    void DFS(int startCode) {
        if (!cityExists(startCode)) {
            cout << "Invalid city code!\n";
            return;
        }
        unordered_set<int> visited;
        cout << "DFS Traversal: ";
        DFSUtil(startCode, visited);
        cout << endl;
    }

    void BFS(int startCode) {
        if (!cityExists(startCode)) {
            cout << "Invalid city code!\n";
            return;
        }
        unordered_set<int> visited;
        queue<int> q;
        q.push(startCode);
        visited.insert(startCode);
        cout << "BFS Traversal: ";
        while (!q.empty()) {
            int curr = q.front();
            q.pop();
            cout << getCityName(curr) << " ";
            for (auto &neighbor : adj[curr]) {
                if (visited.find(neighbor.first) == visited.end()) {
                    q.push(neighbor.first);
                    visited.insert(neighbor.first);
                }
            }
        }
        cout << endl;
    }

    void countRoads() {
        int total = 0;
        for (auto &c : adj) {
            total += c.second.size();
        }
        cout << "Total roads in the map: " << total / 2 << endl;
    }

    void showSortedCities() {
        if (cities.empty()) {
            cout << "No cities added yet.\n";
            return;
        }
        vector<City> temp = cities;
        sort(temp.begin(), temp.end(), [](City &a, City &b) {
            return a.name < b.name;
        });
        cout << "\nCities in alphabetical order:\n";
        for (auto &c : temp) {
            cout << c.name << " (Code: " << c.code << ", Popularity: " << c.popularity << ")\n";
        }
    }
};

int main() {
    TravelSystem ts;
    int choice;

    while (true) {
        cout << "\n========= TRAVEL NAVIGATION SYSTEM =========\n";
        cout << "1. Add City\n";
        cout << "2. Delete City\n";
        cout << "3. Add Road\n";
        cout << "4. Display Map\n";
        cout << "5. DFS Traversal\n";
        cout << "6. BFS Traversal\n";
        cout << "7. Count Total Roads\n";
        cout << "8. Show Cities in Sorted Order\n";
        cout << "9. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            ts.addCity();
            break;
        case 2:
            ts.deleteCity();
            break;
        case 3:
            ts.addRoad();
            break;
        case 4:
            ts.displayMap();
            break;
        case 5: {
            int start;
            cout << "Enter starting city code: ";
            cin >> start;
            ts.DFS(start);
            break;
        }
        case 6: {
            int start;
            cout << "Enter starting city code: ";
            cin >> start;
            ts.BFS(start);
            break;
        }
        case 7:
            ts.countRoads();
            break;
        case 8:
            ts.showSortedCities();
            break;
        case 9:
            cout << "Exiting...\n";
            return 0;
        default:
            cout << "Invalid choice!\n";
        }
    }
    return 0;
}
