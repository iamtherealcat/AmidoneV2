#pragma once
#include "controls.hpp"
namespace amidone {
struct Menu:Paint {
 explicit Menu(Fonts f):Paint{f}{}
 ImTextureID surfaceId{};
 ImVec2 surfaceSize{706,1128}; // texels: the 706 x 564 menu at its pixel scale, sharp half on top, soft half below
 bool usedSharp=false,usedSoft=false; // halves of the surface that this frame samples
 Settings prefs[3];
 Settings& config(){return prefs[sub];}
 Value& value(int id){return config().fields[id];}
 C accent=0xdf73fa,secondary=0x311735;
 float hsv[3]={.80f,.54f,.98f};
 bool close=false,drag=false,hidden=false,playing=false,lightMode=false,activeList=false;
 int page=0,sub=0,previous=0,next=0,binding=-1,slider=-1,tagDrag=-1,pickerDrag=0;
 int popupId=0,panelIndex=0;
 Popup popup=Popup::None;
 float theme=0,slideAt=-10,popAt=-10,toastTime=-10,scale=1,slideY=0,tagX=0,tagY=0;
 float scroll[30]{},dest[30]{},nav[12]{},knob[30]{};
 Box popBox{};
 string toast;
 std::array<Tag,10> tags={{{"Username",0},{"Distance",1},{"Flashed",1},{"Money",1},{"Zoom",1},{"Hit",1},{"Defusing",2},{"Scoped",2},{"Bomb",2},{"LC",2}}};
 bool bars[2]={true,true};
 C fg()const{return blend(0xeae8eb,0x353238,theme);}
 C subtle()const{return blend(0xc0babe,0x4c484a,theme);}
 C border()const{return blend(0x443e49,0x665f65,theme);}
 void fabric(Box,float,float r=3,float fill=1,bool blurred=false);
 void symbol(int,float,float,C,float=1);
 void show(Popup p,Box b={},int id=0);
 void message(const string& s){toast=s;toastTime=now;}
 void draw(int frame=-1);
 void pageView();
 void panel(Box,int,const char*,const char*,std::initializer_list<Row>,int icon=10);
 void row(const Row&,Box);
 void overlay();
 void preview(Box);
 void timeline(int frame);
 void navigate(int id);
 void keys();
 void setColor(float h,float s,float v);
};
}
