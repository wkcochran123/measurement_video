#pragma once
#include "pair-count.h"

// Integral of a smooth speed ramp. Three seconds accelerating and three
// braking, with seven seconds at ten pearls per second, advance 100 slots.
static float fastDistance(float t){
    if(t<=0)return 0;
    if(t>=13)return 100;
    if(t>10)return 100-fastDistance(13-t);
    if(t>=3)return 10*(t-1.5f);
    float u=t/3;
    return 30*u*u*u*(1-.5f*u);
}

static void trackSteps(float t,float steps,float labels,BOOL rewind){
    // Sample across the shutter during the fast pass to soften the rotating
    // bands and keep the row moving left across the frame as we track right.
    int samples=rewind || (t>.1f && t<12.5f)?4:1;
    static Vec exposure[300][W];
    for(int s=0;s<samples;s++){
        float instant=t+((s+.5f)/samples-.5f)*.85f/FPS;
        float distance=rewind ? 150-1.5f*fastDistance(instant*13/15)
                              : 40+fastDistance(instant)+steps;
        distance=fmaxf(0,distance);
        int complete=(int)distance;
        for(int j=s?166:0;j<(s?466:H);j++)for(int i=0;i<W;i++){
            float x=(i-640)/740.f,y=(j-305)/510.f;
            pixels[j][i]=times((Vec){10,34,51},1-.9f*ramp(x*x+y*y,0,1));
        }
        drawStep(10+complete,(distance-complete-.02f)/.9f,YES,
                 104*(1.5f+distance),labels,YES);
        if(samples>1)for(int j=166;j<466;j++)for(int i=0;i<W;i++){
            Vec *sum=&exposure[j-166][i];
            if(!s)*sum=(Vec){0};
            add(sum,pixels[j][i],1.f/samples);
            if(s==samples-1)pixels[j][i]=*sum;
        }
    }
}

static void resumeCount(float t){
    clearOverlay();
    // Fade the numerals in as the last split resolves. Leave time to read
    // the row through 150 before taking ten more steps at speaking speed.
    float labels=ease((t-12.55f)/1.25f)*(1-ease(t-30));
    float slow=fminf(11,fmaxf(0,t-15));
    float steps=slow<1?.5f*slow*slow:slow<10?slow-.5f:10-.5f*(11-slow)*(11-slow);
    trackSteps(t,steps,labels,NO);
    opacity(windowed(t,24.35f,29.85f,.5f));
    subtitle(@"Given two different pearls,",1);
    subtitle(@"which one has *more blue* in it?",0);
    paintOverlay();
}
