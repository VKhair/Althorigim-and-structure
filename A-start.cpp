#include <iostream>
#include <vector>
#include <queue>
#include <cmath>
#include <unordered_map>
using namespace std;

// Cấu trúc điểm
struct Point {
    int x, y;

    bool operator==(const Point& other) const {
        return x == other.x && y == other.y;
    }
};

// Hàm băm cho Point
namespace std {
    template<>
    struct hash<Point> {
        size_t operator()(const Point& p) const {
            return hash<int>()(p.x) ^ (hash<int>()(p.y) << 1);
        }
    };
}

// Heuristic: khoảng cách Manhattan
int heuristic(const Point& a, const Point& b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

// Kiểm tra trong lưới
bool inBounds(int x, int y, int width, int height) {
    return x >= 0 && x < width && y >= 0 && y < height;
}

// A* algorithm
vector<Point> aStar(const vector<vector<int>>& grid, Point start, Point goal) {
    int width = grid[0].size();
    int height = grid.size();

    vector<Point> directions = {{0,1}, {0,-1}, {1,0}, {-1,0}};

    // priority_queue với comparator
    auto cmp = [](pair<int, Point> a, pair<int, Point> b) {
        return a.first > b.first;
    };
    priority_queue<pair<int, Point>, vector<pair<int, Point>>, decltype(cmp)> open(cmp);

    open.push({0, start});

    unordered_map<Point, Point> cameFrom;
    unordered_map<Point, int> costSoFar;

    cameFrom[start] = start;
    costSoFar[start] = 0;

    while (!open.empty()) {
        Point current = open.top().second;
        open.pop();

        if (current == goal) break;

        for (Point dir : directions) {
            int nx = current.x + dir.x;
            int ny = current.y + dir.y;

            if (!inBounds(nx, ny, width, height)) continue;
            if (grid[ny][nx] == 1) continue;

            Point neighbor = {nx, ny};
            int newCost = costSoFar[current] + 1;

            if (!costSoFar.count(neighbor) || newCost < costSoFar[neighbor]) {
                costSoFar[neighbor] = newCost;
                int priority = newCost + heuristic(neighbor, goal);
                open.push({priority, neighbor});
                cameFrom[neighbor] = current;
            }
        }
    }

    // Truy ngược đường đi không dùng reverse
    vector<Point> path;
    if (!cameFrom.count(goal)) return path; // không tìm thấy đường

    Point current = goal;
    while (!(current == start)) {
        path.insert(path.begin(), current);
        current = cameFrom[current];
    }
    path.insert(path.begin(), start);
    return path;
}

// In lưới có đường đi
void printGridWithPath(vector<vector<int>> grid, const vector<Point>& path) {
    for (const Point& p : path) {
        if (grid[p.y][p.x] == 0)
            grid[p.y][p.x] = 8;
    }

    for (int y = 0; y < grid.size(); y++) {
        for (int x = 0; x < grid[0].size(); x++) {
            if (grid[y][x] == 1)
                cout << "# ";
            else if (grid[y][x] == 8)
                cout << "* ";
            else
                cout << ". ";
        }
        cout << endl;
    }
}

int main() {
    vector<vector<int>> grid = {
        {0,0,0,0,0},
        {0,1,1,1,0},
        {0,0,0,0,0},
        {1,1,0,1,1},
        {0,0,0,0,0}
    };

    Point start = {0, 0};
    Point goal = {4, 4};

    vector<Point> path = aStar(grid, start, goal);

    if (path.empty()) {
        cout << "Khong tim thay duong di!\n";
    } else {
        cout << "Duong di:\n";
        printGridWithPath(grid, path);
    }

    return 0;
}
