// One trial cycle with the current amplitude settings held fixed.
// Real and imaginary parts are the two physical displacement components.
static Vec orbitalSample(float phase,float shear){
    return (Vec){cosf(phase),shear*sinf(phase),0};
}
static Vec harmonic(float shear,int k,float phase){
    Vec coefficient={0};
    enum {samples=120};
    for(int n=0;n<samples;n++){
        float a=2*M_PI*n/samples;
        Vec z=orbitalSample(a,shear);
        rotatePair(&z.x,&z.y,-k*a);
        add(&coefficient,z,1.f/samples);
    }
    rotatePair(&coefficient.x,&coefficient.y,k*phase);
    return coefficient;
}
#include "spinor.h"
static void rotationStudy(float t){
    float elapsed=t;
    float enter=ramp(t,32,36);
    if(t>32)t=32+fminf(2,t-32)-.25f*powf(fminf(2,t-32),2);
    float strength=ramp(t,0,2);
    float close=windowed(t,2,29,4);
    float shear=ramp(t,12,20);
    float phase=M_PI_2*t;
    float reveal=windowed(t,5,25,1.6f);
    Vec center=project(seamPoint(.5f,.5f));
    float pitch=project(seamPoint(.5f,7.f/12)).x-center.x;
    float scale=1+3.4f*close;
    float radius=.4f*pitch*scale*strength;
    Vec a=times(harmonic(shear,1,phase),radius);
    Vec b=times(harmonic(shear,-1,phase),radius);
    Vec gridPoints[25][13];
    for(int j=0;j<=12;j++){
        float x=j-6;
        // Equal frequency, different wavelengths. At the chosen site the
        // horizontal and vertical drivers are a quarter period apart.
        Vec offset={radius*cosf(phase-2*M_PI*x/9),radius*shear*sinf(phase-2*M_PI*x/6),0};
        if(j==6)offset=plus(a,b);
        for(int i=0;i<=24;i++){
            Vec p=project(seamPoint(i/24.f,j/12.f));
            p.x=center.x+(p.x-center.x)*scale+offset.x;
            p.y=center.y+(p.y-center.y)*scale-offset.y;
            gridPoints[i][j]=p;
        }
    }
    for(int y=0;y<H;y++)for(int x=0;x<W;x++){
        float d=hypotf(x-640,y-360);
        pixels[y][x]=mix3((Vec){16,54,77},times((Vec){9,32,52},1-.82f*ramp(d,50,585)),strength);
    }
    if(enter>=1){spinStudy(elapsed-36);return;}
    Vec target=gridPoints[12][6];
    float magnify=1+enter*(110/(target.z*focal*.0077f*.64f)-1);
    for(int i=0;i<=24;i++)for(int j=0;j<=12;j++){
        Vec *p=&gridPoints[i][j];
        p->x=640+(p->x-lerpPos(640,target.x,enter))*magnify;
        p->y=360+(p->y-lerpPos(360,target.y,enter))*magnify;
    }
    for(int i=0;i<=24;i++)for(int j=0;j<=12;j++){
        Vec p=gridPoints[i][j];
        float dim=(1-.94f*close)*(1-enter);
        if(i<24)thread3(p,gridPoints[i+1][j],times(honey,.45f*dim),.6f);
        if(j<12)thread3(p,gridPoints[i][j+1],times(sea,.32f*dim),.6f);
    }
    if(enter>0){
        float dim=ramp(enter,.4f,.99f);
        for(int j=0;j<H;j++)for(int i=0;i<W;i++){
            Vec bg=times((Vec){9,32,52},1-.82f*ramp(hypotf(i-640,j-360),50,585));
            pixels[j][i]=mix3(pixels[j][i],bg,dim);
        }
    }
    clearOverlay();
    float path=ramp(t,2,5);
    // Mark the locus of the same material point at each site.
    for(int i=0;i<=24;i++)for(int j=0;j<=12;j++){
        Vec rest=project(seamPoint(i/24.f,j/12.f));
        bool tracked=i==12&&j==6;
        float alpha=tracked?path*.65f:ramp(t,26,29)*.35f;
        if(alpha<=0)continue;
        opacity(alpha*(1-ramp(enter,0,.14f)));
        ink(ice);
        CGContextSetLineWidth(dial,tracked?2:1.5);
        for(int n=0;n<=72;n++){
            float angle=n*2*M_PI/72;
            float u=rest.x+radius*cosf(angle);
            float v=rest.y-radius*shear*sinf(angle-2*M_PI*(j-6)/18);
            if(n==0)CGContextMoveToPoint(dial,u,v);
            else CGContextAddLineToPoint(dial,u,v);
        }
        CGContextStrokePath(dial);
    }
    float x=center.x,y=center.y,X=x+a.x,Y=y-a.y;
    opacity(reveal);
    ring(x,y,hypotf(a.x,a.y),1.4,amber);
    if(hypotf(b.x,b.y)>1)ring(X,Y,hypotf(b.x,b.y),1.4,ice);
    rod(x,y,X,Y,4,amber);
    rod(X,Y,X+b.x,Y-b.y,4,ice);
    disk(x,y,5,ivory);
    disk(X,Y,7,amber);
    words(@"Fourier transform",640,72,35,ivory,reveal);
    words(@"Counterclockwise",265,632,24,amber,reveal);
    words(@"Clockwise",1015,632,24,ice,reveal*(1-shear));
    words(@"P + S   ·   ¼ cycle apart",640,632,24,ivory,windowed(t,12,24,1.2f));
    paintOverlay();
    for(int i=0;i<=24;i++)for(int j=0;j<=12;j++){
        Vec p=gridPoints[i][j];
        bool track=i==12&&j==6;
        float size=magnify*p.z*focal*.0077f*(1-.36f*strength);
        float light=track?1:(1-.9f*close)*(1-enter);
        bead((Vertex){p,{0},size},honey,light,track?1.25f*strength:0);
    }
}
