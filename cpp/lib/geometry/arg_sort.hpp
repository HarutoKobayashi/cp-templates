#pragma once

#include <base.hpp>

bool arg_sort(array<ll, 2> A, array<ll, 2> B) {
            auto [ax, ay] = A;
            auto [bx, by] = B;

            ll ha, hb;
            if (ay > 0 or (ay == 0 and ax > 0)) ha = 0;
            else ha = 1;
            if (by > 0 or (by == 0 and bx > 0)) hb = 0;
            else hb = 1;

            if (ha != hb) {
                return ha < hb;
            }
            auto cross = ax * by - ay * bx;
            if (cross != 0) {
                return cross > 0;
            }

            auto na = ax * ax + ay * ay;
            auto nb = bx * bx + by * by;

            if (na != nb) {
                return na < nb;
            }
            return false;
};
