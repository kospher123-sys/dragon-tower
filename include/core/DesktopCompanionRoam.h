#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <vector>

namespace desktopCompanionRoam {

// Bit 0: right. Bit 1: bottom. Coordinates are normalized to the desktop work area.
constexpr int quadrant(float x, float y) { return (x>=.5f ? 1 : 0) | (y>=.5f ? 2 : 0); }

struct CursorRegion {
    int current=-1;
    int pending=-1;
    float held=0.f;
    void update(float x, float y, float dt) {
        if (!std::isfinite(x) || !std::isfinite(y) || x<0.f || x>1.f || y<0.f || y>1.f) return;
        if(current<0) {current=quadrant(x,y); return;}
        // Keep the previous side between 46% and 54% on each axis. A short
        // dwell rejects one-frame crossings and diagonal mouse sweeps.
        const int q=(x<.46f ? 0 : x>.54f ? 1 : current&1) |
                    (y<.46f ? 0 : y>.54f ? 2 : current&2);
        if (q==current) {pending=-1;held=0.f;return;}
        if (q!=pending) {pending=q;held=0.f;}
        held+=std::clamp(dt,0.f,.10f);
        if (held>=.30f) {current=q;pending=-1;held=0.f;}
    }
};

struct Slot { int region=0; int seat=0; int count=1; };
struct Layout {
    std::vector<Slot> companions;
    std::array<int,4> total{};
};

inline Layout assign(int cursor, int activeRegion, std::size_t count) {
    // Never redirect the active dragon away from a target or change its mode.
    // Its actual quadrant still counts when deciding where spectators go.
    cursor = cursor<0 || cursor>3 ? ((activeRegion>=0 && activeRegion<4) ? activeRegion^3 : 0) : cursor;
    const std::array<int,3> preference{cursor^3,cursor^1,cursor^2};
    Layout l;
    std::array<int,4> active{};
    if(activeRegion>=0 && activeRegion<4 && activeRegion!=cursor)
        active[activeRegion]=l.total[activeRegion]=1;
    l.companions.reserve(count);
    for(std::size_t i=0;i<count;++i) {
        int q=preference[0];
        for(const int other:preference)
            if(l.total[other]<l.total[q]) q=other;
        l.companions.push_back({q,l.total[q]++-active[q],1});
    }
    for(auto& s:l.companions)s.count=l.total[s.region]-active[s.region];
    return l;
}

struct Area { float x,y,w,h; };
inline Area area(Slot s, float margin) {
    const float side = (s.region&1) ? .5f : 0.f;
    const float row = (s.region&2) ? .5f : 0.f;
    const int n=std::max(1,s.count);
    const float width=.5f/n;
    // Subdivide shared slots horizontally, except on very small desktops
    // where that would make it impossible to fit a dragon in a sub-slot.
    if(n>1 && width<margin) return {side,row,.5f,.5f};
    return {side+width*s.seat,row,width,.5f};
}

} // namespace desktopCompanionRoam
