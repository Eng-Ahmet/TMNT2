// The Ember Court replaces the Nexus scenery for the challenge only. It has
// its own floor, boundary, lantern galleries and twelve challenger standards.
namespace Training
{
    namespace Court
    {
        constexpr float Tau=6.283185307f;
        struct Mesh
        {
            RwIm3DVertex vertices[768];
            int count=0;
            void Flush(bool uv=false)
            {
                if (count && RwIm3DTransform(vertices,count,nullptr,rwIM3D_ALLOPAQUE|(uv?rwIM3D_VERTEXUV:0)))
                {
                    RwIm3DRenderPrimitive(rwPRIMTYPETRILIST);
                    RwIm3DEnd();
                }
                count=0;
            }
            void Point(RwV3d p,unsigned rgb,float u=0,float v=0)
            {
                RwIm3DVertex* q=&vertices[count++];
                RwIm3DVertexSetPos(q,p.x,p.y+CourtHeight,p.z);
                RwIm3DVertexSetRGBA(q,(rgb>>16)&255,(rgb>>8)&255,rgb&255,255);
                RwIm3DVertexSetU(q,u);
                RwIm3DVertexSetV(q,v);
            }
            void Quad(RwV3d a,RwV3d b,RwV3d c,RwV3d d,unsigned bottom,unsigned top)
            {
                if (count+6>768) Flush();
                Point(a,bottom);Point(b,bottom);Point(c,top);
                Point(a,bottom);Point(c,top);Point(d,top);
            }
            static RwV3d Polar(float radius,float y,float a)
            {
                return {radius*std::sin(a),y,-radius*std::cos(a)};
            }
            void Band(float a,float b,float start,float end,float y,float h,unsigned low,unsigned high)
            {
                Quad(Polar(start,y,a),Polar(start,y,b),Polar(end,h,b),Polar(end,h,a),low,high);
            }
            void Pillar(RwV3d center,float radius,float base,float top,unsigned light,unsigned shade)
            {
                for (int j=0;j<8;++j)
                {
                    auto p=Polar(radius,base,Tau*j/8),q=Polar(radius,base,Tau*(j+1)/8);
                    p.x+=center.x;p.z+=center.z;q.x+=center.x;q.z+=center.z;
                    Quad(p,q,{q.x,top,q.z},{p.x,top,p.z},shade,j>=3 && j<=5?light:shade);
                }
            }
        };
        static void Draw(RwTexture* sheet)
        {
            const auto& t=Current();
            RENDERSTATE_PUSH(rwRENDERSTATETEXTURERASTER,0);
            RENDERSTATE_PUSH(rwRENDERSTATECULLMODE,rwCULLMODECULLNONE);
            RENDERSTATE_PUSH(rwRENDERSTATEZTESTENABLE,true);
            RENDERSTATE_PUSH(rwRENDERSTATEZWRITEENABLE,true);
            RENDERSTATE_PUSH(rwRENDERSTATEFOGENABLE,false);
            Mesh m;
            const float seg=Tau/96.f;
            const unsigned jade=0x5be7d5, amber=0xffbd59,ink=0x101524;
            for (int i=0;i<96;++i)
            {
                const float a=seg*i,b=a+seg;
                m.Band(a,b,0,20,-.021f,-.021f,ink,ink);
                // Slate tiles, concentric metal inlays and a segmented compass.
                for (int row=0;row<8;++row)
                {
                    const unsigned tone=((row*17+i*3)%5)*0x020303;
                    const float r=row*2.2f;
                    m.Band(a+.0007f,b-.0007f,r+.012f,r+2.18f,0,0,
                        (row<3?0x365364:0x283446)+tone,(row<3?0x2d4556:0x172b3d)+tone);
                }
                m.Band(a,b,2.1f,2.2f,.012f,.012f,0x327675,jade);
                m.Band(a,b,6.55f,6.61f,.012f,.012f,amber,0x955734);
                m.Band(a,b,6.79f,6.84f,.012f,.012f,0x955734,amber);
                m.Band(a+.002f,b-.002f,6.87f,i%4==0?7.34f:7.02f,.012f,.012f,0xc17a44,0x955734);
                if (i%12==0)
                    m.Band(a-seg*.44f,a+seg*.44f,2.25f,4.36f,.02f,.02f,0x458b89,0x2f6267);
                m.Band(a,b,CourtRadius,17.55f,.01f,.01f,0x20635d,jade);
                m.Band(a,b,18,18,0,.7f,0x282236,0x784339);
                m.Band(a,b,18,18,.7f,.77f,amber,amber);
                m.Band(a,b,18,29,.77f,6,0x111425,0x321d37);
                m.Band(a,b,29,29,6,18,0x824154,0x1d2346);
                m.Band(a,b,29,29,18,38,0x1d2346,0x090d20);
                m.Band(a,b,29,0,38,38,0x090d20,0x090d20);
                float H=6.5f+(i*37%13)*.5f;
                m.Band(a,b,27,27,4,H,0x332139,0x16233b);
                for (int j=0;j<4;++j)
                    if ((i+j*7)%3) m.Band(a+.012f,b-.033f,26.95f,26.95f,H-j*.57f-.56f,H-j*.57f-.38f,0x834951,0xf5a756);
                if (i%2==0)
                {
                    m.Pillar(Mesh::Polar(18,0,a),.19f,0,1.3f,0xae4733,0x482337);
                    m.Pillar(Mesh::Polar(18,0,a),.23f,1.3f,1.45f,0xffd26b,0x9c5e40);
                }
                if (i%4==0)
                {
                    const auto post=Mesh::Polar(21,0,a);
                    m.Pillar(post,.8f,.3f,2.6f,0x643742,0x251a2b);
                    m.Pillar(post,.52f,2.6f,10,0xa94238,0x3c1b31);
                    for (int j=0;j<3;++j) m.Pillar(post,.6f,3.2f+j*2.8f,3.4f+j*2.8f,amber,0x985434);
                    m.Band(a,a+seg*4,21,21,8.5f,9.3f,0x932838,0x410f21);
                    m.Band(a,a+seg*4,21,21,8.5f,8.58f,amber,amber);
                    m.Band(a,a+seg*4,19.5f,22,9.35f,11.3f,0x192031,0x447e86);
                    const auto lamp=Mesh::Polar(19.8f,0,a+seg*2);
                    m.Pillar(lamp,.045f,7,9,0x712736,ink);
                    m.Pillar(lamp,.62f,5.6f,7.36f,0xffbe5b,0xeb4c32);
                    m.Pillar(lamp,.53f,5.45f,5.6f,amber,ink);
                    m.Pillar(lamp,.53f,7.36f,7.5f,amber,ink);
                }
            }
            m.Flush();
            if (sheet)
            {
                RENDERSTATE_PUSH(rwRENDERSTATETEXTURERASTER,RwTextureGetRaster(sheet));
                for (int i=0;i<12;++i)
                {
                    const int tile=FindEnemy(Lineup[i])-FighterCount;
                    if (tile<0) continue;
                    const float angle=(i-5.5f)*Tau/12,arc=.105f;
                    float x=(tile%10)*.1f+.0005f,y=(tile/10)*.125f+.0005f;
                    const unsigned color=i+1<t.wave?0x584455:0xffffff;
                    const auto a=Mesh::Polar(19,1.25f,angle-arc),b=Mesh::Polar(19,1.25f,angle+arc);
                    const auto c=Mesh::Polar(19,5.93f,angle+arc),d=Mesh::Polar(19,5.93f,angle-arc);
                    m.Point(a,color,x,y+.124f);m.Point(b,color,x+.099f,y+.124f);m.Point(c,color,x+.099f,y);
                    m.Point(a,color,x,y+.124f);m.Point(c,color,x+.099f,y);m.Point(d,color,x,y);
                }
                m.Flush(true);
                RENDERSTATE_POP(rwRENDERSTATETEXTURERASTER);
            }
            RENDERSTATE_POP(rwRENDERSTATEFOGENABLE);
            RENDERSTATE_POP(rwRENDERSTATEZWRITEENABLE);
            RENDERSTATE_POP(rwRENDERSTATEZTESTENABLE);
            RENDERSTATE_POP(rwRENDERSTATECULLMODE);
            RENDERSTATE_POP(rwRENDERSTATETEXTURERASTER);
        }
    }
}
