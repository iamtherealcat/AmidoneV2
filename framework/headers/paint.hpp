#pragma once
#include "../../thirdparty/imgui/imgui.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <string>
#include <cstdio>

namespace amidone {
using std::string;
using Fonts=std::array<ImFont*,6>;
using V=ImVec2;
using C=unsigned;
constexpr C base=0x050505, surface=0x0c0b0f, rule=0x1e1d23, pink=0xf78fb7, light=0xfda6c6,
    ink=0x220815, muted=0x96939e, dim=0x686671, white=0xffffff, text=0xf7f6fb;
inline float unit(float x){return std::clamp(x,0.f,1.f);}
inline float smooth(float x){x=unit(x);return x*x*(3-2*x);}
inline float out(float x){x=1-unit(x);return 1-x*x*x;}
inline float mix(float a,float b,float t){return a+(b-a)*t;}
inline C blend(C a,C b,float t){
    C c=0;
    for(int i:{0,8,16})c|=C(mix((a>>i)&255,(b>>i)&255,unit(t)))<<i;
    return c;
}
struct Box {
    float x,y,w,h;
    float cx()const{return x+w/2;}
    float cy()const{return y+h/2;}
    Box expand(float e)const{return {x-e,y-e,w+2*e,h+2*e};}
    Box shift(float u,float v)const{return {x+u,y+v,w,h};}
    bool has(float u,float v)const{return u>=x&&v>=y&&u<x+w&&v<y+h;}
};
inline Box tween(Box u,Box v,float t){
    return {mix(u.x,v.x,t),mix(u.y,v.y,t),mix(u.w,v.w,t),mix(u.h,v.h,t)};
}
struct Paint {
    Fonts fonts;
    ImDrawList* dl{};
    float X{},Y{},alpha=1,now=0,dt=1,mx{},my{};
    bool hit=false,enabled=true,hand=false,down=false;
    V p(float x,float y)const{return {X+x,Y+y};}
    C col(C c,float a=1)const{return IM_COL32(c>>16,(c>>8)&255,c&255,int(255*unit(alpha*a)+.5f));}
    bool over(Box b)const{return enabled&&b.has(mx,my);}
    bool click(Box b){
        if(!over(b))return false;
        hand=true;
        return hit;
    }
    void clip(Box b){dl->PushClipRect(p(b.x,b.y),p(b.x+b.w,b.y+b.h),true);}
    void pop(){dl->PopClipRect();}
    void box(Box b,float r,C c,float a=1){
        if(b.w>0&&b.h>0)dl->AddRectFilled(p(b.x,b.y),p(b.x+b.w,b.y+b.h),col(c,a),r);
    }
    void edge(Box b,float r,C c,float a=1,float width=1){
        dl->AddRect(p(b.x,b.y),p(b.x+b.w,b.y+b.h),col(c,a),r,0,width);
    }
    void glow(Box b,float r,C c,float a,float reach=12){
        for(int i=14;i>0;--i){float u=i/14.f;box(b.expand(reach*u),r+reach*u,c,a*.22f*(1-u)*(1-u));}
    }
    void gradient(Box b,float r,C from,C to,bool horizontal=false,float a=1,float z=1){
        int n=dl->VtxBuffer.Size;box(b,r,white);
        for(;n<dl->VtxBuffer.Size;n++){
            auto& v=dl->VtxBuffer[n];
            float t=unit(horizontal?(v.pos.x-X-b.x)/b.w:(v.pos.y-Y-b.y)/b.h);
            v.col=(col(blend(from,to,t))&0xffffff)|(C((v.col>>24)*unit(mix(a,z,t)))<<24);
        }
    }
    void line(float x,float y,float u,float v,C c,float a=1,float w=1){
        dl->AddLine(p(x,y),p(u,v),col(c,a),w);
    }
    void disc(float x,float y,float r,C c,float a=1){dl->AddCircleFilled(p(x,y),r,col(c,a),32);}
    void ring(float x,float y,float r,C c,float a=1,float w=1){dl->AddCircle(p(x,y),r,col(c,a),40,w);}
    void arc(float x,float y,float r,float s,float end,C c,float a=1,float w=1){
        dl->PathArcTo(p(x,y),r,s,end,28);dl->PathStroke(col(c,a),0,w);
    }
    float fs(float size,int f)const{return size*(f>=4?1.f:1.217f);}
    float width(const string& s,float sz,int f=0)const{return fonts[f]->CalcTextSizeA(fs(sz,f),10000,0,s.c_str()).x;}
    void label(float x,float y,const string& s,float sz,C c=text,int f=0,float align=0,float a=1){
        if(alpha*a<=0||s.empty())return;
        dl->AddText(fonts[f],fs(sz,f),p(roundf(x-align*width(s,sz,f)),roundf(y-fs(sz,f)*.5f)),col(c,a),s.c_str());
    }
    struct Stroke {float x,y,u,v;};
    // Tiny marks need a single coverage value at the joins. Evaluate the union
    // of round-ended strokes in local coordinates and antialias once per pixel.
    template<size_t N>
    void mark(float x,float y,float angle,C color,float stroke,const Stroke (&segments)[N],float opacity=1){
        if(alpha*opacity<=0)return;
        float cs=cosf(angle),sn=sinf(angle);
        float extent=0;
        for(auto s:segments)extent=std::max({extent,s.x*s.x+s.y*s.y,s.u*s.u+s.v*s.v});
        extent=sqrtf(extent)+stroke*.5f+.5f;
        for(int j=int(floorf(y-extent));j<y+extent;j++){
            for(int i=int(floorf(x-extent));i<x+extent;i++){
                float px=i+.5f-x,py=j+.5f-y;
                float u=cs*px+sn*py,v=cs*py-sn*px,d2=1000;
                for(auto s:segments){
                    float dx=s.u-s.x,dy=s.v-s.y;
                    float a=u-s.x,b=v-s.y;
                    float k=unit((a*dx+b*dy)/std::max(.0001f,dx*dx+dy*dy));
                    a-=k*dx;b-=k*dy;
                    d2=std::min(d2,a*a+b*b);
                }
                float cover=unit(.5f+.5f*stroke-sqrtf(d2));
                if(cover>0)box({float(i),float(j),1,1},0,color,opacity*cover);
            }
        }
    }
    void cross(float x,float y,C c,float r=5){
        r-=.5f;
        Stroke s[]={{-r,-r,r,r},{-r,r,r,-r}};
        mark(x,y,0,c,1.35f,s);
    }
    void globe(float x,float y,float r,C c){
        ring(x,y,r,c,1,1.3f);line(x-r,y,x+r,y,c);
        dl->AddEllipse(p(x,y),{r*.43f,r},col(c),0,24,1.1f);
    }
    void tick(float x,float y,C c,float a=1,float t=1){
        float k=unit(t*2.7f),h=unit((t-.37f)/.63f);
        Stroke s[]={{-6,0,-6+4*k,4*k},{-6+4*k,4*k,-6+4*k+8*h,4*k-9*h}};
        mark(x,y,0,c,2,s,a);
    }
    void caret(float x,float y,float t,C c){
        constexpr Stroke s[]={{-4,-2,0,2},{0,2,4,-2}};
        mark(x,y,3.141593f*t,c,1.35f,s);
    }
};
struct Opacity {
    Paint& g;float old;
    Opacity(Paint& g,float factor):g(g),old(g.alpha){g.alpha*=unit(factor);}
    ~Opacity(){g.alpha=old;}
};
struct Motion {
    float v{},from{},target{},at=-999,duration=1;
    float to(float goal,float time,float len=12){
        if(target!=goal){from=v;at=time;target=goal;duration=len;}
        return v=mix(from,target,smooth((time-at)/duration));
    }
};
}


