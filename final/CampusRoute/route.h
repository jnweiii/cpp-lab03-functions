#pragma once
#include <string>
#include <vector>

// 对外坐标从 1 开始，搜索时用行优先的一维编号。墙用 #，可通行区域用 .。
struct Grid {
    std::vector<std::string> cells;
    int start = 0, goal = 0;

    int rows() const { return static_cast<int>(cells.size()); }
    int cols() const { return static_cast<int>(cells.front().size()); }
    int size() const { return rows() * cols(); }
    int id(int r, int c) const {
        if (r < 1 || r > rows() || c < 1 || c > cols()) return -1;
        return (r - 1) * cols() + c - 1;
    }
    bool open(int v) const {
        return v >= 0 && v < size() && cells[v / cols()][v % cols()] == '.';
    }
};

struct Result {
    std::vector<int> path;
    int expanded = 0;  // 只数有效出队，包含起点以及到达时的终点
    int steps() const { return static_cast<int>(path.size()) - 1; }
};

Result aStar(const Grid& g);
Result dijkstra(const Grid& g);
Result bfs(const Grid& g);
bool legal(const Grid& g, const Result& route);
void show(const Grid& g);
