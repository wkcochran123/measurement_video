#pragma once
#include "cauchy.h"
static void observeBT(float t){
    for(int j=0;j<H;j++)for(int i=0;i<W;i++){
        float x=(i-640)/740.f,y=(j-305)/510.f;
        pixels[j][i]=times((Vec){10,34,51},1-.9f*ramp(x*x+y*y,0,1));
    }
    clearOverlay();
    for(int j=0;j<3;j++){
        float x=184+228*j;
        goldMark(x,316,80,factColor(j),1);
        pearlCount(j,x,316,80,1);
    }
    // Reverse the same six rotations to recover the original row.
    float phase=1-fminf(1,fmaxf(0,fminf(t-1,13-t)/3.5f));
    smallBT(868,316,868,316,1096,316,80,phase,derivedPearl);
    float grain=ease(phase/.18f)*ease((1-phase)/.18f);
    pearlCount(3,868,316,80,1-grain);
    pearlCount(4,1096,316,80,ease((phase-.82f)/.18f));
    opacity(windowed(t,4.6f,9.4f,.5f));
    subtitle(@"Observe the world as it was before 4.",0);
    opacity(windowed(t,13.1f,18.9f,.5f));
    subtitle(@"One cannot count to four without counting to three.",0);
    paintOverlay();
}
