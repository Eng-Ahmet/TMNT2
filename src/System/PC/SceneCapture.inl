#include <cstdio>
#include <chrono>
#include "System/Common/TrainingQA.hpp"
#include "System/Common/EnemyQA.hpp"
#include "System/Common/GalleryQA.hpp"
#include "System/Common/ContinueQA.hpp"
#include "Game/Component/Player/PlayerID.hpp"
static const char* FaceDirectory()
{
    const char* label=nullptr;
    if (!CConfigure::CheckArgValue("facedir",&label) || !*label || std::strlen(label)>64 ||
        std::strspn(label,"ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789_-")!=std::strlen(label))
        return "manual";
    return label;
}

static FILE* OpenSceneTimes()
{
    if (TrainingQA::Enabled()) return nullptr;
    if (ContinueQA::Enabled())
    {
        char path[160];
        std::snprintf(path,sizeof(path),"../fullcards/%s/times.csv",FaceDirectory());
        return std::fopen(path,"w");
    }
    if (GalleryQA::Enabled())
    {
        char path[160];
        std::snprintf(path,sizeof(path),"../frames/gallery/%s/%s-%02d.csv",FaceDirectory(),
            CConfigure::CheckArg("originalskins")?"before":"after",GalleryQA::Viewer());
        return std::fopen(path,"w");
    }
    if (const auto* stage=EnemyQA::Selected())
    {
        char path[160];
        std::snprintf(path,sizeof(path),"../portrait2/stage/%s/%s.csv",FaceDirectory(),stage->name);
        return std::fopen(path,"w");
    }
    if (!SceneQA::Faces())
        return std::fopen(SceneQA::Roster()?"../live/roster.csv":(CConfigure::CheckArg("native")?"../live/native.csv":"../live/hd.csv"),"w");
    char file[160];
    std::snprintf(file,sizeof(file),"../portrait2/qa/%s/row%d.csv",FaceDirectory(),SceneQA::FaceRow());
    return std::fopen(file,"w");
}

static bool CaptureScene(int scene,int frame)
{
    auto* device=static_cast<IDirect3DDevice9*>(RwD3D9GetCurrentD3DDevice());
    IDirect3DSurface9 *back=nullptr,*resolved=nullptr,*staging=nullptr;
    D3DSURFACE_DESC d={};
    bool ok=false;
    do {
        if (!device || FAILED(device->GetBackBuffer(0,0,D3DBACKBUFFER_TYPE_MONO,&back)) || FAILED(back->GetDesc(&d))) break;
        if (d.Format!=D3DFMT_X8R8G8B8 && d.Format!=D3DFMT_A8R8G8B8) break;
        if (d.MultiSampleType!=D3DMULTISAMPLE_NONE)
        {
            if (FAILED(device->CreateRenderTarget(d.Width,d.Height,d.Format,D3DMULTISAMPLE_NONE,0,FALSE,&resolved,nullptr))) break;
            if (FAILED(device->StretchRect(back,nullptr,resolved,nullptr,D3DTEXF_NONE))) break;
        }
        if (FAILED(device->CreateOffscreenPlainSurface(d.Width,d.Height,d.Format,D3DPOOL_SYSTEMMEM,&staging,nullptr))) break;
        if (FAILED(device->GetRenderTargetData(resolved?resolved:back,staging))) break;
        D3DLOCKED_RECT lock={};
        if (FAILED(staging->LockRect(&lock,nullptr,D3DLOCK_READONLY))) break;
        char file[160];
        if (TrainingQA::Entities())
            std::snprintf(file,sizeof(file),"entity-%03d-%03d.bmp",TrainingQA::Slot("TMNT_QA_FIRST",12),frame);
        else if (TrainingQA::MapSweep())
            std::snprintf(file,sizeof(file),"map-%02d.bmp",TrainingQA::State().map);
        else if (TrainingQA::Enabled())
            std::snprintf(file,sizeof(file),"training-%d-%04d.bmp",scene,frame);
        else if (ContinueQA::Enabled())
        {
            std::snprintf(file,sizeof(file),"../fullcards/%s/roster-%d-%04d.bmp",FaceDirectory(),scene,frame);
        }
        else if (GalleryQA::Enabled())
        {
            std::snprintf(file,sizeof(file),"../frames/gallery/%s/%s-%02d-sheet%02d.bmp",FaceDirectory(),
                CConfigure::CheckArg("originalskins")?"before":"after",GalleryQA::Viewer(),GalleryQA::Sheet()+1);
            OUTPUT("[QA] gallery viewer=%d sheet=%d frame=%d size=%ux%u\n",
                GalleryQA::Viewer(),GalleryQA::Sheet()+1,frame,d.Width,d.Height);
        }
        else if (const auto* stage=EnemyQA::Selected())
        {
            std::snprintf(file,sizeof(file),"../portrait2/stage/%s/%s-%04d.bmp",FaceDirectory(),stage->name,frame);
            OUTPUT("[QA] enemy stage=%s capture=%d size=%ux%u\n",stage->name,frame,d.Width,d.Height);
        }
        else if (SceneQA::Faces())
        {
            const char* views[]={"game","body","front","angle"};
            const auto& run=SceneQA::Face();
            std::snprintf(file,sizeof(file),"../portrait2/qa/%s/row%d-id%02d-%s.bmp",
                FaceDirectory(),SceneQA::FaceRow(),run.id,views[run.view]);
            OUTPUT("[QA] face row=%d slot=%d id=%d view=%s frame=%d size=%ux%u\n",
                SceneQA::FaceRow(),run.slot,run.id,views[run.view],frame,d.Width,d.Height);
        }
        else
            std::snprintf(file,sizeof(file),"../live/%s-%d-%04d.bmp",SceneQA::Roster()?"roster":(CConfigure::CheckArg("native")?"native":"hd"),scene,frame);
        FILE* output=std::fopen(file,"wb");
        if (output)
        {
            BITMAPINFOHEADER info={};
            info.biSize=sizeof(info); info.biWidth=d.Width; info.biHeight=-LONG(d.Height);
            info.biPlanes=1; info.biBitCount=32; info.biSizeImage=d.Width*d.Height*4;
            BITMAPFILEHEADER header={};
            header.bfType=0x4D42; header.bfOffBits=sizeof(header)+sizeof(info);
            header.bfSize=header.bfOffBits+info.biSizeImage;
            ok=std::fwrite(&header,sizeof(header),1,output)==1 && std::fwrite(&info,sizeof(info),1,output)==1;
            for (UINT y=0;y<d.Height && ok;++y)
                ok=std::fwrite(static_cast<const unsigned char*>(lock.pBits)+lock.Pitch*y,4,d.Width,output)==d.Width;
            if(std::fclose(output)) ok=false;
        }
        staging->UnlockRect();
    } while(false);
    if(staging) staging->Release();
    if(resolved) resolved->Release();
    if(back) back->Release();
    OUTPUT("[QA] scene=%d frame=%d captured=%d\n",scene,frame,int(ok));
    return ok;
}
static void MeasureScene()
{
    using Clock=std::chrono::steady_clock;
    static auto last=Clock::now();
    static int prev=-1;
    static bool skip=true;
    const int scene=SceneQA::Scene(),f=++SceneQA::Frame();
    const auto now=Clock::now();
    static FILE* times=OpenSceneTimes();
    if (times && !skip && scene==prev && scene>=1)
    {
        std::fprintf(times,"%d,%d,%.3f\n",scene,f,std::chrono::duration<double,std::milli>(now-last).count());
        if (f%60==0) std::fflush(times);
    }
    prev=scene; last=now;
    if (TrainingQA::Enabled())
    {
        if (TrainingQA::Entities())
        {
            if (TrainingQA::Strikes())
            {
                if (TrainingQA::Sample().done || f>6500 || TrainingQA::State().returned)
                    PostMessage(CPCSpecific::m_hWnd,WM_CLOSE,0,0);
                return;
            }
            int& frame=TrainingQA::Replay();
            if (frame>=0)
            {
                if (frame==52 || frame==82 || frame==138 || frame==225) CaptureScene(scene,frame);
                if (++frame==260) OUTPUT("[Roster] QA complete\n");
                if (frame>=260) PostMessage(CPCSpecific::m_hWnd,WM_CLOSE,0,0);
            }
            if (f>1100 || TrainingQA::State().returned) PostMessage(CPCSpecific::m_hWnd,WM_CLOSE,0,0);
            return;
        }
        if (TrainingQA::MapSweep())
        {
            auto& run = TrainingQA::State();
            if (run.frames >= 0 && !run.captured && ++run.frames >= 100)
            {
                run.captured = CaptureScene(scene, f);
                run.frames = -1;
            }
            if (run.returned || f > 24000) PostMessage(CPCSpecific::m_hWnd,WM_CLOSE,0,0);
            return;
        }
        if (TrainingQA::Gauntlet() && ((scene==2 && f==376) || (scene==4 && (f==52 || f==75)))) CaptureScene(scene,f);
        if (TrainingQA::Catalog() && TrainingQA::Visits() && scene==2 && f>=133)
        {
            CaptureScene(8,f);
            PostMessage(CPCSpecific::m_hWnd,WM_CLOSE,0,0);
            return;
        }
        if (scene==1 && CConfigure::CheckArg("lanentryqa") && TrainingQA::State().selected &&
            f==TrainingQA::State().menu+54) CaptureScene(7,4);
        if ((scene==2 && (f==143 || f==197 || f==268 || f==318)) ||
            (scene==4 && (f==112 || f==220 || f==295 || f==430)))
            CaptureScene(scene,f);
        if (scene==4 && CConfigure::CheckArg("raceqa") && f==850) CaptureScene(scene,f);
        if (TrainingQA::State().returned || f>=(TrainingQA::Gauntlet()?7600:TrainingQA::FullRace()?15000:CConfigure::CheckArg("raceqa")?1750:1000) || (TrainingQA::Coop() && scene==4 && (Lan::Active() ? Lan::Frame()>=820 : f>=465)))
            PostMessage(CPCSpecific::m_hWnd,WM_CLOSE,0,0);
        return;
    }
    if (ContinueQA::Enabled())
    {
        auto& run=ContinueQA::State();
        const auto& card=run.drawn;
        const int expected=scene==2 ? ContinueQA::Expected(f) : -1;
        const bool observed=scene==2 && card.frame==f;
        // The confirmation dialog becomes active on the tick *after* pick 4.
        // Preserve the actual intervening draw even if the input tick moves.
        const bool openFour=observed && expected<0 && card.picked==4 && !card.modal && run.naturalFour<0;
        skip=(scene==1 && ((run.highlighted>=0 && f==run.highlighted+24) || f==280)) ||
             (scene==2 && (f==104 || (f>=146 && f<=226 && f%20==6) || (f>=250 && f<=470 && f%20==10) ||
                            f==510 || f==547 || f==590 || f==625)) ||
             expected>=0 || openFour ||
             (scene==3 && f==32) ||
             (scene==4 && (f==348 || f==386 || f==414 || f==422 || f==440 ||
                           f==462 || f==486 || f==497 || f==505 || f==514 || f==520 || f==530 || f==552));
        if (skip && !CaptureScene(scene,f)) run.failed=true;
        if (expected>=0)
        {
            if (expected==0 && observed) run.reference=card;
            const auto& first=run.reference;
            const bool match=!run.failed && observed && card.picked==expected &&
                card.id==PLAYERID::ID_ELITE_GUARD && first.id==card.id && first.picked==0 &&
                card.width>0 && card.height>0 && card.width==first.width &&
                card.height==first.height && card.y==first.y;
            if (match) run.matched|=1<<expected;
            OUTPUT("[QA] fixed frame=%d expected=%d picked=%d id=%d pixels=%.2fx%.2f y=%.2f modal=%d match=%d\n",
                f,expected,observed?card.picked:-1,observed?card.id:-1,card.width,card.height,card.y,
                int(card.modal),int(match));
        }
        else if (skip && observed && f>=485)
        {
            if (openFour && !run.failed) run.naturalFour=f;
            OUTPUT("[QA] ordinary frame=%d picked=%d id=%d modal=%d pixels=%.2fx%.2f y=%.2f\n",
                f,card.picked,card.id,int(card.modal),card.width,card.height,card.y);
        }
        if (run.failed || (scene==1 && f>=1100) || (scene==2 && f>=950) ||
            (scene==3 && f>=720) || (scene==4 && f>=557))
        {
            if (times) std::fflush(times);
            if (run.matched!=31 || run.naturalFour<0) run.failed=true;
            OUTPUT("[QA] fixed summary mask=%d natural4=%d error=%d\n",run.matched,run.naturalFour,int(run.failed));
            OUTPUT("[QA] continue end scene=%d frame=%d selected=%d entered=%d joined=%d error=%d\n",
                   scene,f,int(run.continued),run.enter,run.joined,int(run.failed));
            PostMessage(CPCSpecific::m_hWnd,WM_CLOSE,0,0);
        }
        return;
    }
    if (GalleryQA::Enabled())
    {
        auto& run=GalleryQA::State();
        if (run.closed) return;
        const bool all=GalleryQA::All();
        skip=scene==5 && run.entered && run.ready && !run.mismatch &&
             !run.advance && !run.switching && run.draws>=(all?3:42);
        run.ready=false;
        if (skip)
        {
            if (CaptureScene(scene,f))
            {
                ++run.captures;
                run.lastCapture=f;
                run.advance=all;
            }
            else run.mismatch=true;
        }
        const int expected=all ? GalleryQA::expectedPages : 1;
        if (run.captures==expected || run.mismatch ||
            (run.entered ? f-run.lastCapture>=600 : f>=1500))
        {
            run.closed=true;
            if (times) std::fflush(times);
            if (all && GalleryQA::Viewer()!=GalleryQA::finalViewer) run.mismatch=true;
            OUTPUT("[QA] gallery id=%d completed=%d draws=%d captures=%d mismatch=%d\n",
                GalleryQA::Viewer(),int(run.captures==expected && !run.mismatch),run.draws,run.captures,int(run.mismatch));
            PostMessage(CPCSpecific::m_hWnd,WM_CLOSE,0,0);
        }
        return;
    }
    if (const auto* stage=EnemyQA::Selected())
    {
        auto& run=EnemyQA::State();
        // Frame() increments here, after the model draws. A clump submission
        // is not proof of unoccluded pixels. Save frames for visual review.
        skip=scene==4 && run.started && run.lastDraw==f-1 &&
             run.captures<3 && f>=360+180*run.captures;
        const bool failed=skip && !CaptureScene(scene,f);
        if (skip && !failed) ++run.captures;
        if (failed || run.captures==3 || f>=(scene==4 ? 1050 : 1500))
        {
            if (times) std::fflush(times);
            const bool ok=run.entered && run.started && run.distinct && run.captures && !failed;
            OUTPUT("[QA] enemy stage=%s completed=%d starts=%d models=%d captures=%d\n",
                   stage->name,int(ok),run.started,run.distinct,run.captures);
            PostMessage(CPCSpecific::m_hWnd,WM_CLOSE,0,0);
        }
        return;
    }
    if (SceneQA::Faces())
    {
        auto& run=SceneQA::Face();
        skip=scene==4 && run.ready;
        run.ready=false;
        bool failed=run.invalidRoster;
        if (skip)
        {
            failed=!CaptureScene(scene,f);
            if (!failed && ++run.view==SceneQA::FaceRun::COUNT)
            {
                ++run.slot;
                run.view=SceneQA::FaceRun::GAME;
                run.settled=0;
            }
        }
        if (failed || run.slot>=4 || f>=(scene==4 ? 1200 : 1500))
        {
            if (times) std::fflush(times);
            OUTPUT("[QA] face row=%d completed=%d error=%d\n",SceneQA::FaceRow(),run.slot,int(failed));
            PostMessage(CPCSpecific::m_hWnd,WM_CLOSE,0,0);
        }
        return;
    }
    skip=(SceneQA::Roster() && scene==3 && (f==18 || f==85)) || (SceneQA::Roster() && scene==4 && (f==418 || f==474 || f==515)) || (SceneQA::Roster() && scene==2 && f>=250 && f<=470 && f%20==10) || f==55 || f==115 || (scene==2 && (f==165||f==210)) ||
         (scene==4 && (f==185||f==245||f==325||f==440||f==560||f==685||f==820)) || f==375;
    if (skip && scene>0) CaptureScene(scene,f);
    if ((scene==4 && f==890) || (scene<4 && f==1500))
        PostMessage(CPCSpecific::m_hWnd,WM_CLOSE,0,0);
}
