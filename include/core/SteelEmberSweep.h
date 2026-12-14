#pragma once
#include <array>
#include <vector>
#include "core/MathUtil.h"

namespace dt {
namespace emberSweep {
struct Timing {
    float begin, end, poseEnd, first, beat, hold;
    constexpr float blastTime(int i) const { return first+beat*i; }
    constexpr float finish() const { return blastTime(9); }
    constexpr float life() const { return finish()+1.45f; }
};
inline constexpr Timing quick{.14f,.48f,.58f,.35f,.075f,0.f};
inline constexpr Timing legion{.42f,1.27f,1.59f,1.92f,.09f,.07f};
inline constexpr float begin=quick.begin, poseEnd=quick.poseEnd, first=quick.first;
inline constexpr float finish=quick.finish(), life=quick.life();
inline constexpr float nearOffset = 8.f, farReferenceOffset = 26.5f, artScale = .5f;
// Calibrated when the ATTACK canvas was drawn at 1.0; keep ground heat at that
// position when the dragon and muzzle alone grow to their IDLE scale.
inline constexpr float groundReferenceBodyScale = 1.f;
inline constexpr float mouthX = .471f, mouthAboveFoot = .181f;
inline constexpr float fps = 24.f;
inline constexpr int cols = 6, cellW = 384, cellH = 208, pivotX = 192, pivotY = 175;
inline constexpr int traceMarks = 120, tracePixelsPerMark = 12, traceHeight = 16;
inline constexpr float traceStep = 3.f;
inline constexpr std::array<float,10> spots{{15,33,69,94,132,150,183,224,244,283}};
inline constexpr std::array<float,10> variation{{.96f,1.f,1.04f,.99f,1.f,.96f,1.02f,.99f,.94f,.88f}};
struct Atlas { const char* key; int frames; };
inline constexpr std::array<Atlas,6> atlases{{
    {"ember_ground",12},{"ember_energy",15},{"ember_shock",15},{"ember_echo",1},{"ember_rear",33},{"ember_front",19}
}};
inline float unit(float x) { return std::clamp(x,0.f,1.f); }
inline float ease(float x) { x=unit(x); return x*x*(3.f-2.f*x); }
inline float progress(float time,const Timing& tm) {
    const float x=unit((time-tm.begin)/(tm.end-tm.begin));
    return .75f*x+.25f*ease(x);
}
inline float heatBirth(int i,const Timing& tm) {
    const float goal=spots[i]/315.f;
    float lo=tm.begin, hi=tm.end;
    for (int j=0;j<16;++j) {
        const float m=(lo+hi)*.5f;
        if (progress(m,tm)<goal) lo=m;
        else hi=m;
    }
    return hi;
}
inline int pose(float t,const Timing& tm) {
    if (t<tm.begin) return std::min(4,static_cast<int>(5.f*ease(t/tm.begin)));
    const float swingEnd=tm.end+tm.hold;
    if (t<swingEnd) return 5+std::min(2,static_cast<int>(3.f*unit((t-tm.begin)/(tm.end-tm.begin))));
    return std::min(9,7+static_cast<int>(3.f*(t-swingEnd)/(tm.poseEnd-swingEnd)));
}
}
struct EmberSweepCast {
    Vec2 mouth, nearPoint, farPoint;
    float scale=1.f, bodyScale=1.f, radius=48.f, rayDamage=0.f, burstDamage=0.f;
    float elapsed=0.f;
    int blasted=0;
    bool left=false, legionAuto=false;
    std::vector<int> rayHits, pushed;
    const emberSweep::Timing& timing() const { return legionAuto ? emberSweep::legion : emberSweep::quick; }
    Vec2 endpoint(float t) const { return nearPoint+(farPoint-nearPoint)*emberSweep::progress(t,timing()); }
    Vec2 point(int i) const { return nearPoint+(farPoint-nearPoint)*(emberSweep::spots[i]/315.f); }
};
namespace emberSweep {
inline float cross(Vec2 a,Vec2 b) { return a.x*b.y-a.y*b.x; }
// Union of all ray positions during the step, plus the bright beam's half-width.
inline bool inRay(Vec2 p, Vec2 mouth, Vec2 a, Vec2 b, float reach) {
    const float c1=cross(a-mouth,p-mouth),c2=cross(b-a,p-a),c3=cross(mouth-b,p-b);
    if (std::fabs(cross(a-mouth,b-mouth))>.001f &&
        ((c1>=0.f&&c2>=0.f&&c3>=0.f)||(c1<=0.f&&c2<=0.f&&c3<=0.f))) return true;
    return distancePointSegment(p,mouth,a)<=reach || distancePointSegment(p,mouth,b)<=reach ||
           distancePointSegment(p,a,b)<=reach;
}
inline bool inBlast(Vec2 p,Vec2 foot,float radius,float body) {
    const Vec2 d=p-foot;
    const float x=d.x/(radius+body);
    const float y=d.y/((d.y<0.f?1.09f:.17f)*radius+body);
    return x*x+y*y<=1.f;
}
}
}
