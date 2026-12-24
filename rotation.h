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
// Copy each pure mode from the same moving construction. A short arc
// trails each pearl so its direction is visible even in a still frame.
static Vec sideOrbit(float x,float y,float radius,float phase,int sign,float split){
    Vec v=times(harmonic(sign,sign,phase),radius);
    unsigned col=sign>0?amber:ice;
    opacity(split*.64f);
    ring(x,y,radius,2,col);
    rod(x,y,x+v.x,y-v.y,2,col);
    disk(x,y,4,col);
    for(int n=0;n<48;n++){
        float a=sign*(phase-.03f*n),b=a-.03f*sign;
        opacity(split*(1-n/48.f));
        rod(x+radius*cosf(a),y-radius*sinf(a),x+radius*cosf(b),y-radius*sinf(b),5,col);
    }
    return (Vec){x+v.x,y-v.y,1};
}
#include "planes.h"
static void rotationStudy(float t){
    float strength=ramp(t,0,2);
    float close=ramp(t,2,6);
    float clear=ramp(t,20,23);
    float left=ramp(t,22,26),right=ramp(t,40,44);
    // Sweep through equal weights to the opposite handedness, then
    // restore the original equal-radius double circle in the middle.
    float shear=ramp(t,12,20)-2*ramp(t,27,37)+ramp(t,45,50);
    float viewTime=t-56;
    float phase=M_PI_2*t;
    // Slow both by the same amount before comparing their phase.
    if(viewTime>=12){
        float u=fminf(1,(viewTime-12)/4);
        phase=2*M_PI*(17+u+u*u-u*u*u)+M_PI*(ramp(viewTime,16,21)+ramp(viewTime,23,28));
    }
    float reveal=ramp(t,5,6.6f);
    Vec center=project(seamPoint(.5f,.5f));
    float pitch=project(seamPoint(.5f,7.f/12)).x-center.x;
    float scale=1+3.4f*close;
    float radius=.4f*pitch*scale*strength*(1-.21f*clear);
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
    for(int i=0;i<=24;i++)for(int j=0;j<=12;j++){
        Vec p=gridPoints[i][j];
        if(clear>=1)continue;
        float dim=1-.94f*close;
        if(i<24)thread3(p,gridPoints[i+1][j],times(honey,.45f*dim),.6f);
        if(j<12)thread3(p,gridPoints[i][j+1],times(sea,.32f*dim),.6f);
    }
    if(clear>0)for(int y=0;y<H;y++)for(int x=0;x<W;x++){
        float d=hypotf((x-640)*.52f,y-360);
        Vec bg=times((Vec){9,32,52},1-.82f*ramp(d,50,585));
        pixels[y][x]=mix3(pixels[y][x],bg,clear);
    }
    clearOverlay();
    Vec posMode=harmonic(1,1,phase),negMode=harmonic(-1,-1,phase);
    Vec gold=viewTime>=0?inclinedOrbit(viewTime,1,radius,posMode):sideOrbit(center.x-420*left,center.y,radius,phase,1,left);
    Vec blue=viewTime>=0?inclinedOrbit(viewTime,-1,radius,negMode):sideOrbit(center.x+420*right,center.y,radius,phase,-1,right);
    float path=ramp(t,2,5);
    // Mark the locus of the same material point at each site.
    for(int i=0;i<=24;i++)for(int j=0;j<=12;j++){
        Vec rest=project(seamPoint(i/24.f,j/12.f));
        bool tracked=i==12&&j==6;
        float alpha=tracked?path*.65f:0;
        if(alpha<=0)continue;
        opacity(alpha);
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
    if(hypotf(a.x,a.y)>1)ring(x,y,hypotf(a.x,a.y),1.4,amber);
    if(hypotf(b.x,b.y)>1)ring(X,Y,hypotf(b.x,b.y),1.4,ice);
    rod(x,y,X,Y,4,amber);
    rod(X,Y,X+b.x,Y-b.y,4,ice);
    disk(x,y,5,ivory);
    if(hypotf(a.x,a.y)>1)disk(X,Y,7,amber);
    words(@"Fourier transform",640,72,35,ivory,reveal);
    words(@"Counterclockwise",265-45*clear,632-59*clear,24,amber,reveal*(1-ramp(viewTime,0,2)));
    words(@"Clockwise",1015+45*clear,632-59*clear,24,ice,reveal*fmaxf(1-ramp(t,12,20),right)*(1-ramp(viewTime,0,2)));
    words(@"P + S   ·   ¼ cycle apart",640,632,24,ivory,windowed(t,12,24,1.2f));
    if(viewTime>=0){
        float top=windowed(viewTime,3,11.5f,1);
        words([NSString stringWithFormat:@"%.0f° clockwise",90*ramp(viewTime,4,9)],1048,609,25,ice,top);
        words(@"View from above",640,609,25,ivory,top);
        phasePointer(viewTime,posMode,negMode);
    }
    paintOverlay();
    if(left>0)bead((Vertex){gold,{0},22*gold.z},honey,1,1.25f);
    if(right>0)bead((Vertex){blue,{0},22*blue.z},sea,1,1.25f);
    for(int i=0;i<=24;i++)for(int j=0;j<=12;j++){
        Vec p=gridPoints[i][j];
        bool track=i==12&&j==6;
        if(!track&&clear>=1)continue;
        float size=p.z*focal*.0077f*(1-.36f*strength);
        float light=track?1:1-.9f*close;
        Vec tint=mix3(honey,sea,.5f*(1-shear)*clear);
        bead((Vertex){p,{0},size},tint,light,track?1.25f*strength*(1-clear*(1-fabsf(shear))):0);
    }
}
