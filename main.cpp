#include <iostream>
#include <unordered_map>
#include <vector>
#include <queue>
#include <climits>
#include <algorithm>
#include <fstream>

using namespace std;

class NavigationSystem {
private:
    unordered_map<string, vector<pair<string, int>>> graph;

public:
    void addCity(string city) {
        if (graph.find(city) == graph.end()) {
            graph[city] = {};
            cout << "City added successfully!\n";
        }
        else {
            cout << "City already exists!\n";
        }
    }

    void addRoad(string city1, string city2, int distance) {

        if(graph.find(city1) == graph.end() ||
           graph.find(city2) == graph.end()) {

            cout << "Both cities must exist first.\n";
            return;
        }

        for(auto road : graph[city1]) {
        if(road.first == city2) {
        cout << "Road already exists!\n";
        return;
        }
        }       

        graph[city1].push_back({city2, distance});
        graph[city2].push_back({city1, distance});

        cout << "Road added successfully!\n";
    }

    void displayMap() {

        if(graph.empty()) {
            cout << "Map is empty.\n";
            return;
        }

        for(auto city : graph) {

            cout << "\n" << city.first << " -> ";

            for(auto road : city.second) {

                cout << "[" << road.first
                     << " : "
                     << road.second
                     << " km] ";
            }

            cout << endl;
        }
    }

    void findShortestRoute(string source, string destination) {
    if (graph.find(source) == graph.end() || graph.find(destination) == graph.end()) {
        cout << "Source or destination city does not exist.\n";
        return;
    }

    unordered_map<string, int> distance;
    unordered_map<string, string> parent;

    for (auto city : graph) {
        distance[city.first] = INT_MAX;
    }

    distance[source] = 0;

    priority_queue<pair<int, string>, vector<pair<int, string>>, greater<pair<int, string>>> pq;
    pq.push({0, source});

    while (!pq.empty()) {
        int currentDistance = pq.top().first;
        string currentCity = pq.top().second;
        pq.pop();

        if (currentDistance > distance[currentCity]) {
            continue;
        }

        for (auto road : graph[currentCity]) {
            string neighbor = road.first;
            int roadDistance = road.second;

            if (distance[currentCity] + roadDistance < distance[neighbor]) {
                distance[neighbor] = distance[currentCity] + roadDistance;
                parent[neighbor] = currentCity;
                pq.push({distance[neighbor], neighbor});
            }
        }
    }

    if (distance[destination] == INT_MAX) {
        cout << "No route found.\n";
        return;
    }

    vector<string> path;
    string city = destination;

    while (city != source) {
        path.push_back(city);
        city = parent[city];
    }

    path.push_back(source);
    reverse(path.begin(), path.end());

    cout << "\nShortest Distance: " << distance[destination] << " km\n";
    cout << "Route: ";

    for (int i = 0; i < path.size(); i++) {
        cout << path[i];
        if (i != path.size() - 1) {
            cout << " -> ";
        }
    }

    cout << endl;
}

void saveMap() {
    ofstream file("map.txt");

    for(auto city : graph) {
        for(auto road : city.second) {
            if(city.first < road.first) {
                file << city.first << " "
                     << road.first << " "
                     << road.second << endl;
            }
        }
    }

    file.close();
    cout << "Map saved successfully!\n";
}

void loadMap() {

    ifstream file("map.txt");

    if(!file.is_open()) {
        cout << "No saved map found.\n";
        return;
    }

    string city1, city2;
    int distance;

    while(file >> city1 >> city2 >> distance) {

        if(graph.find(city1) == graph.end()) graph[city1] = {};
        if(graph.find(city2) == graph.end()) graph[city2] = {};

        graph[city1].push_back({city2, distance});
        graph[city2].push_back({city1, distance});
    }

    file.close();

    cout << "Map loaded successfully!\n";
}

void BFS(string startCity) {

    if(graph.find(startCity) == graph.end()) {
        cout << "City not found.\n";
        return;
    }

    unordered_map<string, bool> visited;

    queue<string> q;

    visited[startCity] = true;

    q.push(startCity);

    cout << "\nBFS Traversal: ";

    while(!q.empty()) {

        string currentCity = q.front();

        q.pop();

        cout << currentCity << " ";

        for(auto road : graph[currentCity]) {

            string neighbor = road.first;

            if(!visited[neighbor]) {

                visited[neighbor] = true;

                q.push(neighbor);
            }
        }
    }

    cout << endl;
}

void dfsHelper(string city, unordered_map<string, bool>& visited) {

    visited[city] = true;

    cout << city << " ";

    for(auto road : graph[city]) {

        string neighbor = road.first;

        if(!visited[neighbor]) {

            dfsHelper(neighbor, visited);
        }
    }
}

void DFS(string startCity) {

    if(graph.find(startCity) == graph.end()) {

        cout << "City not found.\n";

        return;
    }

    unordered_map<string, bool> visited;

    cout << "\nDFS Traversal: ";

    dfsHelper(startCity, visited);

    cout << endl;
}

void deleteRoad(string city1, string city2) {

    if(graph.find(city1) == graph.end() ||
       graph.find(city2) == graph.end()) {

        cout << "City not found.\n";
        return;
    }

    auto &roads1 = graph[city1];

    roads1.erase(
        remove_if(
            roads1.begin(),
            roads1.end(),
            [&](pair<string,int> road) {
                return road.first == city2;
            }),
        roads1.end()
    );

    auto &roads2 = graph[city2];

    roads2.erase(
        remove_if(
            roads2.begin(),
            roads2.end(),
            [&](pair<string,int> road) {
                return road.first == city1;
            }),
        roads2.end()
    );

    cout << "Road deleted successfully!\n";
}

void deleteCity(string city) {

    if(graph.find(city) == graph.end()) {
        cout << "City not found.\n";
        return;
    }

    graph.erase(city);

    for(auto &item : graph) {

        auto &roads = item.second;

        roads.erase(
            remove_if(
                roads.begin(),
                roads.end(),
                [&](pair<string, int> road) {
                    return road.first == city;
                }
            ),
            roads.end()
        );
    }

    cout << "City deleted successfully!\n";
}

void displayAllCities() {

    if(graph.empty()) {
        cout << "No cities available.\n";
        return;
    }

    cout << "\nCities Available:\n";

    int count = 1;

    for(auto city : graph) {
        cout << count << ". " << city.first << endl;
        count++;
    }
}

void showStatistics() {

    int totalCities = graph.size();
    int totalRoads = 0;

    for(auto city : graph) {
        totalRoads += city.second.size();
    }

    totalRoads /= 2; // because roads are stored both ways

    cout << "\n===== NETWORK STATISTICS =====\n";

    cout << "Total Cities : " << totalCities << endl;
    cout << "Total Roads  : " << totalRoads << endl;
}

};

int main() {

    NavigationSystem nav;
    nav.loadMap();

    int choice;

    while(true) {

       

    cout << "\n===== SMART NAVIGATION SYSTEM =====\n";
    cout << "1. Add City\n";
    cout << "2. Add Road\n";
    cout << "3. Display Map\n";
    cout << "4. Find Shortest Route\n";
    cout << "5. Save Map\n";
    cout << "6. BFS Traversal\n";
    cout << "7. DFS Traversal\n";
    cout << "8. Delete Road\n";
    cout << "9. Delete City\n";
    cout << "10. Display_ALL_Cities\n";
    cout << "11. Road Statistics\n";
    cout << "12. Exit\n";

    cout << "Enter Choice: ";
    cin >> choice;

        if(choice == 1) {

            string city;

            cout << "Enter City Name: ";
            cin >> city;

            nav.addCity(city);
        }

        else if(choice == 2) {

            string city1, city2;
            int distance;

            cout << "Enter First City: ";
            cin >> city1;

            cout << "Enter Second City: ";
            cin >> city2;

            cout << "Enter Distance: ";
            cin >> distance;

            nav.addRoad(city1, city2, distance);
        }

        else if(choice == 3) {

            nav.displayMap();
        }

        else if(choice == 4) {
    string source, destination;

    cout << "Enter Source City: ";
    cin >> source;

    cout << "Enter Destination City: ";
    cin >> destination;

    nav.findShortestRoute(source, destination);
}

    else if(choice == 5) {

    nav.saveMap();
}

    else if(choice == 6) {

    string startCity;

    cout << "Enter Starting City: ";

    cin >> startCity;

    nav.BFS(startCity);
}

    else if(choice == 7) {

    string startCity;

    cout << "Enter Starting City: ";

    cin >> startCity;

    nav.DFS(startCity);
}

    else if(choice == 8) {

    string city1, city2;

    cout << "Enter First City: ";
    cin >> city1;

    cout << "Enter Second City: ";
    cin >> city2;

    nav.deleteRoad(city1, city2);
}

    else if(choice == 9) {

    string city;

    cout << "Enter City Name to Delete: ";
    cin >> city;

    nav.deleteCity(city);
}

    else if(choice == 10) {

    nav.displayAllCities();
}

    else if(choice == 11) {

    nav.showStatistics();
}

    else if(choice == 12) {
    nav.saveMap();
    cout << "Exiting...\n";
    break;
}

        

        else {

            cout << "Invalid Choice!\n";
        }
    }

    return 0;
}