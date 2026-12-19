#include "headers/menu.hpp"
#include "data/oni.hpp"
namespace amidone {
void Menu::fabric(Box b,float strength,float r,float fill,bool blurred){
 if(strength<.001f||fill<=0)return;
 (blurred?usedSoft:usedSharp)=true;
 // One texel per screen pixel: window units times the scale, the soft half starts at half the height. A box near the
 // right or lower edge takes its pattern from further left or up. That shift is rounded to whole texels, so every pixel
 // still meets the centre of one texel, and it stays half a texel away from the other half for the bilinear filter.
 const float k=scale,half=surfaceSize.y*.5f;
 const float u=std::min(b.x,706-b.w),v=std::clamp(b.y,1.f,std::max(1.f,563.f-b.h));
 const float sx=std::round((b.x-u)*k),low=std::ceil((b.y+b.h)*k-half+.5f),high=std::floor(b.y*k-.5f);
 float sy=std::round((b.y-v)*k);
 if(low<=high)sy=std::clamp(sy,low,high);
 const auto uv=V((b.x*k-sx)/surfaceSize.x,((blurred?half:0)+b.y*k-sy)/surfaceSize.y);
 dl->AddImageRounded(surfaceId,p(b.x,b.y),p(b.x+b.w*fill,b.y+b.h),uv,
   {uv.x+b.w*fill*k/surfaceSize.x,uv.y+b.h*k/surfaceSize.y},col(white,strength),r);
}
void Menu::symbol(int i,float x,float y,C c,float a){
 Opacity opacity(*this,a);
 auto l=[&](float u,float v,float s,float t){line(x+u,y+v,x+s,y+t,c,1,1.35f);};
 auto o=[&](float u,float v,float r){ring(x+u,y+v,r,c,1,1.35f);};
 if(i==0){o(0,0,6);l(-8,0,-4,0);l(4,0,8,0);l(0,-8,0,-4);l(0,4,0,8);disc(x,y,1,c);}
 if(i==1){globe(x,y,7,c);l(-6,-3,6,-3);l(-6,3,6,3);}
 if(i==2){dl->AddBezierCubic(p(x-7,y),p(x-4,y-6),p(x+4,y-6),p(x+7,y),col(c),1.4f);
  dl->AddBezierCubic(p(x-7,y),p(x-4,y+6),p(x+4,y+6),p(x+7,y),col(c),1.4f);o(0,0,1.8f);}
 if(i==3){o(-5,-5,1.8f);o(5,5,1.8f);l(-1,-5,4,-5);l(4,0,-3,0);l(-3,5,1,5);
  arc(x+4,y-2.5f,2.5f,-1.57f,1.57f,c,1,1.3f);arc(x-3,y+2.5f,2.5f,1.57f,4.71f,c,1,1.3f);}
 if(i==4||i==6){arc(x,y,7,i==4?0:.1f,i==4?6.28f:5.1f,c,1,1.3f);o(0,0,1.8f);l(1,-1,5,-5);
  for(int j=0;j<4;j++)disc(x+5*cosf(j*.8f+3),y+5*sinf(j*.8f+3),.85f,c);}
 if(i==5){dl->AddEllipse(p(x,y-5),{7,2},col(c),0,24,1.3f);arc(x,y,7,-.3f,3.44f,c,1,1.3f);disc(x-3,y,1,c);disc(x+3,y,1,c);l(-2,3,2,3);}
 if(i==7){o(0,-4,3.2f);dl->AddBezierCubic(p(x-6,y+7),p(x-6,y-1),p(x+6,y-1),p(x+6,y+7),col(c),1.35f);}
 if(i==8){o(0,-3,1.7f);l(-4,7,0,-2);l(5,7,0,-2);l(0,-7,0,-5);l(-3,4,5,1);}
 if(i==10){for(int j=0;j<3;j++){float yy=-5+j*5.f,d=j==1?3.f:-3.f;l(-8,yy,d-2,yy);l(d+2,yy,8,yy);o(d,yy,1.5f);}}
 if(i==11){arc(x,y,8,1.36f,6.42f,c,1,1.6f);l(8,1,3,1);l(3,1,2,8);disc(x-4,y,1.3f,c);disc(x-2,y-4,1.2f,c);disc(x+3,y-4,1.3f,c);}
}
void Menu::navigate(int id){
 if(next==id)return;
 previous=page;next=id;slideAt=now;binding=slider=tagDrag=-1;show(Popup::None);
}
void Menu::keys(){
 if(binding>=0&&hit)binding=-1;
 if(binding>=0){
  for(int k=ImGuiKey_NamedKey_BEGIN;k<ImGuiKey_MouseLeft;++k)if(ImGui::IsKeyPressed((ImGuiKey)k,false)){
   auto& f=value(binding);
   f.key=(k==ImGuiKey_Escape||k==ImGuiKey_Backspace)?ImGuiKey_None:(ImGuiKey)k;
   binding=-1;break;
  }
 }else if(ImGui::IsKeyPressed(ImGuiKey_Escape)){
  if(popup!=Popup::None)show(Popup::None);else close=true;
 }
 if(binding<0&&ImGui::IsKeyPressed(ImGuiKey_Insert))hidden=!hidden;
}
void Menu::draw(int frame){
 auto& io=ImGui::GetIO();playing=frame>=0;
 now=playing?frame*1.001f/60:now+std::min(.06f,io.DeltaTime);dt=std::min(.06f,io.DeltaTime);
 dl=ImGui::GetBackgroundDrawList();alpha=1;X=Y=0;usedSharp=usedSoft=false;
 mx=io.MousePos.x;my=io.MousePos.y;hit=!playing&&ImGui::IsMouseClicked(0);down=!playing&&io.MouseDown[0];
 drag=hand=false;
 if(playing)timeline(frame);else keys();
 if(hidden)return;
 if(!down){slider=-1;pickerDrag=0;}
 if(!playing&&popup!=Popup::None&&hit&&!popBox.expand(4).has(mx,my)){
  show(Popup::None);hit=false;
 }
 enabled=!playing&&popup==Popup::None&&binding<0;
 drag=hit&&over({356,0,350,55});
 theme=mix(theme,lightMode?1.f:0.f,1-expf(-dt*12));
 float appear=smooth(now/.32f);
 alpha=appear;
 gradient({0,0,706,564},12,blend(0x170e0a,0xcdbeb8,theme),blend(0x0c0c0e,0xbbb9b6,theme),true,.94f,.95f);
 glow({450,205,127,82},40,blend(0x80562b,0xffe6be,theme),.23f+.17f*theme,145);
 glow({152,277,125,202},52,blend(0x231215,0xf5caaa,theme),.16f,146);
 edge({.5f,.5f,705,563},11,border(),.28f);
 line(0,57,706,57,border(),.28f);line(128,57,128,564,border(),.28f);
 label(34,28,"V.2",32,fg(),2,0,.33f);
 int first=dl->VtxBuffer.Size;label(12,29,"AMIDONE",19.6f,accent,2);
 for(int j=first;j<dl->VtxBuffer.Size;j++){
  auto& v=dl->VtxBuffer[j];v.col=(v.col&0xff000000)|(col(blend(accent,secondary,smooth((v.pos.x-48)/83)))&0xffffff);
 }
 const char* tabs[]={"Enemies","Teammates","Self"};
 float px[]={135,210,293},pw[]={68,77,44};
 for(int i=0;i<3;i++){
  Box b{px[i],13,pw[i],30};
  float& f=nav[i+9];f=mix(f,i==sub?1.f:over(b)?.25f:0.f,1-expf(-dt*17));
  fabric(b,f*(1-.36f*theme));edge(b,3,white,.09f*f);
  glow({b.cx()-7,41,14,2},2,accent,.5f*f,10);box({b.cx()-7,41,14,2},1,accent,f);
  label(b.cx(),b.cy(),tabs[i],10.5f,blend(subtle(),white,f),1,.5f);
  if(click(b))sub=i;
 }
 const char* pages[]={"Combat","World","ESP","Tracking","Dashboard","Prefer","Logic","Entities","Navigation"};
 for(int i=0;i<9;i++){
  Box b{9,65.f+36.2f*i,109,31};
  float& t=nav[i];t=mix(t,i==next?1.f:over(b)?.28f:0.f,1-expf(-dt*15));
  fabric(b,t,2);
  for(float x:{9.f,115.f}){gradient({x,b.y,3,31},1,accent,accent,false,.95f*t,.03f*t);glow({x,b.y,2,8},1,accent,t*.36f,9);}
  symbol(i,30,b.cy(),blend(subtle(),accent,t));
  label(45,b.cy(),pages[i],10.6f,blend(subtle(),white,t));
  if(click(b))navigate(i);
 }
 disc(29,538,19,0x15151b);
 oni_profile::draw(dl,p(10,519),38,col(white));
 label(55,531,oni_profile::name,10.6f,white,1);label(55,544,"Moderator",10.6f,subtle());
 float t=unit((now-slideAt)/.61f);
 if(t>=.50f)page=next;
 float dir=next>=previous?1.f:-1.f;
 slideY=dir*(t<.5f?-510*smooth(t*2):510*(1-out(t*2-1)));
 enabled=enabled&&t>.91f;
 clip({129,58,576,498});Y=slideY;my-=Y;
 pageView();
 my+=Y;Y=0;pop();enabled=!playing;
 overlay();
 if(now-toastTime<1.6f){float k=smooth((now-toastTime)*6)*smooth((toastTime+1.6f-now)*5);
  box({260,514,192,32},6,0x111014,k);label(356,530,toast,11,white,1,.5f,k);}
 if(hand)ImGui::SetMouseCursor(ImGuiMouseCursor_Hand);
}
}


