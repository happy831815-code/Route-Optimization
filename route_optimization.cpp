#include <iostream>
#include <vector>
#include <queue>
#include <limits>
#include <iomanip>
#include <string>

using namespace std;

class RouteOptimizationSystem {
private:
    int numLocations;
    vector<string> locationNames;
    vector<vector<pair<int, int>>> graph; 
    // pair<neighbor, distance>

public:
    RouteOptimizationSystem(int n) {
        numLocations = n;
        locationNames.resize(n);
        graph.resize(n);
    }

    void setLocationName(int index, const string& name) {
        if (index >= 0 && index < numLocations) {
            locationNames[index] = name;
        }
    }

    void addRoad(int source, int destination, int distance) {
        if (source >= 0 && source < numLocations && destination >= 0 && destination < numLocations) {
            graph[source].push_back({destination, distance});
            graph[destination].push_back({source, distance}); // Undirected graph
        }
    }

    void displayLocations() {
        cout << "\n========= AVAILABLE LOCATIONS =========\n";
        for (int i = 0; i < numLocations; i++) {
            cout << i << " -> " << locationNames[i] << endl;
        }
        cout << "=======================================\n";
    }

    void displayGraph() {
        cout << "\n========= ROAD NETWORK =========\n";
        for (int i = 0; i < numLocations; i++) {
            cout << locationNames[i] << " -> ";
            for (auto edge : graph[i]) {
                cout << "(" << locationNames[edge.first] << ", " << edge.second << " km) ";
            }
            cout << endl;
        }
        cout << "================================\n";
    }

    void findShortestPath(int source, int destination) {
        vector<int> distance(numLocations, numeric_limits<int>::max());
        vector<int> parent(numLocations, -1);
        vector<bool> visited(numLocations, false);

        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

        distance[source] = 0;
        pq.push({0, source});

        while (!pq.empty()) {
            int currentDistance = pq.top().first;
            int currentNode = pq.top().second;
            pq.pop();

            if (visited[currentNode]) {
                continue;
            }

            visited[currentNode] = true;

            for (auto neighbor : graph[currentNode]) {
                int nextNode = neighbor.first;
                int edgeWeight = neighbor.second;

                if (!visited[nextNode] && currentDistance + edgeWeight < distance[nextNode]) {
                    distance[nextNode] = currentDistance + edgeWeight;
                    parent[nextNode] = currentNode;
                    pq.push({distance[nextNode], nextNode});
                }
            }
        }

        if (distance[destination] == numeric_limits<int>::max()) {
            cout << "\nNo path exists between " << locationNames[source]
                 << " and " << locationNames[destination] << ".\n";
            return;
        }

        vector<int> path;
        for (int v = destination; v != -1; v = parent[v]) {
            path.push_back(v);
        }

        cout << "\n========= OPTIMIZED ROUTE =========\n";
        cout << "Source      : " << locationNames[source] << endl;
        cout << "Destination : " << locationNames[destination] << endl;
        cout << "Minimum Distance: " << distance[destination] << " km\n";
        cout << "Best Route  : ";

        for (int i = path.size() - 1; i >= 0; i--) {
            cout << locationNames[path[i]];
            if (i != 0) {
                cout << " -> ";
            }
        }

        cout << "\n===================================\n";
    }

    void showAllShortestPathsFromSource(int source) {
        vector<int> distance(numLocations, numeric_limits<int>::max());
        vector<int> parent(numLocations, -1);
        vector<bool> visited(numLocations, false);

        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

        distance[source] = 0;
        pq.push({0, source});

        while (!pq.empty()) {
            int currentDistance = pq.top().first;
            int currentNode = pq.top().second;
            pq.pop();

            if (visited[currentNode]) {
                continue;
            }

            visited[currentNode] = true;

            for (auto neighbor : graph[currentNode]) {
                int nextNode = neighbor.first;
                int edgeWeight = neighbor.second;

                if (!visited[nextNode] && currentDistance + edgeWeight < distance[nextNode]) {
                    distance[nextNode] = currentDistance + edgeWeight;
                    parent[nextNode] = currentNode;
                    pq.push({distance[nextNode], nextNode});
                }
            }
        }

        cout << "\n===== SHORTEST DISTANCE FROM " << locationNames[source] << " =====\n";
        for (int i = 0; i < numLocations; i++) {
            cout << setw(15) << left << locationNames[i] << " : ";
            if (distance[i] == numeric_limits<int>::max()) {
                cout << "No Path\n";
            } else {
                cout << distance[i] << " km\n";
            }
        }
        cout << "====================================================\n";
    }
};

int main() {
    int choice;
    
    // Predefined sample map
    RouteOptimizationSystem system(6);

    system.setLocationName(0, "Delhi");
    system.setLocationName(1, "Chandigarh");
    system.setLocationName(2, "Ludhiana");
    system.setLocationName(3, "Amritsar");
    system.setLocationName(4, "Patiala");
    system.setLocationName(5, "Jalandhar");

    system.addRoad(0, 1, 250); // Delhi - Chandigarh
    system.addRoad(0, 4, 220); // Delhi - Patiala
    system.addRoad(1, 2, 100); // Chandigarh - Ludhiana
    system.addRoad(1, 4, 70);  // Chandigarh - Patiala
    system.addRoad(2, 5, 60);  // Ludhiana - Jalandhar
    system.addRoad(5, 3, 80);  // Jalandhar - Amritsar
    system.addRoad(4, 2, 90);  // Patiala - Ludhiana
    system.addRoad(2, 3, 140); // Ludhiana - Amritsar

    do {
        cout << "\n\n========== ROUTE OPTIMIZATION SYSTEM ==========\n";
        cout << "1. Display Locations\n";
        cout << "2. Display Road Network\n";
        cout << "3. Find Shortest Route Between Two Locations\n";
        cout << "4. Show Shortest Distance From One Source To All Locations\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                system.displayLocations();
                break;

            case 2:
                system.displayGraph();
                break;

            case 3: {
                int source, destination;
                system.displayLocations();
                cout << "Enter source location index: ";
                cin >> source;
                cout << "Enter destination location index: ";
                cin >> destination;

                if (source >= 0 && source < 6 && destination >= 0 && destination < 6) {
                    system.findShortestPath(source, destination);
                } else {
                    cout << "\nInvalid location index.\n";
                }
                break;
            }

            case 4: {
                int source;
                system.displayLocations();
                cout << "Enter source location index: ";
                cin >> source;

                if (source >= 0 && source < 6) {
                    system.showAllShortestPathsFromSource(source);
                } else {
                    cout << "\nInvalid location index.\n";
                }
                break;
            }

            case 5:
                cout << "\nExiting Route Optimization System...\n";
                cout << "Thank you!\n";
                break;

            default:
                cout << "\nInvalid choice. Please try again.\n";
        }

    } while (choice != 5);

    return 0;
}