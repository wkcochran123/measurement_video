#pragma once
#include "sample-shell.h"
static void openProof(float t){
    if(t<30){inductives(t);return;}
    if(t>=42){inductives(t-12);return;}
    // Frame 900 is fully open, after FACT fades and before the recap.
    static Vec openNest[H][W];
    static BOOL ready=NO;
    if(!ready){
        inductives(30);
        memcpy(openNest,pixels,sizeof pixels);
        ready=YES;
    }
    memcpy(pixels,openNest,sizeof pixels);
    clearOverlay();
    opacity(windowed(t,30.1f,41.9f,.65f));
    subtitle(@"This is all true simply because you are watching this.",1);
    opacity(windowed(t,33.7f,41.9f,.65f));
    subtitle(@"And the extensive computer checked proof this is describing.",0);
    paintOverlay();
}
