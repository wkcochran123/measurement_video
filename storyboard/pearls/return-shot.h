#pragma once
#import <AppKit/AppKit.h>
#include "fact-cards.h"
static void returnShot(float t);
static void openingShot(float t){
    if(t>=14 && t<21){
        // The first second is black. Hold the fully visible title alone for one second.
        if(t<15)return;
        clearOverlay();
        words(@"Measurement",640,310,68,amber,windowed(t,15,21,.6f));
        opacity(windowed(t,16.6f,21,.6f));
        cardLine(@"Episode 1: Counting",418,42);
        paintOverlay();
        return;
    }
    if(t>=21)t-=7;
    returnShot(t);
}
static void returnShot(float t){
    if(t<64){factShot(t);return;}
    if(t<69.5f){
        // Sample the forward shot from second 23 back to 17.5 on the frame grid.
        int frameIndex=87*FPS-lroundf(t*FPS);
        float s=(float)frameIndex/FPS-14;
        openingTransform(3.4f+(s-3.5f)*4.8f/5.5f);
        return;
    }
    float u=ease((t-69.5f)/3);
    for(int j=0;j<H;j++)for(int i=0;i<W;i++){
        float x=(i-640)/740.f,y=(j-305)/510.f;
        pixels[j][i]=times((Vec){10,34,51},u*(1-.9f*ramp(x*x+y*y,0,1)));
    }
    memset(depth,0,sizeof depth);
    bead((Vertex){{640,360-44*u,1},{0},158-75*u},honey,1,1.35f*u);
    clearOverlay();
    pearlTitle(@"FACT",ease((t-71.25f)/1.25f));
    paintOverlay();
}
