#include "storage.h"
#include <iomanip>
#include <iostream>
#include <sstream>

namespace {
bool agrees(const Grid& g, const Result& a, const Result& b, const Result& d) {
    if (a.steps() != b.steps() || b.steps() != d.steps()) return false;
    if (a.expanded < 1 || a.expanded > g.size()) return false;
    return b.path.empty() || (legal(g, a) && legal(g, b) && legal(g, d));
}

bool checkSmallMaps() {
    int checked = 0, unreachable = 0;
    Grid g;
    g.cells.assign(3, "...");
    for (int mask = 0; mask < (1 << 9); ++mask) {
        for (int v = 0; v < 9; ++v)
            g.cells[v / 3][v % 3] = (mask & (1 << v)) ? '#' : '.';
        for (int s = 0; s < 9; ++s) {
            if (!g.open(s)) continue;
            for (int t = 0; t < 9; ++t) {
                if (!g.open(t)) continue;
                g.start = s;
                g.goal = t;
                Result a = aStar(g);
                if (!agrees(g, a, bfs(g), dijkstra(g))) {
                    std::cout << "FAIL mask=" << mask << " s=" << s << " t=" << t << '\n';
                    return false;
                }
                ++checked;
                if (a.path.empty()) ++unreachable;
            }
        }
    }
    std::cout << "3x3 masks=512 pairs=" << checked << " unreachable=" << unreachable << '\n';
    // 9 个同点组合各有 256 个掩码，72 个异点有序组合各有 128 个掩码。
    return checked == 9 * 256 + 72 * 128;
}

bool checkStorage(const Book& samples) {
    std::ostringstream before;
    writeBook(before, samples);
    Book copy;
    std::istringstream data(before.str());
    if (!readBook(data, copy)) return false;
    std::string altered = before.str();
    altered[altered.find("RESULT ") + 7] = '9';
    for (const std::string& error : std::vector<std::string>{
        "", "CAMPUS1 51", "CAMPUS1 1\nA 2 2 1 1 2 2\n..\n",
        "CAMPUS1 1\nA 1 1 1 1 1 1\n#\n", before.str() + "trash", altered}) {
        std::istringstream in(error);
        if (readBook(in, copy)) return false;
    }
    std::istringstream duplicate("MAPS1 2\nA 1 1 1 1 1 1\n.\nA 1 1 1 1 1 1\n.\n");
    if (readBook(duplicate, copy, true)) return false;
    std::ostringstream after;
    writeBook(after, copy);
    if (after.str() != before.str()) return false;
    std::istringstream empty("CAMPUS1 0\n");
    return readBook(empty, copy) && copy.empty();
}
}

int runTests(const Book& samples) {
    const std::string names[] = {"open", "detour", "tunnel", "blocked", "same", "pocket"};
    const int expected[] = {6, 10, 22, -1, 0, 15};  // 窄道横走三段各 6 步，向下 4 步
    std::cout << "case       steps   A*   BFS   Dijkstra   check\n";
    for (int i = 0; i < 6; ++i) {
        int index = indexOf(samples, names[i]);
        if (index == -1) { std::cout << "Missing " << names[i] << '\n'; return 1; }
        const Grid& g = samples[index].grid;
        Result a = aStar(g), b = bfs(g), d = dijkstra(g);
        bool good = agrees(g, a, b, d) && a.steps() == expected[i];
        std::cout << std::left << std::setw(11) << names[i] << std::setw(8) << a.steps()
                  << std::setw(5) << a.expanded << std::setw(6) << b.expanded
                  << std::setw(11) << d.expanded << (good ? "PASS" : "FAIL") << '\n';
        if (!good) return 1;
    }
    if (!checkSmallMaps()) return 1;
    if (!checkStorage(samples)) { std::cout << "Storage FAIL\n"; return 1; }
    std::cout << "Storage round-trip, empty book and 7 invalid inputs PASS\nALL PASS\n";
    return 0;
}
