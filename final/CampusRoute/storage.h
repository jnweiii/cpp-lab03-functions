#pragma once
#include "route.h"
#include <iosfwd>

struct Task {
    std::string name;
    Grid grid;
};
using Book = std::vector<Task>;

constexpr int maxTasks = 50;
bool validName(const std::string& s);
bool validSize(int rows, int cols);
int indexOf(const Book& book, const std::string& name);
bool readBook(std::istream& in, Book& book, bool samples = false);
void writeBook(std::ostream& out, const Book& book);
bool saveBook(const Book& book);
int runTests(const Book& samples);
