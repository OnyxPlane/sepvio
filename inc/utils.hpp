#pragma once
#include "sepvio.hpp"

namespace sepvio::utils{
    bool utils::isValidPath(const string& file);
    bool utils::writeTable(const string& file, const Table& table);
    bool isFileExists(const string& file);
    bool isInBounds(Position maxDimension, Position target);
    Position getDimensions(Table& table);
}