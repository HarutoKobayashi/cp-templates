#pragma once

#include <base.hpp>

mt19937_64 rng(random_device{}());
ll randint(ll l, ll r) { return uniform_int_distribution<ll>(l, r)(rng); }
