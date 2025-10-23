#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <map>
#include <algorithm>
#include <cmath>

using namespace std;

const double EARTH_RADIUS = 6371000.0;
const double PI = 3.14159265358979323846;

struct Person {
    string firstName;
    string lastName;
    double latitude;
    double longitude;
    double elevation;
    string zipCode;
    bool valid;

    string fullName() const {
        return firstName + " " + lastName;
    }
};

double calculateDistance(const Person& p1, const Person& p2) {
    double lat1 = p1.latitude * PI / 180.0;
    double lon1 = p1.longitude * PI / 180.0;
    double lat2 = p2.latitude * PI / 180.0;
    double lon2 = p2.longitude * PI / 180.0;

    double dlat = lat2 - lat1;
    double dlon = lon2 - lon1;
    double a = sin(dlat / 2) * sin(dlat / 2) + cos(lat1) * cos(lat2) * sin(dlon / 2) * sin(dlon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    double horizontalDistance = EARTH_RADIUS * c;

    double elevationDiff = abs(p1.elevation - p2.elevation);
    return sqrt(horizontalDistance * horizontalDistance + elevationDiff * elevationDiff);
}

vector<Person> parseCSV(const string& filename) {
    vector<Person> persons;
    ifstream file(filename);
    string line;

    if (!file.is_open()) {
        return persons;
    }

    getline(file, line); // 跳过表头

    while (getline(file, line)) {
        stringstream ss(line);
        vector<string> tokens;
        string token;

        while (getline(ss, token, ',')) {
            tokens.push_back(token);
        }

        if (tokens.size() >= 7) {
            Person p;
            p.firstName = tokens[0];
            p.lastName = tokens[1];

            try {
                p.latitude = stod(tokens[2]);
                p.longitude = stod(tokens[3]);
                p.elevation = stod(tokens[4]);
                p.zipCode = tokens[6];

                if (p.latitude >= -90 && p.latitude <= 90 &&
                    p.longitude >= -180 && p.longitude <= 180) {
                    p.valid = true;
                    persons.push_back(p);
                }
            }
            catch (...) {
                // 忽略无效数据
            }
        }
    }

    file.close();
    return persons;
}

class UnionFind {
private:
    vector<int> parent;

public:
    UnionFind(int n) {
        parent.resize(n);
        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }
    }

    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }
        return parent[x];
    }

    void unite(int x, int y) {
        int rootX = find(x);
        int rootY = find(y);
        if (rootX != rootY) {
            parent[rootY] = rootX;
        }
    }
};

int main(int argc, char* argv[]) {
    // 严格检查参数格式
    if (argc != 3) {
        return 1;
    }

    try {
        double maxDistance = stod(argv[1]);
        string filename = argv[2];

        vector<Person> persons = parseCSV(filename);

        if (persons.empty()) {
            return 1;
        }

        int n = persons.size();
        UnionFind uf(n);

        // 1. 按ZIP码合并
        map<string, vector<int>> zipGroups;
        for (int i = 0; i < n; i++) {
            zipGroups[persons[i].zipCode].push_back(i);
        }

        for (const auto& group : zipGroups) {
            if (group.second.size() > 1) {
                int first = group.second[0];
                for (size_t i = 1; i < group.second.size(); i++) {
                    uf.unite(first, group.second[i]);
                }
            }
        }

        // 2. 按距离合并
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                double distance = calculateDistance(persons[i], persons[j]);
                if (distance <= maxDistance) {
                    uf.unite(i, j);
                }
            }
        }

        // 收集分组结果
        map<int, vector<string>> groups;
        for (int i = 0; i < n; i++) {
            int root = uf.find(i);
            groups[root].push_back(persons[i].fullName());
        }

        // 转换为结果并排序
        vector<vector<string>> result;
        for (auto& group : groups) {
            sort(group.second.begin(), group.second.end());
            result.push_back(group.second);
        }

        sort(result.begin(), result.end(), [](const vector<string>& a, const vector<string>& b) {
            return a[0] < b[0];
            });

        // 输出结果（严格按需求格式，无额外信息）
        for (const auto& neighborhood : result) {
            for (size_t i = 0; i < neighborhood.size(); i++) {
                cout << neighborhood[i];
                if (i < neighborhood.size() - 1) {
                    cout << ",";
                }
            }
            cout << endl;
        }

    }
    catch (...) {
        return 1;
    }

    return 0;
}