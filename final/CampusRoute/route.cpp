#include "route.h"
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <queue>
#include <tuple>

namespace {
int distanceTo(const Grid& g, int a, int b) {
    return std::abs(a / g.cols() - b / g.cols()) + std::abs(a % g.cols() - b % g.cols());
}

void restore(int goal, const std::vector<int>& parent, Result& answer) {
    for (int p = goal; p != -1; p = parent[p]) answer.path.push_back(p);
    std::reverse(answer.path.begin(), answer.path.end());
}

struct Node {
    int id, cost, h, order;
    bool operator<(const Node& b) const {
        // priority_queue 默认取最大的元素。反向比较，先取 f 最小的，再看 h 和入队次序。
        return std::make_tuple(cost + h, h, order) >
               std::make_tuple(b.cost + b.h, b.h, b.order);
    }
};

Result search(const Grid& g, bool useEstimate) {
    const int dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};
    auto estimate = [&](int id) { return useEstimate ? distanceTo(g, id, g.goal) : 0; };
    std::priority_queue<Node> pending;
    std::vector<int> best(g.size(), std::numeric_limits<int>::max());
    std::vector<int> parent(g.size(), -1);
    Result answer;
    int order = 0;
    best[g.start] = 0;
    pending.push({g.start, 0, estimate(g.start), order++});
    while (!pending.empty()) {
        Node cur = pending.top();
        pending.pop();
        if (cur.cost != best[cur.id]) continue;  // 已有更短的到达方式
        ++answer.expanded;
        if (cur.id == g.goal) {
            restore(g.goal, parent, answer);
            break;
        }
        int r = cur.id / g.cols() + 1, c = cur.id % g.cols() + 1;
        for (int i = 0; i < 4; ++i) {
            int next = g.id(r + dr[i], c + dc[i]);
            int candidate = cur.cost + 1;
            if (!g.open(next) || candidate >= best[next]) continue;
            best[next] = candidate;
            parent[next] = cur.id;
            pending.push({next, candidate, estimate(next), order++});
        }
    }
    return answer;
}
}

Result aStar(const Grid& g) { return search(g, true); }
Result dijkstra(const Grid& g) { return search(g, false); }

// BFS 独立使用先进先出队列，首次访问时即确定最短距离。
Result bfs(const Grid& g) {
    std::queue<int> q;
    std::vector<bool> seen(g.size(), false);
    std::vector<int> parent(g.size(), -1);
    Result answer;
    q.push(g.start);
    seen[g.start] = true;
    while (!q.empty()) {
        int v = q.front();
        q.pop();
        ++answer.expanded;
        if (v == g.goal) {
            restore(v, parent, answer);
            break;
        }
        auto visit = [&](int w) {
            if (g.open(w) && !seen[w]) {
                seen[w] = true;
                parent[w] = v;
                q.push(w);
            }
        };
        if (v >= g.cols()) visit(v - g.cols());
        if (v + g.cols() < g.size()) visit(v + g.cols());
        if (v % g.cols() > 0) visit(v - 1);
        if (v % g.cols() + 1 < g.cols()) visit(v + 1);
    }
    return answer;
}

bool legal(const Grid& g, const Result& route) {
    const auto& path = route.path;
    if (path.empty()) return false;
    if (path.front() != g.start || path.back() != g.goal) return false;
    for (size_t i = 0; i < path.size(); ++i) {
        if (!g.open(path[i])) return false;
        if (i && distanceTo(g, path[i - 1], path[i]) != 1) return false;
    }
    return true;
}

void show(const Grid& g) {
    const Result a = aStar(g), b = bfs(g), d = dijkstra(g);
    auto display = g.cells;
    for (int v : a.path) display[v / g.cols()][v % g.cols()] = '*';
    display[g.start / g.cols()][g.start % g.cols()] = 'S';
    display[g.goal / g.cols()][g.goal % g.cols()] = g.start == g.goal ? 'X' : 'T';
    std::cout << "    ";
    for (int c = 1; c <= g.cols(); ++c) std::cout << c % 10;
    std::cout << '\n';
    int row = 0;
    for (const auto& line : display) {
        ++row;
        std::cout << (row < 10 ? "  " : " ") << row << ' ' << line << '\n';
    }
    std::cout << "S 起点  T 终点  X 起终重合  # 障碍  * 路线  . 空地\n";
    if (a.path.empty()) std::cout << "终点不可达\n";
    else {
        std::cout << "A* 路线 " << a.steps() << " 步";
        for (int v : a.path)
            std::cout << " (" << v / g.cols() + 1 << ',' << v % g.cols() + 1 << ')';
        std::cout << '\n';
    }
    std::cout << "有效出队数   A* " << a.expanded << "   BFS " << b.expanded
              << "   Dijkstra " << d.expanded << '\n';
    bool ok = a.steps() == b.steps() && a.steps() == d.steps() && (a.path.empty() || legal(g, a));
    std::cout << (ok ? "三种算法的最短路结论一致。\n" : "校验失败，请检查搜索过程。\n");
}
