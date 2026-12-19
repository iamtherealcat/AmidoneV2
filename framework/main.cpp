#include "headers/menu.hpp"
#include "headers/render.hpp"
#include "headers/marble.hpp"


#include "../thirdparty/imgui/imgui_impl_win32.h"
#include "../thirdparty/imgui/imgui_impl_dx11.h"
#include "data/oni_dx11.hpp"
#include <windows.h>
#include <filesystem>
#include <chrono>
#include <fstream>
#include <string>
#include <string_view>
#include <algorithm>
#include <charconv>
#include <cwchar>

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND,UINT,WPARAM,LPARAM);
namespace {
using namespace amidone;

LRESULT CALLBACK WindowProc(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp) {
    if(ImGui::GetCurrentContext() && ImGui_ImplWin32_WndProcHandler(hwnd,msg,wp,lp)) return 1;
    if(msg==WM_ERASEBKGND)return 1;
    if(msg==WM_DESTROY) {
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd,msg,wp,lp);
}

Fonts LoadFonts(HINSTANCE instance) {
    Fonts fonts{};
    auto* atlas=ImGui::GetIO().Fonts;
    static const ImWchar symbols[]{0xf000,0xf8ff,0};
    for(int i=0;i<6;++i) {
        HRSRC info=FindResourceW(instance,MAKEINTRESOURCEW(101+i),RT_RCDATA);
        if(!info)return {};
        const auto size=SizeofResource(instance,info);
        auto* bytes=LockResource(LoadResource(instance,info));
        if(!bytes)return {};
        ImFontConfig cfg;
        cfg.FontDataOwnedByAtlas=false;
        cfg.OversampleH=3;
        cfg.OversampleV=2;
        cfg.RasterizerMultiply=i>=4?1.f:1.03f;
        fonts[i]=atlas->AddFontFromMemoryTTF(bytes,static_cast<int>(size),i>=4?18.f:i==3?38.f:i==2?18.f:15.f,&cfg,i>=4?symbols:nullptr);
    }
    return fonts;
}

constexpr int W=950,H=564;

int Run(HINSTANCE instance,std::wstring_view args){
    // The mode is read without quotes, with tabs as spaces and without spaces around it, so a script that passes
    // "--capture 1.4" as one quoted argument gets the same run as the plain command line.
    std::wstring mode(args);
    std::erase(mode,L'"');std::replace(mode.begin(),mode.end(),L'\t',L' ');
    mode.erase(0,mode.find_first_not_of(L' '));mode.erase(mode.find_last_not_of(L' ')+1);
    // "--capture 1.4" renders the capture frames at that window scale into work/previews/x1.4. The scale must be a
    // number from 0.5 to 3, written with a point or a decimal comma; anything else ends the program with code 9.
    float captureScale=1;
    if(mode.starts_with(L"--capture ")){
        std::wstring text(mode.substr(10));
        std::replace(text.begin(),text.end(),L',',L'.');
        wchar_t* end=nullptr;const double value=std::wcstod(text.c_str(),&end);
        while(*end==L' ')++end;
        if(end==text.c_str()||*end||!(value>=.5&&value<=3))return 9;
        captureScale=float(value);mode=L"--capture";
    }
    bool replay=mode==L"--replay",capture=mode==L"--capture",smoke=mode==L"--smoke"||mode==L"--smoke-test";
    bool test=replay||capture||smoke;
    bool inputs=mode==L"--input-test";test|=inputs;

    ImGui_ImplWin32_EnableDpiAwareness();
    WNDCLASSEXW wc{};
    wc.cbSize=sizeof(wc);wc.lpfnWndProc=WindowProc;wc.hInstance=instance;
    wc.hCursor=LoadCursorW(nullptr,IDC_ARROW);wc.lpszClassName=L"AmidoneV2Preview";
    if(!RegisterClassExW(&wc))return 1;
    RECT area{};SystemParametersInfoW(SPI_GETWORKAREA,0,&area,0);
    float scale=(test||inputs)?(capture?captureScale:1.f):std::min({1.4f,(area.right-area.left-16.f)/W,(area.bottom-area.top-16.f)/H});
    int width=int(W*scale),height=int(H*scale);
    HWND hwnd=CreateWindowExW(test?0:WS_EX_NOREDIRECTIONBITMAP,wc.lpszClassName,L"AmidoneV2",WS_POPUP|WS_MINIMIZEBOX|WS_SYSMENU,
        std::min(area.right-width,area.left+int((area.right-area.left-706*scale)/2)),area.top+(area.bottom-area.top-height)/2,width,height,nullptr,nullptr,instance,nullptr);
    if(!hwnd)return 1;
    dx11::Render render;
    if(!render.Init(hwnd,!test))return 2;
    oni_profile::Texture profile;
    if(!profile.load(render.device.Get()))return 15;
    ImGui::CreateContext();
    auto& io=ImGui::GetIO();
    io.IniFilename=io.LogFilename=nullptr;
    auto fonts=LoadFonts(instance);
    if(!fonts[5])return 3;
    if(!ImGui_ImplWin32_Init(hwnd)||!ImGui_ImplDX11_Init(render.device.Get(),render.context.Get()))return 4;
    Menu menu(fonts);

    dx11::Marble marble;
    if(!marble.init(render,scale))return 5;
    menu.surfaceId=reinterpret_cast<ImTextureID>(marble.image.Get());
    menu.surfaceSize={float(marble.width),float(marble.height)};
    menu.scale=scale;
    POINT offset{};bool moving=false;
    int status=0;
    io.ConfigInputTrickleEventQueue=false;
    // the shortest text that reads back as the same float, so two different scales never share a folder
    char folder[32]="x";*std::to_chars(folder+1,folder+sizeof folder-1,captureScale).ptr=0;
    const auto shots=captureScale==1?std::filesystem::path("work/previews"):std::filesystem::path("work/previews")/folder;
    if(capture)std::filesystem::create_directories(shots);
    RECT previous{-1,-1,-1,-1};
    for(int i=0;!menu.close&&(!test||i<(inputs?360:7364));++i){
        if(!test&&!render.Wait()){status=8;break;}
        MSG msg{};
        while(PeekMessageW(&msg,nullptr,0,0,PM_REMOVE)){
            if(msg.message==WM_QUIT){menu.close=true;break;}
            TranslateMessage(&msg);DispatchMessageW(&msg);
        }
        if(menu.close)break;
        if(!test&&IsIconic(hwnd)){WaitMessage();continue;}
        ImGui_ImplDX11_NewFrame();ImGui_ImplWin32_NewFrame();
        if(test)io.DeltaTime=1.001f/60;
        if(inputs){
            io.AddFocusEvent(true);
            auto click=[&](int f,float x,float y){if(i==f||i==f+1){io.AddMousePosEvent(x,y);io.AddMouseButtonEvent(0,i==f);}};
            click(5,386,129);click(10,314,196);click(15,374,235);click(32,306,356);
            click(42,568,126);click(55,675,156);click(74,871,302);click(84,230,32);
            click(89,55,153);click(140,682,121);click(158,642,124);click(167,299,331);
            if(i==170){io.AddMousePosEvent(643,236);io.AddMouseButtonEvent(0,true);}
            if(i==171)io.AddMousePosEvent(558,219);
            if(i==172)io.AddMouseButtonEvent(0,false);
            click(180,42,115);click(230,337,161);click(244,45,79);
            click(300,326,445);if(i==308||i==309)io.AddKeyEvent(ImGuiKey_Space,i==308);
            click(320,238,28);
        }
        io.DisplaySize={float(W),float(H)};
        ImGui::NewFrame();
        ImVec2 raw=io.MousePos;
        if(io.MousePos.x>-1e8f){io.MousePos.x/=scale;io.MousePos.y/=scale;}
        menu.draw(test&&!inputs?i:-1);
        io.MousePos=raw;
        ImGui::Render();
        if(inputs){
            if((i==40&&(!menu.value(0).number||menu.value(2).number<140||menu.value(3).number!=3))||
               (i==80&&(!menu.lightMode||menu.popup!=Popup::Picker||menu.accent==0xdf73fa))||
               (i==145&&(menu.page!=2||menu.popup!=Popup::Tags))||(i==162&&menu.tags[0].active)||
               (i==176&&menu.tags[6].side!=0)||(i==240&&(!menu.value(32).number||menu.page!=1))||(i==313&&menu.value(9).key!=ImGuiKey_Space)||
               (i==335&&menu.sub!=1)){status=10000+i;break;}
            continue;
        }
        if(test){
            if((i==1940&&!menu.lightMode)||(i==4750&&menu.page!=2)||(i==6300&&menu.page!=1)||
               (i==6850&&menu.page!=0)||(i>0&&!ImGui::GetDrawData()->TotalVtxCount)){status=20000+i;break;}
            bool still=false;
            for(int n:{315,720,1200,1550,1920,2250,2580,2880,3300,3600,3900,4200,4320,4620,5040,5280,5700,6060,6180,6300,6420,6540,6780,7020})still|=n==i;
            if(!replay&&!still)continue;
        }else{
            if(menu.drag){
                RECT rect{};GetWindowRect(hwnd,&rect);GetCursorPos(&offset);
                offset.x-=rect.left;offset.y-=rect.top;moving=true;
            }
            if(!io.MouseDown[0])moving=false;
            if(moving){
                POINT p{};GetCursorPos(&p);
                SetWindowPos(hwnd,nullptr,p.x-offset.x,p.y-offset.y,0,0,SWP_NOSIZE|SWP_NOZORDER|SWP_NOACTIVATE);
            }
            Box b=menu.popBox;
            RECT areaPopup{};
            if(menu.hidden)areaPopup={-1,0,0,0};else if(menu.popup!=Popup::None)areaPopup={LONG(b.x*scale),LONG(b.y*scale),LONG((b.x+b.w)*scale+1),LONG((b.y+b.h+6)*scale+1)};
            if(!EqualRect(&areaPopup,&previous)){
                HRGN region=menu.hidden?CreateRectRgn(0,0,1,1):CreateRectRgn(0,0,int(706*scale+1),height);
                if(areaPopup.right>0){
                    HRGN extra=CreateRectRgnIndirect(&areaPopup);
                    CombineRgn(region,region,extra,RGN_OR);DeleteObject(extra);
                }
                if(!SetWindowRgn(hwnd,region,TRUE))DeleteObject(region);
                previous=areaPopup;
            }
        }
        marble.draw(render,menu.now,menu.accent,menu.usedSharp,menu.usedSoft);
        auto* data=ImGui::GetDrawData();
        if(scale!=1){
            data->DisplaySize={float(width),float(height)};
            data->ScaleClipRects({scale,scale});
            for(auto* list:data->CmdLists)for(auto& pt:list->VtxBuffer){pt.pos.x*=scale;pt.pos.y*=scale;}
        }
        render.Draw();
        if(test){
            if(replay&&!render.Capture(0,0,W,H)){status=7;break;}
            if(capture&&!render.Capture(0,0,width,height,shots/(std::to_string(i)+".png"))){status=7;break;}
        }else{
            if(!render.Present()){status=8;break;}
            if(!i)ShowWindow(hwnd,SW_SHOW);
        }
    }
    ImGui_ImplDX11_Shutdown();ImGui_ImplWin32_Shutdown();ImGui::DestroyContext();
    if(IsWindow(hwnd))DestroyWindow(hwnd);
    UnregisterClassW(wc.lpszClassName,instance);
    return status;
}
}
int WINAPI wWinMain(HINSTANCE instance,HINSTANCE,PWSTR args,int){
    if(FAILED(CoInitializeEx(nullptr,COINIT_APARTMENTTHREADED)))return 1;
    int result=Run(instance,args);CoUninitialize();return result;
}


