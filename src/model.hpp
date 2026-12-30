// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 1993-2026 Shannon Smith
#pragma once
#include "core.hpp"

namespace calendar {
inline constexpr Day low = -97559412, high = 102440587;
constexpr bool valid(Day j) { return j>=low && j<=high; }
constexpr Day epoch=1724221;
constexpr Day boundary(Day y) { return epoch+365*(y-1)+quotient(y,4); }
constexpr Day yearOf(Day j) { return quotient((j-epoch)*4 + 1463,1461); }
inline bool readDate(Day j, Date& d) {
    Day y=yearOf(j);
    int ordinal=static_cast<int>(j-boundary(y));
    d={y,1+ordinal/30,1+ordinal%30,0,false};
    d.auxiliary=y>0; if (y<=0) d.year=y+5500;
    return true;
}
inline bool move(Day j, Day amount, bool years, Day& out) {
    Day y=yearOf(j);
    const int n=static_cast<int>(j-boundary(y));
    int m=1+n/30;
    if (years) y+=amount; else shift(y,m,13,amount);
    const int len=m==13 ? 5+(wrap(y,4)==3) : 30;
    out=boundary(y)+(m-1)*30+lesser(n%30,len-1);
    return true;
}
static_assert(boundary(4)-boundary(3)==366);

inline bool first(Day j, Day& out) {
    Date d{};
    if (!readDate(j,d)) return false;
    out = j - (d.day-1);
    return true;
}
} // namespace calendar
