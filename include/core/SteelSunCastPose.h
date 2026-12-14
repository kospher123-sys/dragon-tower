#pragma once
#include "core/SteelArtificialSun.h"
#include <array>

namespace dt::steelSunCastPose {

// Body artwork only. Do not drive the cast, movement, or any FX from these frames.
inline constexpr int fps=24, width=256, height=172, columns=8;
inline constexpr int fullBodyCell=256, cropTop=72, originalFootY=240;
inline constexpr int footY=originalFootY-cropTop;
inline constexpr int perPage=48, frameCount=124;
inline constexpr std::array<const char*,3> names{"body_cast_0","body_cast_1","body_cast_2"};
inline constexpr float endTime=static_cast<float>(frameCount)/fps;
inline constexpr int pageCount(int page) {
    return page<0 || page>=static_cast<int>(names.size()) ? 0 :
           std::min(perPage,frameCount-page*perPage);
}
struct Frame { int page=-1, cell=-1; };
inline Frame frameFor(double age, bool idle, float animTime) {
    // After installation, let a walking, attacking, or newly idle dragon leave the pose.
    // One presentation tick of slack accounts for the body clock updating after the cast age.
    if(!(age>=0. && age<endTime))return {};
    if(age>=artificialSun::installedAt &&
       (!idle || static_cast<double>(animTime)+1./fps < age-artificialSun::installedAt))return {};
    const int i=static_cast<int>(age*fps);
    return {i/perPage,i%perPage};
}

} // namespace dt::steelSunCastPose
