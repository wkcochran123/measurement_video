// Continue on the same face. j runs across the screen and i runs upward.
// Evaluate the packet at each material column's rest position.
static void waves(float t){
    bool shear=t>=12.5f;
    float start=shear?13:2,finish=shear?27:12;
    float phase=(t-start)/(finish-start);
    float front=26*phase-13;
    float show=windowed(t,.1f,28,1.6f);
    float title=windowed(t,start-1,finish+.5f,1);
    Vec tint=shear?(Vec){68,204,255}:honey;
    Vec step=minus(seamPoint(.5f,7.f/12),seamPoint(.5f,.5f));
    Vec pos[25][13];
    for(int j=0;j<=12;j++){
        float d=j-6-front;
        float pulse=-sinf(d*2*M_PI/7)*(1-ramp(fabsf(d),2,7));
        for(int i=0;i<=24;i++){
            float a=(i+(shear?1.05f*pulse:0))/24.f;
            Vec point=seamPoint(a,j/12.f);
            // A rigid column translation avoids shear on the tapered face.
            if(!shear)point=plus(point,times(step,.4f*pulse));
            pos[i][j]=project(point);
        }
    }
    // Extend the dark fabric to the edge of the frame as the camera eases back.
    for(int y=0;y<H;y++)for(int x=0;x<W;x++)
        pixels[y][x]=mix3((Vec){16,54,77},(Vec){6,23,39},show);
    for(int i=0;i<=24;i++)for(int j=0;j<=12;j++){
        Vec p=pos[i][j];
        if(i<24)thread3(p,pos[i+1][j],times(honey,.45f-.25f*show),.6f);
        if(j<12)thread3(p,pos[i][j+1],times(sea,.32f+.17f*show),.6f);
    }
    for(int i=0;i<=24;i++)for(int j=0;j<=12;j++){
        Vec p=pos[i][j];
        bool track=i==12 && j==6;
        float light=1-show*(track?0:.37f-.3f*expf(-.18f*(j-6-front)*(j-6-front)));
        bead((Vertex){p,{0},p.z*focal*.0077f},tint,light,track?1.65f*show:0);
    }
    for(int y=0;y<154;y++)for(int x=0;x<W;x++)
        pixels[y][x]=mix3(pixels[y][x],(Vec){3,12,23},.96f*title*(1-ramp(y,64,154)));
    clearOverlay();
    Vec p=pos[12][6];
    opacity(show);
    unsigned accent=shear?ice:amber;
    ring(p.x,p.y,p.z*focal*.0077f+7,2.2f,accent);
    opacity(title);
    rod(923,54,1206,54,2,accent);
    rod(1189,44,1206,54,2,accent);
    rod(1189,64,1206,54,2,accent);
    words(shear?@"S wave":@"P wave",114,53,32,accent,title);
    words(shear?@"Shear":@"Compression",shear?229:284,53,27,ivory,title);
    paintOverlay();
}
