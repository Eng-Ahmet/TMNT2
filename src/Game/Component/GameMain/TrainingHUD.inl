namespace Training
{
    // Draw the victory screen behind the live winner. Foreground map geometry
    // must not hide a salute in a narrow corridor or behind a stack of crates.
    static void DrawMedallion()
    {
        const auto& t=Current();
        const float w=float(CScreen::Width()),h=float(CScreen::Height()),r=Min(w/1.778f,h);
        const float z=RwIm2DGetNearScreenZ(),rhw=1.f/RwCameraGetNearClipPlane(CCamera::CameraCurrent());
        RwIm2DVertex verts[1536];
        int n=0;
        auto vertex=[&](float a,float radius,unsigned c)
        {
            auto* p=&verts[n++];
            RwIm2DVertexSetScreenX(p,w*.5f+std::cos(a)*r*radius);
            RwIm2DVertexSetScreenY(p,h*.45f+std::sin(a)*r*radius);
            RwIm2DVertexSetScreenZ(p,z);
            RwIm2DVertexSetRecipCameraZ(p,rhw);
            RwIm2DVertexSetU(p,0.f,rhw);
            RwIm2DVertexSetV(p,0.f,rhw);
            RwIm2DVertexSetIntRGBA(p,(c>>16)&255,(c>>8)&255,c&255,255);
        };
        auto arc=[&](float a,float b,float inner,float outer,unsigned dark,unsigned light)
        {
            vertex(a,inner,dark);vertex(a,outer,light);vertex(b,outer,light);
            vertex(a,inner,dark);vertex(b,outer,light);vertex(b,inner,dark);
        };
        const float tick=t.preview?t.elapsed:Min(3.2f,t.finishTime);
        for (int i=0;i<48;++i)
        {
            const float a=i*.130899694f+tick*.043f,b=a+.130899694f;
            const unsigned center=t.preview?0x173b4e:0x756034;
            arc(a,b,0,.298f,center,t.preview?0x0d2435:0x242135);
            arc(a,b,.298f,.302f,0x263953,t.preview?0x56b6c6:0xf9bd45);
            arc(a,b,.302f,3.3f,i%2?0x132331:0x0e1929,0x030815);
            arc(a+.006f,b-.006f,.312f,i%4?.319f:.338f,t.preview?0x33748b:0xec963d,0x1d3448);
            if (!t.preview && i%3==0)
            {
                const float beam=.38f+.1f*std::sin(i+4.f*tick);
                arc(a,b-.12f,beam,beam+.29f,0xffc14f,0x182535);
            }
        }
        RENDERSTATE_PUSH(rwRENDERSTATEZTESTENABLE,false);
        RENDERSTATE_PUSH(rwRENDERSTATEZWRITEENABLE,false);
        RENDERSTATE_PUSH(rwRENDERSTATETEXTURERASTER,0);
        RENDERSTATE_PUSH(rwRENDERSTATECULLMODE,rwCULLMODECULLNONE);
        RwIm2DRenderPrimitive(rwPRIMTYPETRILIST,verts,n);
        RENDERSTATE_POP(rwRENDERSTATECULLMODE);
        RENDERSTATE_POP(rwRENDERSTATETEXTURERASTER);
        RENDERSTATE_POP(rwRENDERSTATEZWRITEENABLE);
        RENDERSTATE_POP(rwRENDERSTATEZTESTENABLE);
    }
    // Wireframes are sampled at the engine's active catch / strike tests.
    static void DrawVolumes()
    {
        auto& t=Current();
        if (!t.Active() || t.Finished() || !t.showBounds || !t.count) {t.count=0;return;}
        RENDERSTATE_PUSH(rwRENDERSTATETEXTURERASTER,0);
        RENDERSTATE_PUSH(rwRENDERSTATEZTESTENABLE,false);
        for (int i=0;i<t.count;++i)
        {
            const auto& s=t.volumes[i];
            RwIm3DVertex points[3*25];
            for (int axis=0;axis<3;++axis)
            {
                for (int j=0;j<=24;++j)
                {
                    const float a=j*.261799388f;
                    const float x=std::cos(a)*s.r,y=std::sin(a)*s.r;
                    auto* v=&points[axis*25+j];
                    RwIm3DVertexSetPos(v,s.x+(axis==2?0.f:x),s.y+(axis==1?0.f:y),s.z+(axis==0?0.f:axis==1?y:x));
                    RwIm3DVertexSetRGBA(v,s.attack?255:50,s.attack?94:235,s.attack?39:255,255);
                }
                if (RwIm3DTransform(points+axis*25,25,nullptr,rwIM3D_ALLOPAQUE))
                {
                    RwIm3DRenderPrimitive(rwPRIMTYPEPOLYLINE);
                    RwIm3DEnd();
                }
            }
        }
        RENDERSTATE_POP(rwRENDERSTATEZTESTENABLE);
        RENDERSTATE_POP(rwRENDERSTATETEXTURERASTER);
        t.count=0;
    }
}
namespace Training
{
    // The campaign gauge has one shared life bar. Draw independent meters
    // in the same scene using the loaded game font and actual viewport.
    static void DrawHUD()
    {
        const auto& t = Current();
        auto* camera = CCamera::CameraCurrent();
        if (!camera) return;
        const float width = float(CScreen::Width()), height = float(CScreen::Height());
        const float scale = Min(width/640.f,height/360.f);
        const float rhw = 1.f/RwCameraGetNearClipPlane(camera);
        const float z = RwIm2DGetNearScreenZ();
        RwIm2DVertex vertices[120];
        int n = 0;
        auto point = [&](float x,float y,const RwRGBA& color)
        {
            auto& v = vertices[n++];
            RwIm2DVertexSetScreenX(&v,width*.5f+x*scale);
            RwIm2DVertexSetScreenY(&v,y*scale);
            RwIm2DVertexSetScreenZ(&v,z);
            RwIm2DVertexSetRecipCameraZ(&v,rhw);
            RwIm2DVertexSetU(&v,0.f,rhw);
            RwIm2DVertexSetV(&v,0.f,rhw);
            RwIm2DVertexSetIntRGBA(&v,color.red,color.green,color.blue,color.alpha);
        };
        auto strip = [&](float x,float y,float w,float h,const RwRGBA& color)
        {
            point(x,y,color); point(x+w,y,color); point(x-4,y+h,color);
            point(x-4,y+h,color); point(x+w,y,color); point(x+w-4,y+h,color);
        };
        const RwRGBA ink={12,15,29,220}, gold={255,208,59,255};
        for (int i=0;i<2;++i)
        {
            float x = i ? 44.f : -294.f;
            strip(x,10,254,32,ink);
            strip(x+5,31,244,7,{75,60,62,255});
            float hp = 244.f * t.hp[i] / MaxHP;
            strip(x+5+(i ? 244-hp : 0),31,hp,7,i ? RwRGBA{255,109,66,255} : RwRGBA{104,233,99,255});
        }
        strip(-32,13,68,24,ink);
        if (t.Finished()) strip(-156,255,316,61,ink);
        if (t.preview) { n=0;strip(-196,10,396,34,ink);strip(-250,308,504,39,ink); }
        else if (t.tools && !t.Finished()) strip(-205,271,414,53,ink);
        CSystem2D::PushRenderState();
        RENDERSTATE_PUSH(rwRENDERSTATETEXTURERASTER,0);
        RwIm2DRenderPrimitive(rwPRIMTYPETRILIST,vertices,n);
        RENDERSTATE_POP(rwRENDERSTATETEXTURERASTER);
        CSystem2D::PopRenderState();

        float left,top,w,h;
        Rt2dDeviceGetMetric(&left,&top,&w,&h);
        float oldHeight=CGameFont::GetHeight();
        auto text = [&](const char* str,float x,float y,float size,float limit,const RwRGBA& color)
        {
            float font=size*scale*h/height;
            float line=CGameFont::GetStringWidth(str,font);
            const float cap=limit*scale*w/width;
            if (line>cap) { font*=cap/line; line=cap; }
            CGameFont::SetHeight(font);
            const float sx=left+w*.5f+x*scale*w/width-line*.5f;
            const float sy=top+y*scale*h/height;
            CGameFont::SetRGBA(0,0,0,240);
            CGameFont::Show(str,sx+1,sy+1);
            CGameFont::SetRGBA(color);
            CGameFont::Show(str,sx,sy);
        };
        if (t.preview)
        {
            const int pick=t.Pick(t.view);
            char line[128];
            std::snprintf(line,sizeof(line),"%s    /    %02d OF %02d",Name(pick),t.motion+1,t.motionCount);
            text(line,0,33,16,382,gold);
            text(t.playingClip,0,325,15,440,gold);
            text("ARROWS   MOTION     UP / DOWN   SKIP 5     F / D   ZOOM     ESC   ROSTER",0,342,11,458,{255,255,255,255});
            CGameFont::SetHeight(oldHeight);
            CGameFont::SetRGBA(255,255,255,255);
            return;
        }
        for (int i=0;i<2;++i)
        {
            char line[96];
            std::snprintf(line,sizeof(line),"%s   %s     %d HP    %d HITS",
                i ? (t.cpu ? "CPU" : "P2") : "P1", Name(i ? t.rival : t.fighter), t.hp[i], t.hits[i]);
            const float x=i?169.f:-169.f;
            text(line,x,25,13,228,{255,255,255,255});
            if (!t.Finished() && t.lastDamage[i] && t.sinceHit[i]<1.5f)
            {
                std::snprintf(line,sizeof(line),"%d DMG     %d COMBO",t.lastDamage[i],t.combo[i]);
                text(line,x,57,13,214,gold);
            }
            if (t.tools && !t.Finished() && !t.gauntlet)
            {
                auto* e=Training::Entry(t.Pick(i));
                if (e && *e->attacks)
                {
                    char key[64];
                    Training::Clip(e->attacks,t.technique[i],key);
                    std::snprintf(line,sizeof(line),"NEXT  %d / %d    %s",t.technique[i]+1,Training::ClipCount(e->attacks),key);
                    text(line,x,91,12,228,{145,255,190,255});
                }
            }
            if (!t.Finished() && t.showTiming)
            {
                auto* c=CGameProperty::Player(i)->GetCurrentCharacter();
                if (c)
                {
                    std::snprintf(line,sizeof(line),"%s     %.2f / %.2f S",c->GetMotionName(),c->GetMotionTime(),c->GetMotionEndTime());
                    text(line,x,74,12,228,{100,243,255,255});
                }
            }
        }
        text("VS",0,30,17,45,gold);
        if (t.gauntlet)
        {
            char wave[64];
            std::snprintf(wave,sizeof(wave),"GAUNTLET    %02d / 12",t.wave);
            text(wave,0,56,13,164,gold);
        }
        if (t.Finished())
        {
            const int winner=t.hp[0]?0:1;
            char caption[86];
            std::snprintf(caption,sizeof(caption),"%s   WINS",Name(t.Pick(winner)));
            text(caption,0,284,16+8*Min(1.f,t.finishTime*3.f),290,gold);
            text(t.gauntlet && !winner?(t.wave==12?"CHAMPION UNLOCKED":"NEXT CHALLENGER"):"ENTER   REMATCH     ESC   TRAINING",0,305,12,268,{255,255,255,255});
        }
        else
        {
            const char* modes[]={"ATTACK","IDLE","FOLLOW","DEFEND","SPECIAL","RANDOM","DUMMY"};
            if (t.cpu && !t.gauntlet) text(modes[t.behavior],0,58,11,83,gold);
            if (t.tools && !t.gauntlet)
            {
                char tools[112];
                std::snprintf(tools,sizeof(tools),"F2   HP %s      NUM 8   ENERGY %s      NUM 2   TIMING      NUM 4   HITBOX",
                    t.unlimitedHP?"INFINITE":"NORMAL",t.unlimitedEnergy?"INFINITE":"NORMAL");
                text(tools,0,290,11,385,gold);
                text(Lan::Active()?"TAB   NETWORK      F5   RESET BOTH":"F3 / F4   RESET P1 / P2      GUARD + ATTACK   NEXT TECHNIQUE",0,311,11,386,{255,255,255,255});
            }
            text(t.gauntlet?"ESC   LEAVE GAUNTLET":t.cpu?"F1   CPU      NUM 6   TOOLS      F5   RESET      ESC   TRAINING":
                Lan::Active()?"LAN P2      TAB   NETWORK      NUM 6   TOOLS      F5   RESET      ESC   TRAINING":
                RemotePlay::Hosting()?"ONLINE P2      NUM 6   TOOLS      F5   RESET      ESC   TRAINING":
                "P2   IJKL   MOVE    U O P   ATTACK    H   JUMP    Y   GUARD    NUM 6   TOOLS    F5   RESET    ESC   BACK",
                0,height/scale-12,11,590,{255,255,255,255});
        }
        CGameFont::SetHeight(oldHeight);
        CGameFont::SetRGBA(255,255,255,255);
    }
}
