#include "../headers/marble.hpp"
#include <d3dcompiler.h>
#include <cmath>
#include <cstdio>
namespace amidone::dx11 {
// Only the halves that the frame samples are rendered (none while the menu is hidden), each for every pixel of
// the scaled window, so the surfaces keep their detail when the window is enlarged. The sharp half averages four
// rotated-grid samples per pixel and fades out every wave that is finer than a pixel. Its colours follow the ramp
// measured in the 1440p recording: dark brown, saturated gold ribbons and highlights that stay golden instead of
// turning white.
static constexpr char shader[]=R"(
cbuffer Info:register(b0){float3 ink;float time;float scale;float split;float2 unused;}
float4 screen(uint i:SV_VertexID):SV_Position{return float4(i==2?3:-1,i==1?3:-1,0,1);}
// Gaussian line of width w, widened by the pixel footprint fw so that it neither breaks up nor flickers.
float stroke(float x,float w,float fw){float e=sqrt(w*w+.25*fw*fw);return w/e*exp(-x*x/(e*e));}
// Brightness of the marble at window position p: 0 between the ribbons, about 1 in the brightest folds.
float light(float2 p,float t){
 float2 q=p*float2(.020,.035)+float2(t*.28,sin(t*.4)*.36);
 float2 v=q;
 [unroll]for(int k=1;k<=5;k++){
  float u=float(k);
  v+=float2(1.09*sin(v.y*u*.92+t*.64+u),.9*cos(v.x*u*1.03-t*.94))/u;
  v=float2(v.x*.92-v.y*.392,v.x*.392+v.y*.92);
 }
 float z=v.x+.32*sin(v.y*2+t)+.24*cos(v.y*3.1-t*.58);
 float s=sin(z*1.29),w=abs(s),fw=fwidth(w),fz=fwidth(z);
 float vein=abs(sin(z*1.29+.17+.085*cos(q.x+q.y)));
 float3 keep=exp(-float3(1089,5041,16129)*fz*fz*.125);
 float grain=(keep.x*sin(33*z+2.5*sin(v.y))+.8*keep.y*sin(71*z+5*v.y)+.48*keep.z*sin(127*z-2*v.x))/2.28;
 float edge=.30+.08*sin(v.y*.9+t*.3),soft=max(.07,.5*fw);
 float ribbon=smoothstep(edge+soft,edge-soft,w)*(.70+.30*cos(clamp(s/edge,-1,1)*1.4+.5))*(.86+.14*grain)*1.05;
 float lines=.32*stroke(vein,.0894,fwidth(vein))+.12*stroke(w-.5,.0577,fw);
 float glow=.35*exp(-w*3);
 float strength=max(.17,.72+.27*sin(v.y*.7+q.y*.5+t*.4)+.11*cos(v.x*1.81-t));
 return (ribbon+lines+glow)*strength*.9;
}
float3 gold(float f){
 float k=saturate((f-.35)/.9);
 return ink*(.10+.90*min(f,1.15))+(1-ink)*(.22*k*k);
}
// Interleaved gradient noise of half an 8-bit step keeps the dark gradients free of bands.
float dither(float2 at){return (frac(52.9829189*frac(dot(at,float2(.06711056,.00583715))))-.5)/255;}
float4 sharp(float4 pos:SV_Position):SV_Target{
 float t=time*.43;
 float2 p=pos.xy/scale;
#if SAMPLES==4
 static const float2 offset[4]={float2(-.125,-.375),float2(.375,-.125),float2(.125,.375),float2(-.375,.125)};
 float3 c=0;
 [unroll]for(int i=0;i<4;i++)c+=gold(light(p+offset[i]/scale,t));
 c*=.25;
#else
 float3 c=gold(light(p,t));
#endif
 return float4(c+dither(pos.xy),1);
}
// The ESP preview uses a soft version. Its colour is a little less saturated, like the recording.
float4 soft(float4 pos:SV_Position):SV_Target{
 float t=time*.43;
 float2 b=float2(pos.x,pos.y-split)/scale*float2(.038,.029);
 b+=float2(sin(b.y+t)+.54*cos(2*b.x-t),cos(b.x-t)+.37*sin(2*b.y+t));
 float r=sin(b.x+b.y*.6+sin(b.y*1.6)+t);
 float3 base=float3(.024,.018,.024)+ink*.044;
 float3 c=base*.7+ink*(.03+.22*exp(-r*r*2.7)*(.68+.32*sin(b.y-t))+.07*pow(abs(cos(b.y-b.x)),4));
 c=lerp(c,(float3)dot(c,float3(.299,.587,.114)),.25)*1.1;
 return float4(c+dither(pos.xy),1);
}
)";
bool Marble::init(Render& r,float windowScale){
 auto d=r.device.Get();
 scale=windowScale>0?windowScale:1;
 width=UINT(std::ceil(706*scale-.001f));
 height=2*UINT(std::ceil(564*scale-.001f));
 D3D11_TEXTURE2D_DESC desc{};
 desc.Width=width;desc.Height=height;desc.MipLevels=desc.ArraySize=desc.SampleDesc.Count=1;
 desc.Format=DXGI_FORMAT_R16G16B16A16_FLOAT;desc.BindFlags=D3D11_BIND_RENDER_TARGET|D3D11_BIND_SHADER_RESOURCE;
 ComPtr<ID3D11Texture2D> texture;
 if(FAILED(d->CreateTexture2D(&desc,nullptr,&texture))||FAILED(d->CreateRenderTargetView(texture.Get(),nullptr,&target))||FAILED(d->CreateShaderResourceView(texture.Get(),nullptr,&image)))return false;
 D3D11_BUFFER_DESC b{};b.ByteWidth=32;b.BindFlags=D3D11_BIND_CONSTANT_BUFFER;
 if(FAILED(d->CreateBuffer(&b,nullptr,&constants)))return false;
 // The software rasterizer (WARP) gets one sample per pixel instead of four.
 ComPtr<IDXGIDevice> dxgi;ComPtr<IDXGIAdapter> adapter;DXGI_ADAPTER_DESC info{};
 const bool software=SUCCEEDED(r.device.As(&dxgi))&&SUCCEEDED(dxgi->GetAdapter(&adapter))&&SUCCEEDED(adapter->GetDesc(&info))&&info.VendorId==0x1414;
 const D3D_SHADER_MACRO macros[]={{"SAMPLES",software?"1":"4"},{nullptr,nullptr}};
 auto compile=[&](const char* entry,const char* model,ComPtr<ID3DBlob>& code){
  ComPtr<ID3DBlob> error;
  if(SUCCEEDED(D3DCompile(shader,sizeof(shader)-1,"marble",macros,nullptr,entry,model,D3DCOMPILE_OPTIMIZATION_LEVEL3,0,&code,&error)))return true;
  if(error)fprintf(stderr,"%s",static_cast<const char*>(error->GetBufferPointer()));
  return false;
 };
 ComPtr<ID3DBlob> v,top,bottom;
 if(!compile("screen","vs_4_0",v)||!compile("sharp","ps_4_0",top)||!compile("soft","ps_4_0",bottom))return false;
 return SUCCEEDED(d->CreateVertexShader(v->GetBufferPointer(),v->GetBufferSize(),nullptr,&vertex))&&
        SUCCEEDED(d->CreatePixelShader(top->GetBufferPointer(),top->GetBufferSize(),nullptr,&sharp))&&
        SUCCEEDED(d->CreatePixelShader(bottom->GetBufferPointer(),bottom->GetBufferSize(),nullptr,&soft));
}
void Marble::draw(Render& r,float time,unsigned color,bool top,bool bottom){
 if(!top&&!bottom)return;
 auto c=r.context.Get();
 const float half=height*.5f;
 const float data[8]={float(color>>16)/255.f,float((color>>8)&255)/255.f,float(color&255)/255.f,time,scale,half,0,0};
 c->UpdateSubresource(constants.Get(),0,nullptr,data,0,0);
 ID3D11ShaderResourceView* none=nullptr;c->PSSetShaderResources(0,1,&none);
 c->OMSetRenderTargets(1,target.GetAddressOf(),nullptr);
 c->OMSetBlendState(nullptr,nullptr,~0u);c->RSSetState(nullptr);
 c->IASetInputLayout(nullptr);c->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
 c->VSSetShader(vertex.Get(),nullptr,0);c->PSSetConstantBuffers(0,1,constants.GetAddressOf());
 const D3D11_VIEWPORT upper{0,0,float(width),half,0,1},lower{0,half,float(width),half,0,1};
 if(top){c->RSSetViewports(1,&upper);c->PSSetShader(sharp.Get(),nullptr,0);c->Draw(3,0);}
 if(bottom){c->RSSetViewports(1,&lower);c->PSSetShader(soft.Get(),nullptr,0);c->Draw(3,0);}
 c->OMSetRenderTargets(0,nullptr,nullptr);
}
}
