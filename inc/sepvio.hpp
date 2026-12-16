/*
    sepvio: A lightweight C++ library for reading, writing, and manipulating CSV-style tables.
    Developed collaboratively by the OnyxPlane team.
    Copyright (c) Sepvio team. All rights reserved.
*/

#pragma once
#include <string>
#include <vector>
#include <utility>

namespace sepvio{
    using std::string;
    using std::vector;
    using Row = vector<string>;
    using Table = vector<Row>;
    using Position = std::pair<size_t, size_t>;

    void create(const string& file, const Row& header = {});
    void write(const string& file, const Row& row = {}, bool append = true);
    Table read(const string& file, char delim = ',');
    void view(const string& file, bool printHeader = true);
    void clear(const string& file);
    Row find(const string& file, const string& value);
    void deleteRow(const string& file, size_t index);
    void deleteCol(const string& file, size_t index);
    Row getRow(const string& file, size_t index);
    Row getCol(const string& file, size_t index);
    void addRow(const string& file, const Row& row, size_t index);
    void addCol(const string& file, const Row& col, size_t index);
    void swapTable(const string& file1, const string& file2);
    void mergeTable(const string& from, const string& to);
    void changeCell(const string& file, Position position, const string& value);
} // namespace sepvio