#pragma once
#include "countable.h"

// Numbered slot n+1 is formed by its two predecessors.
// For the first exchange, the outside fact occupies the older position.
static void goldStep(int n,float phase){
    float grain=windowed(phase,0,1,.16f);
    float u=ease((phase-.09f)/.78f),arc=sinf(M_PI*u);
    const float r=39,tx=172+104*n;
    goldMark(120,426,r,sea,n==1?1-grain:1);
    for(int j=0;j<n;j++){
        float x=172+104*j,a=j<n-2?1:1-grain;
        goldMark(x,206,r,honey,a);
        pearlCount(j+1,x,206,r,a);
    }
    if(phase>.5f){
        goldMark(tx,206,r,honey,1-grain);
        pearlCount(n+1,tx,206,r,1-grain);
    }
    if(grain<=0)return;
    float c[6],s[6];
    for(int g=0;g<6;g++){
        float angle=(1+g/2)*2*M_PI*u;
        c[g]=cosf(angle);s[g]=sinf(angle);
    }
    for(int side=-1;side<=1;side+=2){
        BOOL blue=n==1 && side<0;
        float x=blue?120:tx-(side<0?208:104),y=blue?426:206;
        for(int k=0;k<N;k++){
            int g=group[k];
            BOOL moving=g%2 && (k/2%2?1:-1)==side;
            Vec p=points[k];
            float X=p.x*c[g]-p.z*s[g],Z=p.x*s[g]+p.z*c[g];
            float h=x+(moving?(tx-x)*u:0)+r*X;
            float bend=(n==1?-side:side)*1.75f;
            float v=y+(moving?(206-y)*u:0)+r*(p.y+arc*(moving?bend+(g/2-1)*.45f:(g/2-1)*.23f));
            Vec color=mix3(pearl(X,p.y,fabsf(Z)),blue?sea:honey,moving?.89f:.65f);
            float power=grain*r*r/(moving?10100.f:15700.f)*(Z<0?.16f:1.55f)*(.25f+.75f*fabsf(Z));
            for(int j=(int)v;j<=(int)v+1;j++)for(int i=(int)h;i<=(int)h+1;i++)
                if((unsigned)i<W && (unsigned)j<H)add(&pixels[j][i],color,power*(1-fabsf(h-i))*(1-fabsf(v-j)));
        }
    }
}
static void pairCount(float t){
    if(t<32){countableShot(t);return;}
    if(t>=49){countableShot(t-7);return;}
    for(int j=0;j<H;j++)for(int i=0;i<W;i++){
        float x=(i-640)/740.f,y=(j-305)/510.f;
        pixels[j][i]=times((Vec){10,34,51},1-.9f*ramp(x*x+y*y,0,1));
    }
    clearOverlay();
    const float beats[]={32.25,35.55,38.1,40.05,41.75,43.25,44.6,45.85,47.05,48.25};
    int k=0;
    while(k<8 && t>=beats[k+1])k++;
    float f=(t-beats[k])/(beats[k+1]-beats[k]);
    goldStep(k+1,(f-.02f)/.88f);
    paintOverlay();
}
