// SPDX-License-Identifier: GPL-3.0-or-later
// Independent forward enumeration. See docs/GUIDE.pdf for epochs and sources.

template<class Append> void construct(Append add) {
    I j=1724221;
    for(int y=1;y<=2100;++y){
        for(int m=1;m<=12;++m){ add(j,y,m,30); j+=30; }
        int tail=5+(y%4==3);
        add(j,y,13,tail,0,false);
        j+=tail;
    }
}
F fields(Period a,int d) {
    F f{a.year,a.month,d+base,a.aux,a.special};
    f.auxiliary=f.year>0; if(!f.auxiliary) f.year+=5500;
    return f;
}
I year_target([[maybe_unused]] const std::vector<Period>& v,I i,int delta) {
    return i+delta*13;
}
