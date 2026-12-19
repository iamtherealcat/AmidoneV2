#pragma once
#include "render.hpp"
#include "../../thirdparty/imgui/imgui.h"
namespace amidone::dx11 {
using Microsoft::WRL::ComPtr;
// Animated gold surface shared by all marble widgets. The texture holds the 706 x 564 window twice,
// sharp on top and soft (ESP preview) below, at the window's pixel scale.
struct Marble {
 ComPtr<ID3D11RenderTargetView> target;
 ComPtr<ID3D11ShaderResourceView> image;
 ComPtr<ID3D11PixelShader> sharp,soft;
 ComPtr<ID3D11VertexShader> vertex;
 ComPtr<ID3D11Buffer> constants;
 UINT width=706,height=1128;
 float scale=1;
 bool init(Render& r,float scale=1);
 // Renders the halves that this frame samples; with neither, the GPU does no work.
 void draw(Render& r,float time,unsigned color,bool top=true,bool bottom=true);
};
}
