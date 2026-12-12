#include "storage.h"
#include <fstream>
#include <iostream>
#include <sstream>
#ifdef _WIN32
#include <windows.h>
#endif

namespace {
// 每次读取一整行，错误输入不会污染下一条命令。
template<class... T>
bool input(const char* prompt, T&... fields) {
    std::cout << prompt;
    std::string line, extra;
    if (!std::getline(std::cin, line)) return false;
    std::istringstream in(line);
    if ((in >> ... >> fields) && !(in >> extra)) return true;
    std::cout << "格式错误，已取消本次操作。\n";
    return false;
}

bool confirm(const char* prompt) {
    std::string reply;
    return input(prompt, reply) && reply == "y";
}

void list(const Book& book) {
    int reachable = 0, steps = 0;
    if (book.empty()) std::cout << "暂无任务，请先新建。\n";
    for (const auto& task : book) {
        const Grid& g = task.grid;
        Result a = aStar(g);
        std::cout << task.name << "   " << g.rows() << 'x' << g.cols() << "   ";
        if (a.path.empty()) std::cout << "不可达\n";
        else {
            std::cout << a.steps() << " 步\n";
            ++reachable;
            steps += a.steps();
        }
    }
    std::cout << "共 " << book.size() << " 项，可达 " << reachable
              << " 项，可达路线合计 " << steps << " 步。\n";
}

bool setEnds(Grid& g) {
    int r1, c1, r2, c2;
    if (!input("起点行 列 终点行 列（从 1 开始）> ", r1, c1, r2, c2)) return false;
    int start = g.id(r1, c1), goal = g.id(r2, c2);
    if (!g.open(start) || !g.open(goal)) {
        std::cout << "起点与终点必须在图内空地上。\n";
        return false;
    }
    g.start = start;
    g.goal = goal;
    return true;
}

void menu(Book& book) {
    int active = book.empty() ? -1 : 0;
    bool changed = false;
    list(book);
    while (std::cin) {
        std::cout << "\n当前任务 " << (active < 0 ? "无" : book[active].name)
                  << (changed ? "  [未保存]" : "") << '\n'
                  << "1 列表统计   2 新建空图   3 按名查找   4 修改起终点   5 切换障碍\n"
                  << "6 删除当前   7 路线对照   8 保存全部   9 重载存档     0 退出\n";
        int action;
        if (!input("选择 > ", action)) continue;
        if (action == 0) {
            if (!changed || confirm("放弃未保存的更改并退出？输入 y 确认 > ")) break;
        } else if (action == 1) {
            list(book);
        } else if (action == 2) {
            Task t;
            int rows, cols;
            if (book.size() >= maxTasks) { std::cout << "任务数已达上限。\n"; continue; }
            if (!input("名称（英文、数字、_、-，最多 24 字符） 行数 列数 > ",
                       t.name, rows, cols)) continue;
            if (!validName(t.name) || indexOf(book, t.name) >= 0) {
                std::cout << "名称非法或重复。\n";
                continue;
            }
            if (!validSize(rows, cols)) { std::cout << "行数 1~30，列数 1~40。\n"; continue; }
            t.grid.cells.assign(rows, std::string(cols, '.'));
            if (!setEnds(t.grid)) continue;
            book.push_back(t);
            active = static_cast<int>(book.size()) - 1;
            changed = true;
            show(t.grid);
        } else if (action == 3) {
            std::string key;
            if (!input("任务名 > ", key)) continue;
            int found = indexOf(book, key);
            if (found < 0) { std::cout << "找不到该任务。\n"; continue; }
            active = found;
            show(book[active].grid);
        } else if (action == 8) {
            if (!confirm("保存到 campus.txt，如存在将覆盖。输入 y 确认 > ")) continue;
            if (!saveBook(book)) std::cout << "写入失败，请检查当前目录是否可写。\n";
            else { changed = false; std::cout << "地图和寻路结果已保存。\n"; }
        } else if (action == 9) {
            if (changed && !confirm("替换未保存的更改？输入 y 确认 > ")) continue;
            std::ifstream in("campus.txt");
            if (!in) std::cout << "找不到或无法打开 campus.txt。\n";
            else if (!readBook(in, book)) std::cout << "存档校验失败，当前任务保留。\n";
            else {
                changed = false;
                active = book.empty() ? -1 : 0;
                std::cout << "已重载，逐项复算通过。\n";
                list(book);
            }
        } else if (action < 4 || action > 7) std::cout << "请输入 0 到 9。\n";
        else if (active == -1) std::cout << "暂无任务，请先新建。\n";
        else if (action == 6) {
            if (!confirm("删除当前任务？输入 y 确认 > ")) continue;
            book.erase(book.begin() + active);
            active = book.empty() ? -1 : 0;
            changed = true;
            list(book);
        } else {
            Grid& g = book[active].grid;
            if (action == 4) {
                if (!setEnds(g)) continue;
                changed = true;
            } else if (action == 5) {
                int r, c;
                if (!input("切换障碍的行 列 > ", r, c)) continue;
                int v = g.id(r, c);
                if (v < 0 || v == g.start || v == g.goal) {
                    std::cout << "坐标越界或占用起终点。\n";
                    continue;
                }
                char& cell = g.cells[r - 1][c - 1];
                cell = cell == '#' ? '.' : '#';
                changed = true;
            }
            show(g);
        }
    }
    if (changed && !std::cin) std::cout << "输入结束，更改未写入。\n";
}

int run(const std::string& mode) {
    std::cout << "校园配送机器人寻路系统\n";
    Book book;
    std::ifstream samples("data/cases.txt");
    if (!readBook(samples, book, true)) {
        std::cout << "示例 data/cases.txt 缺失或格式错误。\n";
        if (!mode.empty()) return 1;
    }
    if (mode == "--test") return runTests(book);
    if (mode == "--demo") {
        int i = indexOf(book, "detour");
        if (i < 0) return 1;
        Grid g = book[i].grid;
        if (g.rows() != 5 || g.cols() != 7 || g.start != g.id(3, 1) || g.goal != g.id(3, 7)) return 1;
        std::cout << "南侧通道开放\n";
        show(g);
        g.cells[4][3] = '#';
        std::cout << "\n封闭 (5,4) 后重新规划\n";
        show(g);
        return 0;
    }
    if (!mode.empty()) { std::cout << "参数可选 --test 或 --demo。\n"; return 1; }
    menu(book);
    return 0;
}
}

int main(int argc, char* argv[]) {
#ifdef _WIN32
    unsigned oldPage = GetConsoleOutputCP();
    if (oldPage) SetConsoleOutputCP(CP_UTF8);
#endif
    int status = run(argc == 1 ? "" : (argc == 2 ? argv[1] : "invalid"));
#ifdef _WIN32
    std::cout.flush();
    if (oldPage) SetConsoleOutputCP(oldPage);
#endif
    return status;
}
