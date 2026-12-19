#pragma once
#include "paint.hpp"
#include <vector>
namespace amidone {
enum Kind {Toggle,Slider,Combo,Action,Color,Bind,Theme};
struct Row {
 int id;const char* title;Kind type=Toggle;int maximum=100;const char* suffix="";
 float height() const{return type==Combo?34.f:type==Action?(id==21?22.f:33.f):type==Theme?26.f:type==Color?26.f:29.f;}
};
struct Value {int number=0;float anim=0,hot=0;ImGuiKey key=ImGuiKey_None;};
struct Settings {
 std::array<Value,96> fields{};
 std::array<bool,30> panels{};
 Settings(){
  panels.fill(true);
  for(auto [id,v]:{std::pair{2,30},{3,0},{5,0},{8,0},{16,0},{22,0},{36,0},{40,0},{43,0},{45,1},{44,1},{47,1},{48,3}})fields[id].number=v;
 }
};
struct Tag {const char* name;int side;bool active=true;};
enum class Popup {None,Choices,Picker,Tags};
}

