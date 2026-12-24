// Move the two selected edge midpoints in each square factor only after
// the viewer has seen them on the original edges.
// After the hexagons form, j=0..2 have negative w and belong to the
// interior. Keep their world coordinates unchanged throughout rounding.
static Vec roundNode(Vec p,int j,float curvature){
    if(j<3 || curvature==0)return p;
    return mix3(p,times(unit3(p),1.12f),curvature);
}
static void cornerStudy(float t){
    float close=windowed(t,0,18,5),bend=ramp(t,13,19);
    float first=ramp(t,6,8),second=ramp(t,10,12);
    float arc=ramp(t,20,27),solid=ramp(t,26,30);
    float yaw=-.38f+.92f*ramp(t,0,5)+1.75f*ramp(t,13,29);
    float pitch=.18f+.34f*close+.14f*sinf(M_PI*arc);
    Vec aim=times((Vec){.56f,.88f,.56f},close);
    Vec dir={sinf(yaw)*cosf(pitch),sinf(pitch),cosf(yaw)*cosf(pitch)};
    float dist=4.6036f-1.18f*close-.64f*windowed(t,13,29,5);
    // Match the projected silhouette of the rounded shell to the opening pearl.
    dist=lerpPos(dist,1.12f*hypotf(1,800.f/R),solid);
    focal=800+600*close;
    camera(plus(aim,times(dir,dist)),aim);
    productPoints(62+fminf(6,fmaxf(0,t-13)),0);
    memset(depth,0,sizeof depth);
    for(int i=0;i<6;i++)for(int j=0;j<6;j++){
        bool mi=i==1||i==4,mj=j==1||j==4;
        for(int k=0;k<2;k++){
            float vis=k?(mi?first:1):(mj?second:1);
            if(vis==0)continue;
            bool selected=k?(j%3<2):(i%3<2);
            bool near=k?(i==3&&j>=3&&j<=4):(j==3&&i>=3&&i<=4);
            Vec a=coords[i][j],b=k?coords[i][(j+1)%6]:coords[(i+1)%6][j];
            Vec color=k?honey:sea;
            float highlight=near?windowed(t,k?8.6f:4.5f,k?13:9,1):0;
            float dim=1-close*(near?0:.72f);
            Vec base=(!k&&(j==0||j==2))?honey:silver;
            color=mix3(base,color,ramp(t,0,4)*(selected?1:bend));
            int endJ=k?(j+1)%6:j;
            Vec previous=project(roundNode(a,j,arc));
            // The connecting edges join the stationary core to the moving shell.
            int samples=arc>0 && j>=3 && endJ>=3 ? 36 : 1;
            for(int n=1;n<=samples;n++){
                Vec p=mix3(a,b,(float)n/samples);
                Vec q=project(roundNode(p,endJ,arc));
                float front=1-arc*.81f*ramp(dot3(unit3(p),dir)*-1,-.24f,.2f);
                thread3(previous,q,times(color,vis*dim*front),1.1f+highlight*2.4f+arc*.45f);
                previous=q;
            }
        }
    }
    for(int i=0;i<6;i++)for(int j=0;j<6;j++){
        bool mi=i==1||i==4,mj=j==1||j==4;
        float vis=(mi?first:1)*(mj?second:1);
        if(vis<=0)continue;
        bool focus=(i==3||i==4)&&(j==3||j==4);
        float light=1.3f-close*(focus?0:.85f);
        float rad=vis*(5+close*(focus?9:3));
        Vec p=coords[i][j],q=project(roundNode(p,j,arc));
        float front=1-arc*.8f*ramp(-dot3(unit3(p),dir),-.24f,.2f);
        bead((Vertex){q,{0},rad},mi&&mj?silver:mi?sea:mj?honey:silver,light*front,mi||mj?1.6f:.35f);
    }
    if(solid>0){
        float r=focal*1.12f/sqrtf(dist*dist-1.12f*1.12f);
        for(int y=0;y<H;y++)for(int x=0;x<W;x++)pixels[y][x]=times(pixels[y][x],1-solid);
        orbAt(640,360,r,solid);
    }
    clearOverlay();
    words(@"The Frinkahedron",640,660,36,ivory,windowed(t,16,22,1.3f));
    paintOverlay();
    focal=800;
}
