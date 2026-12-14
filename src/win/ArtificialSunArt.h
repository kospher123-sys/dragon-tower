#pragma once
#include "core/World.h"
#include "DemonTwinShearArt.h"
#include <array>
#include <cmath>
#include <cstring>
#include <vector>
namespace dt::win::artificialSunArt {
struct Atlas { const char* name; int w,h,n,cols; };
inline constexpr std::array<Atlas,16> atlases{{
    {"core",128,128,24,6},{"form",400,238,40,5},{"ground",248,72,16,4},
    {"feed",164,120,24,6},{"outro",164,120,24,6},{"flare",166,166,24,6},
    {"charge",174,174,6,3},{"ring",224,224,7,4},{"stream",132,36,8,4},
    {"sparks",164,120,7,4},{"shock_hit",170,172,13,4},{"anchor",280,152,16,4},
    {"roar",208,134,15,5},{"haze",240,112,14,4},
    {"storm_back",288,224,20,5},{"storm_front",288,224,20,5}
}};
inline constexpr float heatInterval=.62f, heatLife=3.72f;
inline float heatAge(const artificialSun::Cast& s,int ripple) {
    const float t=static_cast<float>(s.age-artificialSun::installedAt);
    if (t<0.f || s.age>=artificialSun::Cast::end+2.1) return -1.f;
    const float emission=std::floor(t/heatInterval)*heatInterval-heatInterval*ripple;
    if (emission<-.001f || emission>=artificialSun::duration)return -1.f;
    const float age=t-emission;
    return age<heatLife?age:-1.f;
}
// Refraction applies to the background first. Bound the total pixel work
// so concurrent party skills never force full-screen surface copies.
inline void refract(Gdiplus::Graphics& g,const World& w,twinShearArt::SurfaceView dst) {
    using namespace Gdiplus;
    using artificialSun::smooth;
    if (!dst.pixels || dst.width<2 || dst.height<2) return;
    PointF p[]{{0,0},{1,1}};
    if (g.TransformPoints(CoordinateSpaceDevice,CoordinateSpaceWorld,p,2)!=Ok) return;
    const float sx=p[1].X-p[0].X,sy=p[1].Y-p[0].Y;
    if (sx<=0.f||sy<=0.f) return;
    static thread_local std::vector<uint32_t> back;
    size_t budget=125000;
    const auto each=[&](const DragonActor& actor) {
        if (!actor.artificialSun) return;
        const auto& s=*actor.artificialSun;
        const float cool=1.f-smooth(static_cast<float>(s.age-artificialSun::Cast::end)/2.1f);
        const float cx=p[0].X+s.foot.x*sx, cy=p[0].Y+(s.foot.y-33.f*s.scale)*sy;
        const float kx=std::max(.1f,s.scale*sx),ky=std::max(.1f,s.scale*sy);
        float extent=0.f;
        struct HeatBand { float rim,gain,age; };
        std::array<HeatBand,7> bands{};
        int used=0;
        for(int j=0;j<static_cast<int>(bands.size());++j) {
            const float t=heatAge(s,j);if(t<0.f)continue;
            const float p=t/heatLife;
            const float d=49.f+258.f*(1.f-std::pow(1.f-p,1.46f));
            const float gain=smooth(p/.045f)*(1.f-smooth((p-.62f)/.38f))*cool;
            if(gain<=.04f)continue;
            bands[used++]={d,gain,t};extent=std::max(extent,d);
        }
        if(!used)return;
        const int l=std::max(0,static_cast<int>(cx-(extent+18.f)*kx));
        const int r=std::min(dst.width,static_cast<int>(cx+(extent+18.f)*kx)+1);
        const int top=std::max(0,static_cast<int>(cy-50.f*ky));
        const int bottom=std::min(dst.height,static_cast<int>(cy+50.f*ky)+1);
        const int ww=r-l,hh=bottom-top;
        if(ww<3||hh<3||static_cast<size_t>(ww)*hh>budget)return;
        const size_t n=static_cast<size_t>(ww)*hh;
        budget-=n;back.resize(n);g.Flush(FlushIntentionSync);
        for (int y=0;y<hh;++y)
            std::memcpy(back.data()+static_cast<size_t>(y)*ww,dst.pixels+static_cast<size_t>(top+y)*dst.width+l,
                        static_cast<size_t>(ww)*sizeof(uint32_t));
        for (int y=1;y<hh-1;++y) {
            const float v=(y+top-cy)/ky;
            for (int x=1;x<ww-1;++x) {
                const float h=(x+l-cx)/kx;
                const float rad=std::sqrt(h*h+3.8f*v*v);
                float mix=0.f;
                for(int k=0;k<used;++k) {
                    const float disp=std::abs(rad-bands[k].rim);
                    if(disp<11.f)mix+=(1.f-disp/11.f)*bands[k].gain;
                }
                if(mix<=.01f)continue;
                const float t=static_cast<float>(s.age);
                const float a=std::min(.95f,mix)*(.64f+.36f*std::sin(.081f*h+.134f*v+t*19.f));
                const int ix=std::clamp(x+static_cast<int>(std::lround((h<0.f?-1.f:1.f)*4.2f*a*kx)),0,ww-1);
                const int iy=std::clamp(y+static_cast<int>(std::lround(4.f*a*ky*std::sin(.13f*h+t*6.f))),0,hh-1);
                dst.pixels[static_cast<size_t>(y+top)*dst.width+x+l]=back[static_cast<size_t>(iy)*ww+ix];
            }
        }
    };
    each(w.dragon());for (const auto& member:w.party()) each(member.actor);
}
} // namespace dt::win::artificialSunArt
