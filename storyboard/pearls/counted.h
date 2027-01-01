#pragma once
#define numberShot comparisonShot
#include "ten-shot.h"
#undef numberShot

static void numberShot(float t){
    if(t>44)t+=.1f*fminf(t-44,17/1.1f);
    if(t<37){comparisonShot(t);return;}
    for(int j=0;j<H;j++)for(int i=0;i<W;i++){
        float x=(i-640)/740.f,y=(j-305)/510.f;
        pixels[j][i]=times((Vec){10,34,51},1-.9f*ramp(x*x+y*y,0,1));
    }
    clearOverlay();
    if(t<44){
        float u=ease((t-42.3f)/1.7f);
        for(int n=0;n<5;n++)goldMark(94+n*78,405,30,honey,1-ease((t-41.6f)/1.15f));
        for(int n=0;n<10;n++)goldMark(94+78*n+u*(60+30*n),213+u*147,30+10*u,honey,1);
        for(int n=0;n<10;n++)
            pearlCount(1,94+78*n+u*(60+30*n),213+u*147,30+10*u,ease((t-42.76f-n*.055f)/.45f));
        opacity(windowed(t,37,41.65,.52));
        subtitle(@"The different values are *obviously* DISTINGUISHABLE.",0);
    }else if(t<61){
        const float start[]={44,46.8,49,50.55,52.1,53.65,55.2,56.75,58.3,61};
        int k=0;
        while(t>=start[k+1])k++;
        float f=(t-start[k])/(start[k+1]-start[k]);
        float slide=ease((f-.57f)/.43f),remaining=9-k-slide;
        float pitch=fminf(198,1080/(1+remaining)),r=pitch/2.7f;
        float x=640-pitch*remaining/2+pitch*(1-slide),y=360;
        for(int n=1;n<=8-k;n++)goldMark(x+n*pitch,y,r,honey,1);
        for(int n=1;n<=8-k;n++)pearlCount(1,x+n*pitch,y,r,1);
        // Run the same six-band split backwards. The receiving pearl carries
        // the sum into the next pair once the two surfaces have coalesced.
        float phase=1-(f-.07f)/.84f;
        smallBT(x,y,x-pitch,y,x,y,r,phase,honey);
        float labels=ease((phase-.82f)/.18f);
        pearlCount(k+1,x-pitch,y,r,labels);
        pearlCount(1,x,y,r,labels);
        pearlCount(k+2,x,y,r,1-ease(phase/.18f));
    }else{
        float u=ease((t-61)/1.25f);
        goldMark(640,360-44*u,198/2.7f+(83-198/2.7f)*u,honey,1);
        pearlCount(10,640,360-44*u,198/2.7f+(83-198/2.7f)*u,1);
        opacity(windowed(t,62.55,68.5,.65));
        subtitle(@"This pearl apparently *carries* ten copies.",0);
    }
    paintOverlay();
}
