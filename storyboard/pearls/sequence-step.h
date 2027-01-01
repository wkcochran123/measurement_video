#pragma once
#include "indexing.h"

static void sequenceTransfer(float gx,float gy,float by,float pitch,float r,float phase){
    float u=ease((phase-.09f)/.72f),arc=sinf(M_PI*u);
    float grain=windowed(phase,0,1,.155f);
    float tx=gx+pitch*.5f;
    Vec previous=gx==172?sea:derivedPearl;
    ballInView(gx,gy,r,derivedPearl,1-grain);
    ballInView(gx-pitch*.5f,by,r,previous,1-grain);
    if(phase>.5f)ballInView(tx,by,r,derivedPearl,1-grain);
    if(grain<=0)return;
    float c[6],s[6];
    for(int g=0;g<6;g++){
        float a=(1+g/2)*2*M_PI*u;
        c[g]=cosf(a);s[g]=sinf(a);
    }
    for(int side=-1;side<=1;side+=2){
        BOOL upper=side<0;
        float x=upper?gx:gx-pitch*.5f,y=upper?gy:by;
        for(int k=0;k<N;k++){
            int g=group[k];
            BOOL moving=(g%2 && (k/2%2?1:-1)==side);
            Vec p=points[k];
            float X=p.x*c[g]-p.z*s[g],Z=p.x*s[g]+p.z*c[g];
            float h=x+(moving?(tx-x)*u:0)+r*X;
            float v=y+(moving?(by-y)*u:0)+r*(p.y+arc*(moving?side*1.03f+(g/2-1)*.39f:(g/2-1)*.23f));
            Vec dye=upper?derivedPearl:previous;
            Vec color=mix3(pearl(X,p.y,fabsf(Z)),dye,moving?.89f:.65f);
            float power=grain*r*r/(moving?10100.f:15700.f)*(Z<0?.16f:1.55f)*(.25f+.75f*fabsf(Z));
            for(int j=(int)v;j<=(int)v+1;j++)for(int i=(int)h;i<=(int)h+1;i++){
                if((unsigned)i<W && (unsigned)j<H)add(&pixels[j][i],color,power*(1-fabsf(h-i))*(1-fabsf(v-j)));
            }
        }
    }
}
// Redraw the resolved Rational pose with the shared caption layout.
static void sequenceShot(float t){
    clearOverlay();
    for(int j=0;j<H;j++)for(int i=0;i<W;i++){
        float x=(i-640)/740.f,y=(j-305)/510.f;
        pixels[j][i]=times((Vec){10,34,51},1-.9f*ramp(x*x+y*y,0,1));
    }
    float lift=ease((t-1.5f)/2.1f);
    // Left to right: blank, 1, blank, 2, blank, 3, ... in staggered rows.
    const float beats[]={5,8.4,11.2,13.55,15.65,17.55,19.3,20.95,22.5,24,25.45};
    int k=0;
    while(k<9 && t>=beats[k+1])k++;
    float phase=((t-beats[k])/(beats[k+1]-beats[k])-.045f)/.87f;
    for(int j=1;j<=10;j++){
        float x=120+104*j-52*lift, y=316-110*lift;
        BOOL active=t>=5 && j==k+1;
        if(!active)goldMark(x,y,39,derivedPearl,1);
        pearlCount(j,x,y,39,active?1-windowed(phase,0,1,.16f):1);
    }
    if(t<5)goldMark(120,316+110*lift,39,sea,1);
    else{
        for(int j=0;j<k;j++)goldMark(120+104*j,426,39,factColor(j),1);
        sequenceTransfer(172+104*k,206,426,104,39,phase);
    }
    pearlCount(0,120,316+110*lift,39,1);
    float previous=1-ease((t-.55f)/.85f);
    pearlTitle(@"COUNTABLE",previous);
    opacity(previous);
    subtitle(@"Given a fact, we can count how many times",1);
    subtitle(@"we see that fact *after the fact*.",0);
    pearlTitle(@"Sequence",windowed(t,3.65f,28.8f,.65f));
    opacity(windowed(t,4.55f,28.8f,.65f));
    subtitle(@"Some set of rational facts,",1);
    subtitle(@"*every other one* in a particular order.",0);
    paintOverlay();
}
