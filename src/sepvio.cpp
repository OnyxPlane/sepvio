#include "../inc/sepvio.hpp"
#include "../inc/utils.hpp"

#include <fstream>
#include <algorithm>
#include <iomanip>
#include <stdexcept>
#include <iostream>
#include <filesystem>

#define CSV_EXTEN ".csv"

/////////////// utils namespace functions ///////////////////
using namespace sepvio;

// Check whether the CSV file exists and its parent folder is created
bool utils::isFileExists(const string& file){
    std::filesystem::path filePath(file);
    if(filePath.extension() != CSV_EXTEN)
        return false;

    std::filesystem::path parent = filePath.parent_path();
    if(!parent.empty() && !std::filesystem::is_directory(parent))
        return false;
    return std::filesystem::exists(filePath);
}

// Check whether the target position is not within the maximum dimensions
bool utils::isInBounds(Position maxDimension, Position target){
    return target.first < maxDimension.first && target.second < maxDimension.second;
}

// Get the dimensions of the table as a (row, column) position
Position utils::getDimensions(Table table){
    return Position(table.size(), table.empty() ? 0 : table[0].size());
}

/////////////// sepvio namespace functions ///////////////////

// Creates a CSV file with the specified header row.
void sepvio::create(const string& file, const Row& header){
    std::filesystem::path filePath(file);
    std::filesystem::path parent = filePath.parent_path();
    if(filePath.extension() != CSV_EXTEN ||
       (!parent.empty() && !std::filesystem::is_directory(parent))){
        std::cerr << "[Error]: CSV file has an invalid path: " << file << std::endl;
        return;
    }

    std::ofstream output(file);
    if(!output.is_open()){
        std::cerr << "[Error]: Could not create CSV file: " << file << std::endl;
        return;
    }
    for(size_t i = 0; i < header.size(); ++i)
        output << header[i] << (i + 1 < header.size() ? ',' : '\n');
}


// Writes a row to a CSV file, optionally appending it instead of overwriting existing content.
void sepvio::write(const string& file, const Row& row, bool append){
    std::fstream output(file, append ? std::ios::app | std::ios::out : std::ios::out);
    if(!utils::isFileExists(file) || !output.is_open())
        std::cerr << "[Error]: CSV file does not exist or has an invalid path: " << file << std::endl;
    if(!row.empty()) 
        for(size_t i = 0; i < row.size(); i++)
            output << row[i] << (i < row.size() - 1 ? ',' : '\n');
    output.close();
}

// Reads a CSV file into a table, splitting fields using the specified delimiter.
Table sepvio::read(const string& file, char delim){
    std::fstream input(file, std::ios::in);
    if(!utils::isFileExists(file) || !input.is_open()){
        std::cerr << "[Error]: CSV file does not exist or has an invalid path: " << file << std::endl;
        return {};
    }
    Table table;
    string line;
    while(std::getline(input, line)){
        if(!line.empty() && line.back() == '\r')
            line.pop_back();

        Row row;
        size_t start = 0;
        for(size_t i = 0; i <= line.size(); ++i)
            if(i == line.size() || line[i] == delim){
                row.emplace_back(line.substr(start, i - start));
                start = i + 1;
            }
        table.emplace_back(std::move(row));
    }
    input.close();
    return table;
}

// Displays the CSV file content in a readable format, optionally including the header row.
void sepvio::view(const string& file, bool printHeader){
    Table table = read(file);
    if(table.empty())
        return;
    for(size_t i = printHeader ? 0 : 1; i < table.size(); i++)
        for(size_t j = 0; j < table[i].size(); j++)
            std::cout << table[i][j] << (j + 1 < table[i].size() ? ", " : "\n");
}

// Clears the contents of the specified CSV file.
void sepvio::clear(const string& file){
    write(file, {}, false);
}

// Finds the first row containing the specified value.
Row sepvio::find(const string& file, const string& value){
    Table table = read(file);
    if(table.empty())
        return {};

    for(const Row& row : table)
        if(std::find(row.begin(), row.end(), value) != row.end())
            return row;
    return {};
}

// Deletes the row at the specified index from a CSV file.
void sepvio::deleteRow(const string& file, size_t index){
    Table table = read(file);
    if(index >= table.size())
        return;

    table.erase(table.begin() + index);
    std::fstream output(file, std::ios::out | std::ios::trunc);
    if(!output.is_open()){
        std::cerr << "[Error]: CSV file does not exist or has an invalid path: " << file << std::endl;
        return;
    }

    for(const Row& row : table){
        for(size_t i = 0; i < row.size(); ++i)
            output << row[i] << (i + 1 < row.size() ? ',' : '\n');
    }
    output.close();
}

// Deletes the column at the specified index from a CSV file.
void sepvio::deleteCol(const string& file, size_t index){
    Table table = read(file);
    if(table.empty() || index >= utils::getDimensions(table).second)
        return;

    for(Row& row : table)
        if(index < row.size())
            row.erase(row.begin() + index);

    std::fstream output(file, std::ios::out | std::ios::trunc);
    if(!output.is_open()){
        std::cerr << "[Error]: CSV file does not exist or has an invalid path: " << file << std::endl;
        return;
    }

    for(const Row& row : table){
        for(size_t i = 0; i < row.size(); ++i)
            output << row[i] << (i + 1 < row.size() ? ',' : '\n');
    }
    output.close();
}

// Retrieves the row at the specified index from a CSV file.
Row sepvio::getRow(const string& file, size_t index){
    Table table = read(file);
    if(table.empty() || index >= table.size())
        return {};
    for (size_t i = 0; i < table.size(); i++)
        if(index == i)
            return table[i];
    return {};
}

// Retrieves the column at the specified index from a CSV file.
Row sepvio::getCol(const string& file, size_t index){
    Table table = read(file);
    if(table.empty() || index >= utils::getDimensions(table).second)
        return {};

    Row column;
    for(const Row& row : table)
        if(index < row.size())
            column.emplace_back(row[index]);
    return column;
}

// Inserts a row at the specified index in a CSV file.
void sepvio::addRow(const string& file, const Row& row, size_t index){
    Table table = read(file);
    if(table.empty() || row.size() != table[0].size() || index > table.size()){
        std::cerr << "[Error]: Invalid row size or index out of bounds." << std::endl;
        return;
    }

    table.insert(table.begin() + index, row);

    std::fstream output(file, std::ios::out | std::ios::trunc);
    if(!output.is_open()){
        std::cerr << "[Error]: CSV file does not exist or has an invalid path: " << file << std::endl;
        return;
    }

    for(const Row& currentRow : table){
        for(size_t i = 0; i < currentRow.size(); ++i)
            output << currentRow[i] << (i + 1 < currentRow.size() ? ',' : '\n');
    }
    output.close();
}


// Inserts a column at the specified index in a CSV file.
void sepvio::addCol(const string& file, const Row& col, size_t index){
    Table table = read(file);
    if(table.empty() || col.size() != table.size() ||
       index > utils::getDimensions(table).second)
        return;

    for(size_t i = 0; i < table.size(); ++i){
        if(index > table[i].size())
            return;
    }

    for(size_t i = 0; i < table.size(); ++i)
        table[i].insert(table[i].begin() + index, col[i]);

    std::fstream output(file, std::ios::out | std::ios::trunc);
    if(!output.is_open()){
        std::cerr << "[Error]: CSV file does not exist or has an invalid path: " << file << std::endl;
        return;
    }

    for(const Row& row : table){
        for(size_t i = 0; i < row.size(); ++i)
            output << row[i] << (i + 1 < row.size() ? ',' : '\n');
    }
    output.close();
}


// Exchanges the complete contents of two CSV files.
void sepvio::swapTable(const string& file1, const string& file2){
    Table A = read(file1), B = read(file2);
    clear(file1), clear(file2);

    for (size_t i = 0; i < A.size(); i++)
        write(file2, A[i], i != 0);

    for (size_t i = 0; i < B.size(); i++)
        write(file1, B[i], i != 0);   
}

// Writes each source row after the first to the destination, overwriting on each write.
void sepvio::mergeTable(const string& from, const string& to){
    Table table = read(from);
    if(table.empty())
        return;
    for (size_t i = 1; i < table.size(); i++)
        write(to, table[i]);
}

// Updates the cell at the specified position in a CSV file.
void sepvio::changeCell(const string& file, Position position, const string& value){
    Table table = read(file);
    if(table.empty() || !utils::isInBounds(utils::getDimensions(table), position))
        return;
    table[position.first][position.second] = value;
}