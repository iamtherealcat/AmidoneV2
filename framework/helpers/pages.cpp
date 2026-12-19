#include "../headers/menu.hpp"
namespace amidone {
void Menu::pageView(){
 Box left{135,64,278,488},right{420,64,278,488};
 const char* general="Configure general game settings";
 const char* visual="Customize UI colors";
 switch(page){
 case 0:
  panel(left,0,"Game Settings",general,{
   {0,"Enable Game Mode"},{1,"Use VSync"},{2,"Max FPS",Slider,240," FPS"},
   {3,"Graphics Quality",Combo},{4,"Reset Settings",Action},{5,"Master Volume",Slider,100,"%"},
   {6,"Enable 3D Audio"},{7,"Mute Background Music"},{8,"Audio Output",Combo},
   {9,"Move Forward",Bind},{10,"Move Backward",Bind},{11,"Jump",Bind},{12,"Crouch",Bind},
   {26,"Enable Motion Blur"},{27,"Show Subtitles"},{28,"Subtitle Size",Slider,30," px"},{29,"Enable Crosshair"}});
  panel(right,1,"Visual Customization",visual,{
   {13,"Change color theme",Theme},{14,"Primary Color",Color},{15,"Enable Dark Mode"},
   {16,"UI Themes",Combo},{17,"Enable Low Latency Mode"},{18,"Packet Rate",Slider,120," ms"},
   {19,"Enable Network Diagnostics"},{20,"Enable Debug Mode"},{21,"Clear Cache",Action},{22,"Log Level",Combo},
   {23,"Accent Color",Color},{24,"Rounded Corners"},{25,"Corner Radius",Slider,20," px"},{30,"Reduce Motion"}},11);
  break;
 case 1:{
  const char* caption="The is description for child";
  left.h=right.h=314;
  panel(left,2,"Triggerbot",caption,{{31,"Color mesh",Color},{32,"Enable Triggerbot"},{33,"Ignore Animals"},{34,"Visible Only"},
    {35,"Burst Mode"},{37,"Sequential Fire"},{38,"Triggerbot Distance",Slider},{39,"Minimum Damage",Slider},
    {41,"Fire Delay",Slider},{42,"Post Shot Sleep",Slider},{36,"Activation",Combo},{44,"Hit Conditions",Combo}},2);
  panel(right,3,"Aimbot Settings",caption,{{46,"Use Global Configs"},{40,"Aimbot Category",Combo},{47,"Target Nearest Bone"},
    {43,"Preferred Hitboxes",Combo},{48,"Silent Aim Hitchance",Slider,100,"%"},{45,"Aiming Method",Combo},
    {49,"Aim Smoothing",Slider},{50,"Aiming FOV",Slider,180},{51,"Target Range",Slider},{52,"Display Status"}},2);
  panel({135,386,563,166},4,"Visual Assist",caption,{{53,"Draw FOV Circle"},{54,"Draw Target Line"},{55,"Show Predicted Point"},
    {56,"Highlight Locked Target"},{57,"Line Thickness",Slider,8," px"}},2);
  break;}
 case 2:
  panel(left,5,"Game Settings",general,{});
  panel(right,6,"Esp Preview",visual,{},11);
  break;
 case 3:
  panel(left,7,"Tracking","Local preview settings",{{58,"Display Path"},{59,"History",Slider,30," s"},{60,"Show Markers"}},3);
  panel(right,8,"Appearance",visual,{{14,"Primary Color",Color},{23,"Accent Color",Color},{25,"Corner Radius",Slider,20," px"}},11);break;
 case 4:
  panel(left,9,"Dashboard","Display preferences",{{61,"Show Frame Rate"},{62,"Show Clock"},{63,"Show Session Time"}},4);
  panel(right,10,"Performance",general,{{1,"Use VSync"},{2,"Max FPS",Slider,240," FPS"},{3,"Graphics Quality",Combo}},10);break;
 case 5:
  panel(left,11,"Preferences",visual,{{13,"Change color theme",Theme},{14,"Primary Color",Color},{16,"UI Themes",Combo},{24,"Rounded Corners"},{25,"Corner Radius",Slider,20," px"}},5);
  panel(right,12,"Audio","Configure audio settings",{{5,"Master Volume",Slider,100,"%"},{6,"Enable 3D Audio"},{7,"Mute Background Music"},{8,"Audio Output",Combo}},10);break;
 case 6:
  panel(left,13,"Logic",general,{{17,"Enable Low Latency Mode"},{18,"Packet Rate",Slider,120," ms"},{19,"Enable Network Diagnostics"}},6);
  panel(right,14,"Diagnostics","Local interface settings",{{20,"Enable Debug Mode"},{22,"Log Level",Combo},{21,"Clear Cache",Action}},10);break;
 case 7:
  panel(left,15,"Entities","Preview options",{{64,"Show Names"},{65,"Display Distance"},{66,"Show Indicators"}},7);
  panel(right,16,"Esp Preview",visual,{},11);break;
 case 8:
  panel(left,17,"Navigation","Keyboard bindings",{{9,"Move Forward",Bind},{10,"Move Backward",Bind},{11,"Jump",Bind},{12,"Crouch",Bind}},8);
  panel(right,18,"Settings",general,{{0,"Enable Game Mode"},{4,"Reset Settings",Action}},10);break;
 }
}
}
