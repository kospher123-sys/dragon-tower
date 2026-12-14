#pragma once
// Large Artificial Sun blasts retain the same atlas and all delayed echoes, but GDI+
// receives only the visible, non-transparent bands instead of the atlas's huge square.
#include "WinCommon.h"
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace dt::win::artificialSunArt {
class RingClip {
public:
    bool prepare(Gdiplus::Bitmap* source, unsigned generation, int frameW,int frameH,int frames,int columns) {
        using namespace Gdiplus;
        if (!source || frameW<1 || frameH<1 || frames<1 || columns<1) return false;
        if (source==source_ && generation==generation_ && frameW==w_ && frameH==h_ &&
            frames==frames_ && columns==columns_) return ready_;
        source_=source; generation_=generation; w_=frameW; h_=frameH; frames_=frames; columns_=columns;
        ready_=false; bands_.clear();
        const int width=static_cast<int>(source->GetWidth()), height=static_cast<int>(source->GetHeight());
        if (width<columns*w_ || height<((frames_+columns_-1)/columns_)*h_) return false;
        // One scan per asset generation. 12-pixel macrocells keep the row runs sparse:
        // adjacent occupied cells are combined, transparent runs between rims are skipped.
        constexpr int block=14;
        const int across=(w_+block-1)/block,down=(h_+block-1)/block;
        std::vector<unsigned char> occupied(static_cast<size_t>(across)*down);
        bands_.resize(static_cast<size_t>(frames_));
        for (auto& f:bands_) f.reserve(static_cast<size_t>(down)*((across+1)/2));
        const Rect whole(0,0,width,height);
        BitmapData data{};
        if (source_->LockBits(&whole,ImageLockModeRead,PixelFormat32bppARGB,&data)!=Ok) return false;
        for (int f=0;f<frames_;++f) {
            std::fill(occupied.begin(),occupied.end(),0);
            const int bx=(f%columns_)*w_,by=(f/columns_)*h_;
            for (int y=0;y<h_;++y) {
                const auto* pixel=static_cast<const uint8_t*>(data.Scan0)+static_cast<std::ptrdiff_t>(by+y)*data.Stride+4*bx;
                for (int x=0;x<w_;++x) {
                    // Preserve the entire nonzero alpha footprint, including the soft glow.
                    if(pixel[x*4+3]) occupied[static_cast<size_t>(y/block)*across+x/block]=1;
                }
            }
            for (int row=0;row<down;++row) {
                const auto* cells=occupied.data()+static_cast<size_t>(row)*across;
                for (int col=0;col<across;) {
                    if (!cells[col]) {++col;continue;}
                    const int begin=col;
                    do {++col;} while (col<across && cells[col]);
                    const int x=begin*block,y=row*block;
                    bands_[static_cast<size_t>(f)].emplace_back(x,y,std::min(w_,col*block)-x,std::min(block,h_-y));
                }
            }
        }
        source_->UnlockBits(&data);
        ready_=true;
        return true;
    }

    template<class Dirty>
    void draw(Gdiplus::Graphics& g,int frame,const Gdiplus::RectF& full,float alpha,Dirty&& dirty) const {
        using namespace Gdiplus;
        if(!ready_ || alpha<=.01f || full.Width<=0.f || full.Height<=0.f) return;
        frame=std::clamp(frame,0,frames_-1);
        Gdiplus::RectF clip;
        if(g.GetVisibleClipBounds(&clip)!=Ok || clip.IsEmptyArea()) return;
        const float sx=full.Width/w_,sy=full.Height/h_;
        const float invX=1.f/sx,invY=1.f/sy;
        const int bx=(frame%columns_)*w_,by=(frame/columns_)*h_;
        ImageAttributes attributes;
        ColorMatrix fade={{{1,0,0,0,0},{0,1,0,0,0},{0,0,1,0,0},{0,0,0,alpha,0},{0,0,0,0,1}}};
        attributes.SetColorMatrix(&fade,ColorMatrixFlagsDefault,ColorAdjustTypeBitmap);
        bool started=false;
        const auto prior=g.GetInterpolationMode();
        // The sparse renderer is used only for already-overmagnified art. Bilinear
        // (not HighQualityBicubic) avoids repeated resampling of giant translucent cells.
        for(const auto& band:bands_[static_cast<size_t>(frame)]) {
            const Gdiplus::RectF dst(full.X+band.X*sx,full.Y+band.Y*sy,band.Width*sx,band.Height*sy);
            const float l=std::max(dst.X,clip.X),t=std::max(dst.Y,clip.Y);
            const float r=std::min(dst.GetRight(),clip.GetRight()),b=std::min(dst.GetBottom(),clip.GetBottom());
            if(l>=r || t>=b) continue;
            if(!started) {g.SetInterpolationMode(InterpolationModeBilinear);started=true;}
            const Gdiplus::RectF part(l,t,r-l,b-t);
            dirty(part);
            g.DrawImage(source_,part,bx+band.X+(l-dst.X)*invX,by+band.Y+(t-dst.Y)*invY,
                        (r-l)*invX,(b-t)*invY,UnitPixel,&attributes);
        }
        if(started)g.SetInterpolationMode(prior);
    }

private:
    Gdiplus::Bitmap* source_=nullptr;
    unsigned generation_=0;
    int w_=0,h_=0,frames_=0,columns_=0;
    bool ready_=false;
    std::vector<std::vector<Gdiplus::Rect>> bands_;
};
} // namespace dt::win::artificialSunArt
