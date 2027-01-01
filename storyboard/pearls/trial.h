#pragma once
#include "stationary-count.h"

// Match the last Sample pose, then reproduce Natural's two-source pass.
// The rewind resets the stage so both forward runs are frame-identical.
static void trialShot(float t){
    clearOverlay();
    sampleBackground();
    float reveal=ease((t-.85f)/.85f);
    if(t<2.5f){
        float fade=ease(t/1.2f),u=ease((t-.35f)/2.15f);
        float y=370-10*u,r=80+(192*31.f/84-80)*u;
        for(int i=0;i<2;i++){
            float x=640+(2*i-1)*(260-164*u);
            goldMark(x,y,r,mix3(rowPigment(9+i),honey,fade),1);
            pearlCount(9+i,x,y,r,reveal);
        }
    }else{
        int frame=lroundf(t*FPS);
        float phase=frame<255?(frame-90)/99.f:
                    frame<330?(315-frame)/60.f:(frame-330)/99.f;
        countGoldAt(2,phase,360);
        float left=640-96*(1+ease((phase-.05f)/.87f));
        float solid=1-windowed((phase-.045f)/.89f,0,1,.17f);
        for(int i=0;i<(phase>.5f?3:2);i++)
            pearlCount(9+i,left+192*i,360,192*31.f/84,solid);
    }
    pearlTitle(@"Sample",1-ease(t/.8f));
    pearlTitle(@"Trial",reveal);
    opacity(ease((t-14.4f)/.85f));
    subtitle(@"REPEATABLE",0);
    paintOverlay();
}
