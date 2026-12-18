#pragma once
#include "sepvio.hpp"

namespace sepvio::utils{
    bool isValidPath(const string& file);
    bool writeTable(const string& file, const Table& table);
    bool isFileExists(const string& file);
    bool isInBounds(Position maxDimension, Position target);
    Position getDimensions(const Table& table);
}