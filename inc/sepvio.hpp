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
    using std::string; ///< Alias for the standard string type.
    using std::vector; ///< Alias for the standard dynamic array type.
    using Row = vector<string>; ///< Represents a single row of string values.
    using Table = vector<Row>; ///< Represents a table as a collection of rows.
    using Position = std::pair<size_t, size_t>; ///< Identifies a table cell by (size_t row, size_t column) index.

    void create(const string& file, const Row& header = {});
    void write(const string& file, const Row& row = {}, bool append = true);
    Table read(const string& file, char delim = ',');
    void view(const string& file, bool printHeader = true);
    void clear(const string& file);
    Row find(const string& file, const string& value);
    void deleteRow(const string& file, size_t index);
    void deleteCol(const string& file, size_t index);
    void deleteFile(const string& file);
    Row getRow(const string& file, size_t index);
    Row getCol(const string& file, size_t index);
    void addRow(const string& file, const Row& row, size_t index);
    void addCol(const string& file, const Row& col, size_t index);
    void swapTable(const string& file1, const string& file2);
    void mergeTable(const string& from, const string& to);
    void changeCell(const string& file, Position position, const string& value);
} // namespace sepvio