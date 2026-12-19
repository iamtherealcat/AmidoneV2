#include "../headers/menu.hpp"
namespace amidone {
const char* option(int id,int item){
 static constexpr const char* regular[]={"Low","Medium","High","Ultra"};
 static constexpr const char* colors[]={"None","Violet","Amber","Ocean"};
 static constexpr const char* logs[]={"Error","Warning","Info","Debug"};
 return (id==16?colors:id==22?logs:regular)[std::clamp(item,0,3)];
}
void Menu::panel(Box b,int idx,const char* title,const char* caption,std::initializer_list<Row> rows,int icon){
 auto& on=config().panels[idx];float& amount=knob[idx];amount=mix(amount,on?1.f:0.f,1-expf(-dt*17));
 Box head{b.x,b.y,b.w,42},sw={b.x+b.w-38,b.y+11,25,20};
 box(b,3,blend(0x0e0e14,0xa9a3a8,theme),.24f);edge(b,3,border(),.26f);
 fabric(head,1);
 symbol(icon,b.x+22,b.y+21,accent,.75f);
 label(b.x+42,b.y+14,title,11.8f,white,2);
 label(b.x+42,b.y+28,caption,10,0xa29ca4);
 box({sw.x,sw.y+3,22,14},8,blend(0x302a31,accent,amount));
 disc(sw.x+7+amount*9,sw.y+10,4,0xe9e5e8);
 if(click(sw.expand(4)))on=!on;
 Box inside{b.x,b.y+42,b.w,b.h-42};
 if(amount<.003f)return;
 clip(inside);
 bool block=enabled; enabled=enabled&&on&&inside.has(mx,my);
 Opacity op(*this,amount);
 if(idx==6||idx==16)preview(inside);
 else{
  float extent=11;
  for(auto& spec:rows)extent+=spec.height()+4.4f;
  if(enabled&&ImGui::GetIO().MouseWheel!=0)dest[idx]-=ImGui::GetIO().MouseWheel*49;
  dest[idx]=std::clamp(dest[idx],0.f,std::max(0.f,extent-inside.h));
  scroll[idx]=mix(scroll[idx],dest[idx],1-expf(-dt*17));
  float y=inside.y+9-scroll[idx]+(1-amount)*24;
  for(auto& spec:rows){
   float h=spec.height();
   if(y+h>inside.y&&y<inside.y+inside.h)row(spec,{inside.x+10,y,inside.w-20,h});
   y+=h+4.4f;
  }
 }
 enabled=block;pop();
}
void Menu::row(const Row& r,Box b){
 auto& v=value(r.id);
 const Box dot{b.x+b.w-31,b.cy()-6,21,12};
 bool hot=over(b);
 if(hot)hand=true;
 bool clicked=hit&&hot;
 if(clicked){
  switch(r.type){
   case Toggle:v.number=!v.number;if(r.id==15)lightMode=!v.number;break;
   case Slider:slider=r.id;break;
   case Bind:if(mx<dot.x-3)binding=r.id;else v.number=!v.number;break;
   case Theme:lightMode=!lightMode;break;
   case Combo:show(Popup::Choices,{b.x+b.w-149,std::min(b.y+b.h+3,431.f),149,128},r.id);break;
   case Color:show(Popup::Picker,{std::min(759.f,b.x+b.w+65),std::clamp(b.cy()-32,5.f,355.f),178,198},r.id);break;
   case Action:
    if(r.id==4){config()=Settings{};message("Settings reset");}
    else message("Cache cleared");break;
  }
 }
 if(slider==r.id&&down)v.number=int((r.id==2?30:0)+unit((mx-b.x)/b.w)*(r.maximum-(r.id==2?30:0))+.5f);
 float goal=r.type==Slider?float(v.number-(r.id==2?30:0))/(r.maximum-(r.id==2?30:0)):r.type==Toggle||r.type==Bind?float(v.number):popup!=Popup::None&&popupId==r.id?1.f:0.f;
 v.anim=mix(v.anim,goal,1-expf(-dt*19));
 v.hot=mix(v.hot,hot?1.f:0.f,1-expf(-dt*17));
 float rounding=value(24).number?std::min(12.f,float(value(25).number)):3;
 box(b,rounding,blend(0x101018,0xdedbd6,theme),.14f+v.hot*.13f);
 edge(b,rounding,border(),.22f+.16f*v.hot);
 bool isSlider=r.type==Slider;
 float intensity=(1-theme*.33f);
 if(isSlider){
   fabric(b,intensity,rounding,v.anim);fabric(b,.35f*v.hot,rounding);
 }else fabric(b,intensity*std::max(v.anim,.34f*v.hot),rounding);
 C c=blend(fg(),white,isSlider?unit(v.anim*5):v.anim);
 if(r.type==Theme||r.type==Action){
  label(b.cx(),b.cy(),r.title,10.5f,subtle(),1,.5f);
  if(r.type==Theme)for(float x:{b.cx()-61,b.cx()+61})label(x,b.cy(),lightMode?"\xef\x86\x85":"\xef\x86\x86",10.5f,subtle(),4,.5f);
  return;
 }
 label(b.x+7,b.cy(),r.title,10.5f,c,1);
 switch(r.type){
 case Toggle:case Bind:{
  float k=v.anim;
  if(r.type==Bind){
   string name=binding==r.id?"...":v.key==ImGuiKey_None?"None":ImGui::GetKeyName(v.key);
   if(name=="LeftAlt"||name=="RightAlt")name="Alt";
   label(dot.x-4,b.cy(),name,10,blend(subtle(),0xf7ebff,k),0,1);
  }
  glow(dot,7,accent,k*.33f,13);
  box(dot,6,0x10131a,.08f);
  edge(dot,6,blend(border(),accent,k),.25f+.57f*k);
  disc(dot.x+5+k*11,b.cy(),2.85f,white);break;
 }
 case Slider:label(b.x+b.w-12,b.cy(),std::to_string(v.number)+r.suffix,10.5f,blend(subtle(),0xebdbea,smooth((v.anim-.8f)*5)),0,1);break;
 case Combo:{
  label(b.x+b.w-24,b.cy(),option(r.id,v.number),10.5f,blend(subtle(),0xebdbea,smooth((v.anim-.8f)*5)),0,1);
  caret(b.x+b.w-14,b.cy(),-.5f+.5f*v.anim,subtle());break;
 }
 case Color:{
  if(r.id==31)for(int j=0;j<4;j++)box({dot.x+10+(j%2)*7,dot.y-1+(j/2)*7,7,7},1,(j==0||j==3)?0x858588:0xd9d8da);
  else box({dot.x+10,dot.y-1,14,14},2,r.id==14?accent:secondary);
  break;
 }
 default:break;
 }
}
}



