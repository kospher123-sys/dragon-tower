#pragma once
#include <algorithm>
#include <cmath>
namespace dt::demonBlackblood {
constexpr float release=1.50f, recovery=1.65f, hitLife=13.f/30.f, releaseLife=13.f/30.f, trailLife=.24f;
constexpr float speedMultiplier=1.6f, maxSlope=.063f, fps=30.f;
inline float distanceAt(float flightAge,float scale,float multiplier=speedMultiplier) {
    const float t=std::max(0.f,flightAge)*multiplier;
    return scale*(212.5f*t+1650.f*t*t);
}
inline float entry(float dx,float dy,float radius,float dirX,float dirY,float step) {
    const float along=dx*dirX+dy*dirY, across=dx*dirY-dy*dirX;
    const float square=radius*radius-across*across;
    if(square<0.f) return -1.f;
    const float chord=std::sqrt(square);
    const float at=std::max(0.f,along-chord);
    return along+chord>=0.f && at<=step ? at : -1.f;
}
struct Atlas {const char* key; int w,h,cols,count; float pivotX,pivotY;};
inline constexpr Atlas castBack{"cast_back",228,180,5,45,86.f,95.5f};
inline constexpr Atlas castFront{"cast_front",228,180,5,45,86.f,95.5f};
inline constexpr Atlas launch{"release",228,132,5,13,86.f,69.f};
inline constexpr Atlas bolts{"flight_bolts",190,66,5,10,177.f,33.5f};
inline constexpr Atlas paint{"spear",177,50,1,1,175.f,25.f};
inline constexpr Atlas trail{"flight_trails",107,35,3,6,74.f,17.f};
inline constexpr Atlas impact{"hit",133,140,5,13,49.f,66.5f};
inline constexpr Atlas atlases[]{castBack,castFront,launch,bolts,paint,trail,impact};
} // namespace dt::demonBlackblood
