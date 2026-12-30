// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
// Compatibility observations from the release preceding this rewrite.
// Keep fixed evidence separate from the independent mathematical model.
namespace observations {
struct Date { I j; bool ok; I year; int month, day, aux; bool special; };
struct Move { I j; int action, amount; bool ok; I target; };
struct Label { const char *language; I j; int part; const char *expected; };
}
void regression(const API *p) {
    using namespace observations;
    static constexpr Date dates[] = {
        {2408761, true, 1875, 3, 3, 1, false},
        {2408762, true, 1875, 3, 4, 1, false},
        {2440588, true, 1962, 4, 23, 1, false},
        {2451545, true, 1992, 4, 22, 1, false},
        {2460311, true, 2016, 4, 22, 1, false},
        {2518000, true, 2174, 4, 2, 1, false},
        {2518001, true, 2174, 4, 3, 1, false},
        {260090, true, 1492, 6, 7, 0, false},
        {594571, true, 2408, 3, 9, 0, false},
        {1244983, true, 4188, 12, 6, 0, false},
        {1721269, true, 5492, 12, 6, 0, false},
        {2073154, true, 956, 4, 30, 1, false},
        {2337169, true, 1679, 2, 30, 1, false},
        {2415084, true, 1892, 6, 26, 1, false},
        {2416293, true, 1895, 10, 20, 1, false},
        {2417556, true, 1899, 4, 2, 1, false},
        {2418189, true, 1900, 12, 29, 1, false},
        {2419449, true, 1904, 6, 8, 1, false},
        {2420712, true, 1907, 11, 26, 1, false},
        {2421975, true, 1911, 5, 8, 1, false},
        {2422608, true, 1913, 1, 30, 1, false},
        {2423871, true, 1916, 7, 17, 1, false},
        {2425131, true, 1919, 13, 2, 1, false},
        {2426391, true, 1923, 6, 11, 1, false},
        {2427021, true, 1925, 2, 30, 1, false},
        {2428278, true, 1928, 8, 11, 1, false},
        {2429541, true, 1932, 1, 23, 1, false},
        {2430801, true, 1935, 7, 8, 1, false},
        {2431431, true, 1937, 3, 27, 1, false},
        {2432694, true, 1940, 9, 14, 1, false},
        {2433957, true, 1944, 2, 26, 1, false},
        {2435220, true, 1947, 8, 14, 1, false},
        {2435853, true, 1949, 5, 6, 1, false},
        {2437116, true, 1952, 10, 23, 1, false},
        {2438373, true, 1956, 3, 29, 1, false},
        {2439636, true, 1959, 9, 17, 1, false},
        {2440896, true, 1963, 2, 26, 1, false},
        {2441526, true, 1964, 11, 20, 1, false},
        {2442789, true, 1968, 5, 2, 1, false},
        {2444049, true, 1971, 10, 17, 1, false},
        {2445309, true, 1975, 3, 26, 1, false},
        {2445939, true, 1976, 12, 20, 1, false},
        {2447202, true, 1980, 6, 2, 1, false},
        {2448465, true, 1983, 11, 20, 1, false},
        {2449725, true, 1987, 4, 29, 1, false},
        {2450349, true, 1989, 1, 12, 1, false},
        {2451323, true, 1991, 9, 16, 1, false},
        {2451744, true, 1992, 11, 11, 1, false},
        {2452165, true, 1994, 1, 2, 1, false},
        {2452578, true, 1995, 2, 20, 1, false},
        {2453838, true, 1998, 8, 4, 1, false},
        {2455101, true, 2002, 1, 16, 1, false},
        {2456361, true, 2005, 6, 30, 1, false},
        {2456994, true, 2007, 3, 23, 1, false},
        {2458257, true, 2010, 9, 10, 1, false},
        {2459517, true, 2014, 2, 19, 1, false},
        {2460780, true, 2017, 8, 6, 1, false},
        {2461410, true, 2019, 4, 26, 1, false},
        {2462670, true, 2022, 10, 10, 1, false},
        {2463933, true, 2026, 3, 22, 1, false},
        {2465193, true, 2029, 9, 6, 1, false},
        {2466456, true, 2033, 2, 18, 1, false},
        {2467083, true, 2034, 11, 10, 1, false},
        {2468343, true, 2038, 4, 19, 1, false},
        {2469603, true, 2041, 10, 3, 1, false},
        {2470863, true, 2045, 3, 12, 1, false},
        {2471496, true, 2046, 12, 10, 1, false},
        {2472759, true, 2050, 5, 22, 1, false},
        {2474007, true, 2053, 10, 24, 1, false},
        {2475267, true, 2057, 4, 3, 1, false},
        {2475900, true, 2058, 13, 1, 1, false},
        {2477160, true, 2062, 6, 10, 1, false},
        {2478423, true, 2065, 11, 27, 1, false},
        {2479686, true, 2069, 5, 9, 1, false},
        {2480313, true, 2071, 1, 26, 1, false},
        {2481576, true, 2074, 7, 13, 1, false},
        {2482839, true, 2077, 12, 30, 1, false},
        {2484102, true, 2081, 6, 12, 1, false},
        {2484732, true, 2083, 3, 2, 1, false},
        {2485992, true, 2086, 8, 16, 1, false},
        {2487255, true, 2090, 1, 28, 1, false},
        {2494723, true, 2110, 7, 11, 1, false},
        {2742006, true, 2787, 7, 20, 1, false},
        {3236475, true, 4141, 4, 30, 1, false},
        {3949153, true, 6092, 7, 15, 1, false},
        {4678466, true, 8089, 4, 14, 1, false},
        {5373481, true, 9992, 2, 18, 1, false},
        {INT64_MIN, false, 12345, 12, 23, 4, true},
        {INT64_MAX, false, 12345, 12, 23, 4, true},
        {-97559413, false, 12345, 12, 23, 4, true},
        {102440588, false, 12345, 12, 23, 4, true},
        {0, true, 780, 5, 5, 0, false},
        {2415080, true, 1892, 6, 22, 1, false},
        {2451604, true, 1992, 6, 21, 1, false},
        {2460676, true, 2017, 4, 22, 1, false},
    };
    static constexpr Move moves[] = {
        {2408761, 0, 0, true, 2408759},
        {2408761, 1, -25, true, 2408061},
        {2408761, 1, -1, true, 2408731},
        {2408761, 1, 0, true, 2408761},
        {2408761, 1, 1, true, 2408791},
        {2408761, 1, 25, true, 2409462},
        {2408761, 2, -25, true, 2399630},
        {2408761, 2, -1, true, 2408396},
        {2408761, 2, 0, true, 2408761},
        {2408761, 2, 1, true, 2409127},
        {2408761, 2, 25, true, 2417893},
        {2408762, 0, 0, true, 2408759},
        {2408762, 1, -25, true, 2408062},
        {2408762, 1, -1, true, 2408732},
        {2408762, 1, 0, true, 2408762},
        {2408762, 1, 1, true, 2408792},
        {2408762, 1, 25, true, 2409463},
        {2408762, 2, -25, true, 2399631},
        {2408762, 2, -1, true, 2408397},
        {2408762, 2, 0, true, 2408762},
        {2408762, 2, 1, true, 2409128},
        {2408762, 2, 25, true, 2417894},
        {2440588, 0, 0, true, 2440566},
        {2440588, 1, -25, true, 2439888},
        {2440588, 1, -1, true, 2440558},
        {2440588, 1, 0, true, 2440588},
        {2440588, 1, 1, true, 2440618},
        {2440588, 1, 25, true, 2441289},
        {2440588, 2, -25, true, 2431457},
        {2440588, 2, -1, true, 2440223},
        {2440588, 2, 0, true, 2440588},
        {2440588, 2, 1, true, 2440953},
        {2440588, 2, 25, true, 2449719},
        {2451545, 0, 0, true, 2451524},
        {2451545, 1, -25, true, 2450844},
        {2451545, 1, -1, true, 2451515},
        {2451545, 1, 0, true, 2451545},
        {2451545, 1, 1, true, 2451575},
        {2451545, 1, 25, true, 2452245},
        {2451545, 2, -25, true, 2442413},
        {2451545, 2, -1, true, 2451179},
        {2451545, 2, 0, true, 2451545},
        {2451545, 2, 1, true, 2451910},
        {2451545, 2, 25, true, 2460676},
        {2460311, 0, 0, true, 2460290},
        {2460311, 1, -25, true, 2459610},
        {2460311, 1, -1, true, 2460281},
        {2460311, 1, 0, true, 2460311},
        {2460311, 1, 1, true, 2460341},
        {2460311, 1, 25, true, 2461011},
        {2460311, 2, -25, true, 2451179},
        {2460311, 2, -1, true, 2459945},
        {2460311, 2, 0, true, 2460311},
        {2460311, 2, 1, true, 2460676},
        {2460311, 2, 25, true, 2469442},
        {2518000, 0, 0, true, 2517999},
        {2518000, 1, -25, true, 2517300},
        {2518000, 1, -1, true, 2517970},
        {2518000, 1, 0, true, 2518000},
        {2518000, 1, 1, true, 2518030},
        {2518000, 1, 25, true, 2518701},
        {2518000, 2, -25, true, 2508869},
        {2518000, 2, -1, true, 2517635},
        {2518000, 2, 0, true, 2518000},
        {2518000, 2, 1, true, 2518365},
        {2518000, 2, 25, true, 2527131},
        {2518001, 0, 0, true, 2517999},
        {2518001, 1, -25, true, 2517301},
        {2518001, 1, -1, true, 2517971},
        {2518001, 1, 0, true, 2518001},
        {2518001, 1, 1, true, 2518031},
        {2518001, 1, 25, true, 2518702},
        {2518001, 2, -25, true, 2508870},
        {2518001, 2, -1, true, 2517636},
        {2518001, 2, 0, true, 2518001},
        {2518001, 2, 1, true, 2518366},
        {2518001, 2, 25, true, 2527132},
        {2460311, 1, -1, true, 2460281},
        {2460345, 0, 0, true, 2460320},
        {2460379, 2, 1, true, 2460744},
        {2460430, 1, 1, true, 2460460},
        {2460464, 2, 1, true, 2460829},
        {2460515, 1, 1, true, 2460545},
        {2460549, 2, -1, true, 2460183},
        {2460600, 1, -1, true, 2460570},
        {2460634, 2, -1, true, 2460269},
        {2460685, 1, -1, true, 2460655},
        {2460719, 0, 0, true, 2460715},
        {2460753, 2, 1, true, 2461118},
        {2460804, 0, 0, true, 2460775},
        {2460838, 2, 1, true, 2461203},
        {2460889, 1, 1, true, 2460919},
        {2460923, 2, -1, true, 2460558},
        {2460974, 1, 1, true, 2461004},
        {2461008, 2, -1, true, 2460643},
        {2461059, 1, -1, true, 2461029},
        {2461093, 0, 0, true, 2461080},
        {2461144, 1, -1, true, 2461114},
        {2461178, 0, 0, true, 2461170},
        {2461212, 2, 1, true, 2461577},
        {2461263, 1, 1, true, 2461293},
        {2461297, 2, 1, true, 2461663},
        {2461348, 1, 1, true, 2461378},
        {2461382, 2, -1, true, 2461017},
        {2461433, 1, -1, true, 2461403},
        {2461467, 2, -1, true, 2461102},
        {2461518, 1, -1, true, 2461488},
        {2461552, 0, 0, true, 2461535},
        {2461586, 2, 1, true, 2461952},
        {2461637, 0, 0, true, 2461625},
        {2461671, 2, 1, true, 2462036},
        {2461722, 1, 1, true, 2461752},
        {2461756, 2, 1, true, 2462121},
    };
    for (const auto &r : dates) {
        context=r.j;
        F f{12345,12,23,4,true};
        REQUIRE(p->fields_from_jdn(p,r.j,&f)==r.ok);
        REQUIRE(f.year==r.year && f.month==r.month && f.day==r.day);
        REQUIRE(f.auxiliary==r.aux && f.special==r.special);
    }
    for (const auto &r : moves) {
        context=r.j;
        I target=1234567890;
        bool ok = r.action==0 ? p->period_start(p,r.j,&target)
            : (r.action==1 ? p->add_periods : p->add_years)(p,r.j,r.amount,&target);
        REQUIRE(ok==r.ok && target==r.target);
    }
    static constexpr Label texts[] = {
        {"en", 2460311, 5, "Monday, 22 Tahsas 2016"},
        {"en_AU", 0, 5, "Monday, 5 Tir 780"},
        {"en_AU", 2415080, 5, "Thursday, 22 Yekatit 1892"},
        {"en_AU", 2451604, 5, "Tuesday, 21 Yekatit 1992"},
        {"en_AU", 2460676, 5, "Tuesday, 22 Tahsas 2017"},
        {"am", 2460375, 5, "ማክሰኞ, 26 የካቲት 2016"},
    };
    for (const auto &r : texts) {
        REQUIRE(setenv("LANGUAGE",r.language,1)==0);
        REQUIRE(label(p,r.j,r.part)==r.expected);
    }
    REQUIRE(setenv("LANGUAGE","en",1)==0);
    for (auto move : {p->add_periods,p->add_years}) {
        I answer=882;
        REQUIRE(!move(p,low,INT32_MIN,&answer) && answer==882);
        REQUIRE(!move(p,high,INT32_MAX,&answer) && answer==882);
        REQUIRE(!move(p,2451545,1,nullptr));
    }
    char mark='?';
    size_t bytes=97;
    REQUIRE(!p->format(p,2451545,Part(0),&mark,1,&bytes));
    REQUIRE(!p->format(p,2451545,Part(2),&mark,0,&bytes));
    REQUIRE(!p->format(p,2451545,Part(1),nullptr,512,&bytes));
    REQUIRE(!p->format(p,2451545,Part(6),&mark,1,&bytes));
    REQUIRE(bytes==97 && mark=='?');
    // Walk the post-epoch years even where the independent almanac ends earlier.
    I first=0;
    REQUIRE(p->period_start(p,2440588,&first));
    while (first<2473826) {
        context=first;
        I after=0,back=0;
        REQUIRE(p->add_periods(p,first,1,&after) && after>first && after-first<=31);
        REQUIRE(p->add_periods(p,after,-1,&back) && back==first);
        for (I j=first; j<after; ++j) {
            context=j;
            F f{};
            REQUIRE(p->fields_from_jdn(p,j,&f) && f.day==j-first+base);
            REQUIRE(p->period_start(p,j,&back) && back==first);
            REQUIRE(p->add_years(p,j,0,&back) && back==j);
        }
        for(int part=1;part<=5;++part) label(p,after-1,part);
        first=after;
    }
    std::puts("Matched 205 fixed cases and calendar boundary checks");
}
