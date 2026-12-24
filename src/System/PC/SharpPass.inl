// Spatial, edge-limited sharpening at the native framebuffer resolution.
// The backbuffer is resolved on the GPU and never copied to CPU memory.
#include <d3dcompiler.h>

namespace SharpPass
{
    static IDirect3DTexture9* image = nullptr;
    static IDirect3DPixelShader9* shader = nullptr;
    static bool disabled = false, reported = false;

    static void Release()
    {
        if (image) image->Release();
        if (shader) shader->Release();
        image = nullptr;
        shader = nullptr;
    }

    static bool Create(IDirect3DDevice9* device,const D3DSURFACE_DESC& d)
    {
        const char source[] = R"(
            sampler2D frame : register(s0);
            float4 texel : register(c0);
            float4 main(float2 uv:TEXCOORD0) : COLOR0
            {
                float3 c=tex2D(frame,uv).rgb;
                float3 l=tex2D(frame,uv-texel.xz).rgb;
                float3 r=tex2D(frame,uv+texel.xz).rgb;
                float3 u=tex2D(frame,uv-texel.zy).rgb;
                float3 b=tex2D(frame,uv+texel.zy).rgb;
                float3 lo=min(c,min(min(l,r),min(u,b)));
                float3 hi=max(c,max(max(l,r),max(u,b)));
                float3 detail=c-(l+r+u+b)*0.25;
                float3 weight=0.56*saturate(1.0-(hi-lo)*1.25);
                return float4(saturate(c+clamp(detail*weight,-0.032,0.032)),1.0);
            }
        )";
        D3DCAPS9 caps = {};
        if (FAILED(device->GetDeviceCaps(&caps)) || caps.PixelShaderVersion < D3DPS_VERSION(3,0)) return false;
        HMODULE lib=LoadLibraryExW(L"d3dcompiler_47.dll",nullptr,LOAD_LIBRARY_SEARCH_SYSTEM32);
        if (!lib) return false;
        auto compile=reinterpret_cast<decltype(&D3DCompile)>(GetProcAddress(lib,"D3DCompile"));
        ID3DBlob* code=nullptr;
        if (compile && SUCCEEDED(compile(source,sizeof(source)-1,nullptr,nullptr,nullptr,"main","ps_3_0",
                                        D3DCOMPILE_OPTIMIZATION_LEVEL3,0,&code,nullptr)))
        {
            device->CreatePixelShader(static_cast<const DWORD*>(code->GetBufferPointer()),&shader);
            code->Release();
        }
        FreeLibrary(lib);
        return shader && SUCCEEDED(device->CreateTexture(d.Width,d.Height,1,D3DUSAGE_RENDERTARGET,
                                                         d.Format,D3DPOOL_DEFAULT,&image,nullptr));
    }

    static bool Draw(IDirect3DDevice9* device, IDirect3DSurface9* back)
    {
        D3DSURFACE_DESC d={};
        if (FAILED(back->GetDesc(&d)) || (!image && !Create(device,d))) return false;
        IDirect3DSurface9* target=nullptr;
        if (FAILED(image->GetSurfaceLevel(0,&target))) return false;
        HRESULT copied=device->StretchRect(back,nullptr,target,nullptr,D3DTEXF_NONE);
        target->Release();
        if (FAILED(copied)) return false;
        IDirect3DStateBlock9* saved=nullptr;
        if (FAILED(device->CreateStateBlock(D3DSBT_ALL,&saved))) return false;
        // RenderWare can hold a scene until ShowRaster.
        const bool began=SUCCEEDED(device->BeginScene());
        const float x=float(d.Width)-.5f,y=float(d.Height)-.5f;
        struct Vertex {float x,y,z,w,u,v;};
        const Vertex quad[] = {{-.5f,-.5f,0,1,0,0},{x,-.5f,0,1,1,0},
                               {-.5f,y,0,1,0,1},{x,y,0,1,1,1}};
        D3DVIEWPORT9 vp = {0,0,d.Width,d.Height,0,1};
        device->SetViewport(&vp);
        device->SetVertexShader(nullptr);
        device->SetFVF(D3DFVF_XYZRHW | D3DFVF_TEX1);
        device->SetPixelShader(shader);
        const float texel[]={1.f/d.Width,1.f/d.Height,0.f,0.f};
        device->SetPixelShaderConstantF(0,texel,1);
        device->SetTexture(0,image);
        device->SetSamplerState(0,D3DSAMP_MINFILTER,D3DTEXF_POINT);
        device->SetSamplerState(0,D3DSAMP_MAGFILTER,D3DTEXF_POINT);
        device->SetSamplerState(0,D3DSAMP_ADDRESSU,D3DTADDRESS_CLAMP);
        device->SetSamplerState(0,D3DSAMP_ADDRESSV,D3DTADDRESS_CLAMP);
        device->SetSamplerState(0,D3DSAMP_SRGBTEXTURE,FALSE);
        device->SetRenderState(D3DRS_ZENABLE,FALSE);
        device->SetRenderState(D3DRS_ZWRITEENABLE,FALSE);
        device->SetRenderState(D3DRS_ALPHABLENDENABLE,FALSE);
        device->SetRenderState(D3DRS_ALPHATESTENABLE,FALSE);
        device->SetRenderState(D3DRS_STENCILENABLE,FALSE);
        device->SetRenderState(D3DRS_SCISSORTESTENABLE,FALSE);
        device->SetRenderState(D3DRS_FOGENABLE,FALSE);
        device->SetRenderState(D3DRS_SRGBWRITEENABLE,FALSE);
        device->SetRenderState(D3DRS_CULLMODE,D3DCULL_NONE);
        device->SetRenderState(D3DRS_COLORWRITEENABLE,15);
        const HRESULT result=device->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP,2,quad,sizeof(Vertex));
        if (began) device->EndScene();
        saved->Apply();
        saved->Release();
        return SUCCEEDED(result);
    }

    static void Run()
    {
        static const bool enabled = CConfigure::CheckArg("sharp");
        if (!enabled || disabled) return;
        auto* device=static_cast<IDirect3DDevice9*>(RwD3D9GetCurrentD3DDevice());
        IDirect3DSurface9* back=nullptr;
        if (!device || FAILED(device->GetBackBuffer(0,0,D3DBACKBUFFER_TYPE_MONO,&back))) return;
        disabled=!Draw(device,back);
        back->Release();
        if (!reported || disabled)
        {
            OUTPUT("[Video] GPU native sharpening %s\n",disabled ? "unavailable, bypassed" : "active");
            reported=true;
        }
        if (disabled) Release();
    }
}
