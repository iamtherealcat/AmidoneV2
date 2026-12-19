#include "../headers/menu.hpp"
namespace amidone {
void Menu::timeline(int f){
 auto ramp=[&](int a,int b){return smooth((f-a)/float(b-a));};
 auto during=[&](int a,int b){return f>=a&&f<b;};
 auto toggle=[&](int id,int frame){value(id).number=f>=frame;};
 toggle(0,333);toggle(1,386);
 value(2).number=30+int(210*ramp(434,524)-124*ramp(1982,2134)+53*ramp(2224,2325));
 value(3).number=f>=943?3:0;
 value(5).number=int(100*ramp(1132,1197));
 toggle(6,1236);toggle(7,1280);toggle(9,1410);toggle(10,1475);toggle(12,1640);
 if(f>=1510)value(10).key=ImGuiKey_Space;
 if(f>=1580)value(11).key=ImGuiKey_LeftAlt;
 if(during(1550,1580))binding=11;else binding=-1;
 dest[0]=67*(ramp(1325,1350)-ramp(1665,1700))+143*(ramp(6000,6040)-ramp(6060,6100));
 lightMode=during(1900,2384)||during(3594,4170)||f>=6698;
 toggle(15,2420);toggle(17,4035);
 struct ColorKey{int frame;float h,s,v;};
 static ColorKey colors[]={{0,146,.53f,1},{2670,146,.53f,1},{2710,157,.56f,1},{2820,81,.57f,1},{2880,40,.6f,1},{2940,9,.59f,1},{3000,6,.55f,1},{3060,7,1,1},{3120,6,.14f,1},{3180,0,.09f,1},{3240,0,.02f,.11f},{3300,0,.02f,.27f},{3390,0,.03f,.28f},{3480,127,.09f,.29f},{3540,130,.72f,1},{3780,130,.72f,1},{3840,45,.76f,1},{3900,17,.765f,1},{6920,17,.765f,1},{6950,17,.1f,.12f},{7010,17,.1f,.22f},{7065,17,0,.27f},{7364,17,0,.27f}};
 for(int j=1;j<int(std::size(colors));j++)if(f<=colors[j].frame){
  auto& a=colors[j-1];auto& b=colors[j];float k=ramp(a.frame,b.frame);
  setColor(mix(a.h,b.h,k)/180,mix(a.s,b.s,k),mix(a.v,b.v,k));break;
 }
 if(f==4220||f==5775)navigate(2);
 if(f==5858||f==6572)navigate(0);
 if(f==6090)navigate(1);
 if(f==5762)config().panels[6]=false;
 if(f==5790)config().panels[6]=true;
 if(f>=4630)tags[6].side=0;
 if(f>=4690)tags[0].side=1;
 if(f>=4790)tags[7].side=3;
 if(f>=4850)tags[2].side=2;
 if(f>=5120)tags[0].active=false;
 if(f>=5190)tags[1].active=false;
 if(f>=5270)tags[2].active=false;
 if(f>=5325)tags[3].active=false;
 if(f>=5400)tags[4].active=false;
 if(f>=5470)tags[0].active=true;
 toggle(32,6230);toggle(33,6243);toggle(34,6260);toggle(35,6315);
 dest[2]=149*(ramp(6130,6151)-ramp(6185,6211));
 if(f>6480)value(43).number=2;
 Popup newPopup=Popup::None;Box b{};int id=0;
 if(during(650,955)){newPopup=Popup::Choices;id=3;b={254,251,149,128};}
 if(during(6360,6480)){newPopup=Popup::Choices;id=43;b={539,258,149,128};}
 if(during(2514,4010)&&!during(3530,3685)||during(6760,7128)){
  newPopup=Popup::Picker;id=14;
  b={mix(496,768,ramp(2600,2695)),126,178,198};
 }
 if(during(5100,5510)||during(5640,5740)){newPopup=Popup::Tags;b={609,76,195,112};}
 if(popup!=newPopup)show(newPopup,b,id);
 popBox=b;
}
}

