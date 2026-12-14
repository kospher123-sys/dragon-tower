#pragma once
#include "core/MathUtil.h"
#include <algorithm>
#include <cmath>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace dt::artificialSun {
inline constexpr float roar=.29f, seedAt=.98f, grownAt=2.66f, gatherEnd=3.52f, impactAt=4.02f;
inline constexpr float installedAt=4.40f, duration=8.f, fadeTime=3.23f;
inline constexpr float firstShot=.50f, shotInterval=.80f, firstBlast=2.50f, blastInterval=2.40f;
inline constexpr float warning=.2083333f, waveLife=.255f;
inline constexpr float speed=635.f, length=132.f, halfThickness=9.f, coreRadius=48.f;
inline constexpr float restingHeight=81.f, formationHeight=177.f, period=.08f;
inline constexpr float initialWaveRadius=42.f;
inline constexpr float stormReach=104.f, stormDamageMul=.50f, placementReach=167.f;
inline float smooth(float u) {u=std::clamp(u,0.f,1.f);return u*u*(3.f-2.f*u);}
inline float blastRadius(float maximum,float age) {
    const float u=std::clamp(age/waveLife,0.f,1.f);
    const float onset=std::min(maximum,initialWaveRadius);
    return onset+(maximum-onset)*(1.f-std::pow(1.f-u,1.38f));
}
struct Shot {
    Vec2 from{}, dir{};
    double born=0.;
    std::unordered_map<int,double> nextHit;
};
struct Wave {
    double born=0.;
    std::unordered_set<int> hit;
};
struct Cast {
    Vec2 foot{};
    float scale=1.f, facing=1.f, range=255.f, radius=167.f;
    float tickDamage=0.f, placementDamage=0.f, blastDamage=0.f, stormRadius=0.f;
    double age=0.;
    int shots=0, blasts=0;
    bool anchored=false;
    std::vector<Shot> streaks;
    std::vector<Wave> waves;
    Vec2 center() const {
        const float settle=smooth((static_cast<float>(age)-gatherEnd)/(installedAt-gatherEnd));
        return foot-Vec2{0.f,(formationHeight+(restingHeight-formationHeight)*settle)*scale};
    }
    double nextShot() const {return static_cast<double>(installedAt)+firstShot+shots*static_cast<double>(shotInterval);}
    double nextBlast() const {return static_cast<double>(installedAt)+firstBlast+blasts*static_cast<double>(blastInterval);}
    static constexpr float end=installedAt+duration;
    bool storming() const {return age<installedAt && stormRadius>0.f;}
};
inline bool streakBounds(const Cast& sun,const Shot& shot,double now,float& tail,float& head) {
    const float travel=std::max(0.f,static_cast<float>(now-shot.born))*speed*sun.scale;
    tail=std::max(0.f,travel-length*sun.scale);
    head=std::min(sun.range,travel);
    return now>=shot.born && head>tail;
}
} // namespace artificialSun
