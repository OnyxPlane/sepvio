#pragma once
#include "sepvio.hpp"

namespace sepvio::utils{
    bool isFileExists(const string& file);
    bool isInBounds(Position maxDimension, Position target);
    Position getDimensions(Table table);
}