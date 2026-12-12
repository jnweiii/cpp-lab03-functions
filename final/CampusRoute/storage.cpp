#include "storage.h"
#include <filesystem>
#include <fstream>
#include <sstream>

bool validName(const std::string& s) {
    return !s.empty() && s.size() <= 24 &&
        s.find_first_not_of("0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ_-")
        == std::string::npos;
}

bool validSize(int rows, int cols) {
    return rows >= 1 && rows <= 30 && cols >= 1 && cols <= 40;
}

int indexOf(const Book& book, const std::string& name) {
    for (int i = 0; i < static_cast<int>(book.size()); ++i)
        if (book[i].name == name) return i;
    return -1;
}

static std::string resultLine(const Grid& g) {
    Result a = aStar(g);
    std::ostringstream line;
    line << "RESULT " << a.steps() << ' ' << a.expanded;
    for (int v : a.path) line << ' ' << v;
    return line.str();
}

void writeBook(std::ostream& out, const Book& book) {
    out << "CAMPUS1 " << book.size() << '\n';
    for (const auto& task : book) {
        const Grid& g = task.grid;
        out << task.name << ' ' << g.rows() << ' ' << g.cols() << ' '
            << g.start / g.cols() + 1 << ' ' << g.start % g.cols() + 1 << ' '
            << g.goal / g.cols() + 1 << ' ' << g.goal % g.cols() + 1 << '\n';
        for (const auto& row : g.cells) out << row << '\n';
        out << resultLine(g) << '\n';
    }
}

bool readBook(std::istream& in, Book& book, bool samples) {
    std::string format;
    int count;
    if (!(in >> format >> count) || format != (samples ? "MAPS1" : "CAMPUS1")
        || count < 0 || count > maxTasks) return false;

    Book tmp;  // 全部校验通过后再替换当前数据
    for (int i = 0; i < count; ++i) {
        Task task;
        Grid& g = task.grid;
        int r, c, sr, sc, tr, tc;
        if (!(in >> task.name >> r >> c >> sr >> sc >> tr >> tc)) return false;
        if (!validName(task.name) || indexOf(tmp, task.name) != -1 || !validSize(r, c)) return false;
        g.cells.resize(r);
        for (auto& row : g.cells) {
            if (!(in >> row) || static_cast<int>(row.size()) != c
                || row.find_first_not_of(".#") != std::string::npos) return false;
        }
        g.start = g.id(sr, sc);
        g.goal = g.id(tr, tc);
        if (!g.open(g.start) || !g.open(g.goal)) return false;
        if (!samples) {
            std::string line;
            if (!std::getline(in >> std::ws, line)) return false;
            if (!line.empty() && line.back() == '\r') line.pop_back();
            if (line != resultLine(g)) return false;
        }
        tmp.push_back(task);
    }
    in >> std::ws;
    if (!in.eof() || in.bad()) return false;
    book.swap(tmp);
    return true;
}

bool saveBook(const Book& book) {
    // 先写临时文件，关流后再读回校验，避免直接截断原存档。
    std::ofstream out("campus.tmp");
    if (!out) return false;
    writeBook(out, book);
    out.close();
    if (!out) return false;
    std::ifstream check("campus.tmp");
    Book copy;
    if (!readBook(check, copy)) return false;
    check.close();
    std::error_code error;
    std::filesystem::rename("campus.tmp", "campus.txt", error);
    return !error;
}
