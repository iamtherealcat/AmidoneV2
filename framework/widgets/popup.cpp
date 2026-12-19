#include "../headers/menu.hpp"
namespace amidone {
const char* option(int,int);
static C rgb(float h,float s,float v){
 float r,g,b;ImGui::ColorConvertHSVtoRGB(h,s,v,r,g,b);
 return (C(r*255+.5f)<<16)|(C(g*255+.5f)<<8)|C(b*255+.5f);
}
void Menu::setColor(float h,float s,float v){
 hsv[0]=h;hsv[1]=s;hsv[2]=v;
 accent=rgb(h,s,v);secondary=rgb(h,s,std::max(.03f,v*.205f));
}
void Menu::show(Popup p,Box b,int id){
 popup=p;popAt=now;hit=false;popBox=b;popupId=id;
 if(p==Popup::Picker){
  auto c=id==14?accent:secondary;
  ImGui::ColorConvertRGBtoHSV((c>>16)/255.f,((c>>8)&255)/255.f,(c&255)/255.f,hsv[0],hsv[1],hsv[2]);
 }
 if(p==Popup::Tags)activeList=true;
}
void Menu::overlay(){
 if(popup==Popup::None)return;
 float t=out((now-popAt)/.19f);
 Opacity o(*this,t);
 Box b=popBox;
 if(popup==Popup::Picker&&!playing){
  if(hit&&Box{b.x,b.y,178,22}.has(mx,my)&&my<b.y+10)pickerDrag=3;
  if(pickerDrag==3&&down){
   auto delta=ImGui::GetIO().MouseDelta;
   if(!hit){popBox.x=std::clamp(popBox.x+delta.x/scale,0.f,772.f);popBox.y=std::clamp(popBox.y+delta.y/scale,0.f,366.f);}
   b=popBox;
  }
 }
 b.y+=5*(1-t);
 box(b,6,blend(0x101014,0xc0b6b3,theme),popup==Popup::Tags?.87f:.98f);
 edge(b,6,border(),.44f);
 if(popup==Popup::Choices){
  int current=value(popupId).number;
  for(int j=0;j<4;j++){
   Box item{b.x+4,b.y+4+j*30.f,b.w-8,30};
   if(over(item))fabric(item,.44f);
   if(j==current)disc(item.x+8,item.cy(),2.4f,accent);
   label(item.x+(j==current?16:6),item.cy(),option(popupId,j),10.5f,fg(),j==current?2:0);
   if(click(item)){
    value(popupId).number=j;
    if(popupId==16&&j)setColor(j==1?.8f:j==2?.09f:.56f,.71f,1);
    show(Popup::None);break;
   }
  }
 }else if(popup==Popup::Picker){
  Box square{b.x+10,b.y+10,157,157},strip{b.x+10,b.y+173,157,10};
  if(click(square))pickerDrag=1;
  if(click(strip.expand(3)))pickerDrag=2;
  if(down&&!playing&&(pickerDrag==1||pickerDrag==2)){
   if(pickerDrag==1){hsv[1]=unit((mx-square.x)/157);hsv[2]=1-unit((my-square.y)/157);}
   if(pickerDrag==2)hsv[0]=1-unit((mx-strip.x)/157);
   if(popupId==14)setColor(hsv[0],hsv[1],hsv[2]);else secondary=rgb(hsv[0],hsv[1],hsv[2]);
  }
  gradient(square,3,white,rgb(hsv[0],1,1),true);
  gradient(square,3,0,0,false,0,1);
  for(int k=0;k<6;k++)gradient({strip.x+157*k/6.f,strip.y,157/6.f+.35f,10},0,rgb(1-k/6.f,1,1),rgb(1-(k+1)/6.f,1,1),true);
  ring(square.x+157*hsv[1],square.y+157*(1-hsv[2]),4.6f,white,.84f,1.3f);
  ring(strip.x+157*(1-hsv[0]),strip.cy(),3.4f,white,.95f,1.3f);
 }else{
  for(int j=0;j<2;j++){
   Box tab{b.x+9+j*73.f,b.y+7,61,29};
   if(j==int(activeList)){fabric(tab,.53f);box({tab.cx()-8,tab.y+27,15,2},1,accent);}
   label(tab.cx(),tab.cy(),j?"Active":"Disabled",10.5f,fg(),1,.5f);
   if(click(tab))activeList=j==1;
  }
  float x=b.x+7,y=b.y+50;
  for(int i=0;i<12;i++){
   bool& active=i<10?tags[i].active:bars[i-10];
   if(active!=activeList)continue;
   string name=i<10?tags[i].name:i==10?"Health":"Armor";
   float w=width(name,10.4f);
   if(x+w>b.x+b.w-4||(i==10&&x>b.x+8)){x=b.x+7;y+=19;}
   Box labelBox{x,y-9,w+4,18};
   label(x,y,name,10.4f,over(labelBox)?accent:fg());
   if(click(labelBox)){active=!active;break;}
   x+=w+6;
  }
 }
}
void Menu::preview(Box b){
 fabric(b,1,3,1,true);
 Box setting{b.x+b.w-27,b.y+3,23,24};
 symbol(10,setting.cx(),setting.cy(),over(setting)?accent:white);
 if(click(setting))show(Popup::Tags,{609,76,195,112});
 float x=b.cx(),y=b.cy();
 Box rect{x-50,y-101,100,202};
 edge(rect.expand(1),1,0x0c0b09);edge(rect,1,0xf0f0f0);
 if(bars[0])box({x-59,y-101,4,202},0,0xff3439);
 if(bars[1])box({x+54,y-101,4,202},0,0x2995ff);
 int counts[4]{};
 for(int i=0;i<10;i++){
  auto& tag=tags[i];if(!tag.active)continue;
  float px=x,py=y;int side=tag.side,n=counts[side]++;
  float w=width(tag.name,10.2f);
  if(side==0)py-=111+15*n;
  if(side==3)py+=112+15*n;
  if(side==1||side==2){py+=-94+15*n;px+=(side==1?-1:1)*(61+w/2);}
  if(click({px-w/2-2,py-7,w+4,14}))tagDrag=i;
  if(!playing&&tagDrag==i){
   px=mx;py=my;
   if(!down){
    tag.side=my<y-95?0:my>y+95?3:mx<x?1:2;
    tagDrag=-1;
   }
  }
  if(playing){
   const int start[]={4660,-1,4810,-1,-1,-1,4600,4760,-1,-1};
   if(start[i]>=0){
    float k=(now*60/1.001f-start[i])/30;
    if(k>=0&&k<1){
     float ex=i==6?559.f:i==0?470.f:i==7?559.f:646.f;
     float ey=i==6?218.f:i==0?235.f:i==7?441.f:235.f;
     px=mix(px,ex,smooth(k));py=mix(py,ey,smooth(k));
    }
   }
  }
  label(px+1,py+1,tag.name,10.2f,0x000000,1,.5f);
  label(px,py,tag.name,10.2f,tagDrag==i?accent:white,1,.5f);
 }
}
}


