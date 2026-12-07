#pragma once

#include <base.hpp>

// grid utils
vector<pair<int, int>> move4 = {
    {0, 1},
    {1, 0},
    {0, -1},
    {-1, 0},
};
vector<pair<int, int>> move8 = {
    {0, 1}, {1, 0}, {0, -1}, {-1, 0}, {1, 1}, {1, -1}, {-1, 1}, {-1, -1},
};
