#pragma once
#import <AppKit/AppKit.h>
#include "fact-cards.h"
static void returnShot(float t){
    if(t<64){factShot(t);return;}
    if(t<69.5f){
        // Sample the forward shot from second 23 back to 17.5 on the frame grid.
        int frameIndex=87*FPS-lroundf(t*FPS);
        float s=(float)frameIndex/FPS-14;
        openingTransform(3.4f+(s-3.5f)*4.8f/5.5f);
        return;
    }
    if(t>=72.5f){
        static NSBitmapImageRep *key;
        if(!key)key=[[NSBitmapImageRep alloc] initWithData:[NSData dataWithContentsOfFile:@"keyframes/000_FACT.png"]];
        if(key.pixelsWide!=W || key.pixelsHigh!=H || (key.bitsPerPixel!=24 && key.bitsPerPixel!=32))exit(3);
        for(int j=0;j<H;j++){
            const unsigned char *p=key.bitmapData+j*key.bytesPerRow;
            for(int i=0;i<W;i++,p+=key.bitsPerPixel/8)pixels[j][i]=(Vec){p[0],p[1],p[2]};
        }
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
    words(@"FACT",640,630,32,amber,ease((t-71.25f)/1.25f));
    paintOverlay();
}
