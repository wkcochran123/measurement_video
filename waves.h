// Continue along the tube, then approach the front row for Fourier analysis.
// Evaluate the packet at each material column's rest position.
static float packet(float d){
    return -sinf(d*2*M_PI/7)*(1-ramp(fabsf(d),2,7));
}
static void travelArrow(float x,float y,float sign,unsigned color){
    rod(x-68*sign,y,x+68*sign,y,2,color);
    rod(x+51*sign,y-10,x+68*sign,y,2,color);
    rod(x+51*sign,y+10,x+68*sign,y,2,color);
}
#include "rotation.h"
static void waves(float t){
    if(t>=72){rotationStudy(t-72);return;}
    int scene=t<12.5f?0:t<28?1:t<40?2:t<56?3:4;
    const float starts[]={2,13,29,41,57},ends[]={12,27,39,55,71};
    float start=starts[scene],finish=ends[scene];
    bool pair=scene>=2,mixed=scene==4,shear=scene==1||scene==3;
    float clock=t-(start+finish)*.5f;
    float front=clock*(shear?26.f/14:2.6f);
    float other=-clock*((mixed||shear)?26.f/14:2.6f);
    float show=windowed(t,.1f,72,1.6f);
    float title=windowed(t,start-1,finish+.5f,1);
    Vec blue={68,204,255};
    Vec tint=mixed?silver:shear?blue:honey;
    Vec step=minus(seamPoint(.5f,7.f/12),seamPoint(.5f,.5f));
    float macro=ramp(t,67,72);
    float yaw=.41f*(1-ramp(t,64,70));
    Vec pos[25][13];
    float facing[25][13];
    float right[13],left[13];
    for(int j=0;j<=12;j++){
        float d=j-6-front,e=j-6-other;
        right[j]=expf(-.18f*d*d);
        left[j]=pair?expf(-.18f*e*e):0;
        // Sum the two displacement vectors before projection. Smaller
        // incident amplitudes keep even reinforced compressions separated.
        float u=packet(d),v=pair?packet(e):0;
        float dx=shear?0:scene==2?.20f*(u+v):.4f*u;
        float dy=mixed?1.05f*v:scene==3?.72f*(u+v):shear?1.05f*u:0;
        for(int i=0;i<=24;i++){
            Vec point=seamPoint((i+dy)/24.f,j/12.f);
            Vec site=tubeSite(i-12+dy,j-6+dx,1-macro,yaw,1);
            pos[i][j]=mix3(site,project(plus(point,times(step,dx))),macro);
            facing[i][j]=cosf((i-12+dy)*M_PI/12*(1-macro));
        }
    }
    // Move from the curved lattice into the selected local patch.
    for(int y=0;y<H;y++)for(int x=0;x<W;x++)
        pixels[y][x]=times(mix3((Vec){16,54,77},(Vec){6,23,39},show),ramp(t,0,2));
    for(int side=0;side<2;side++){
        for(int i=0;i<=24;i++)for(int j=0;j<=12;j++){
            float f=facing[i][j];
            if((f>=0)!=side)continue;
            Vec p=pos[i][j];
            float dim=lerpPos(.24f+.76f*ramp(f,-.3f,.6f),1,macro);
            if(i<24)thread3(p,pos[i+1][j],times(honey,dim*(.36f-.16f*show)),.64f);
            if(j<12)thread3(p,pos[i][j+1],times(sea,dim*.52f),.75f);
        }
        for(int i=0;i<=24;i++)for(int j=0;j<=12;j++){
            float f=facing[i][j];
            if((f>=0)!=side||(i==24&&macro==0))continue;
            Vec p=pos[i][j];
            bool track=i==12 && j==6;
            float highlight=fminf(1,right[j]+left[j]);
            float light=1-show*(track?0:.37f-.3f*highlight);
            light*=lerpPos(.14f+.86f*ramp(f,-.35f,.75f),1,macro);
            Vec color=mixed?mix3(honey,blue,left[j]/(right[j]+left[j]+1e-6f)):tint;
            float r=lerpPos(14,project(seamPoint(i/24.f,j/12.f)).z*focal*.0077f,macro);
            bead((Vertex){p,{0},r},track?tint:color,light,track?1.65f*show:(pair?.97f:.68f)*highlight);
        }
    }
    for(int y=0;y<154;y++)for(int x=0;x<W;x++)
        pixels[y][x]=mix3(pixels[y][x],(Vec){3,12,23},.96f*title*(1-ramp(y,64,154)));
    clearOverlay();
    Vec p=pos[12][6];
    opacity(show);
    unsigned accent=mixed?ivory:shear?ice:amber;
    ring(p.x,p.y,lerpPos(14,project(seamPoint(.5f,.5f)).z*focal*.0077f,macro)+7,2.2f,accent);
    opacity(title);
    if(pair){
        travelArrow(730+front*77,42,1,shear?ice:amber);
        travelArrow(730+other*77,84,-1,(shear||mixed)?ice:amber);
        words(mixed?@"P + S":shear?@"S + S":@"P + P",108,54,30,accent,title);
    }else{
        travelArrow(1100,54,1,accent);
        words(shear?@"S wave":@"P wave",114,53,32,accent,title);
        words(shear?@"Shear":@"Compression",shear?229:284,53,27,ivory,title);
    }
    paintOverlay();
}
