#pragma once
#include "sample-pairs.h"

static void sampleMark(int n,float x,float y,float r,float alpha){
    goldMark(x,y,r,rowPigment(n),alpha);
}

static void stationaryCount(float t){
    clearOverlay();
    sampleBackground();
    const float left=380,mid=640,right=900,y=370,r=80;
    if(t<6){
        // Unwind the stack to its seed without repopulating the long row.
        float slot=9*(1-ease(t/6));
        nestedPearls(slot,0,0,1-ease((t-4.9f)/1.1f),YES);
    }else if(t<9){
        float u=ease((t-6)/2);
        sampleMark(0,120+(left-120)*u,316+(y-316)*u,39+(r-39)*u,1);
        sampleMark(1,224+(right-224)*u,316+(y-316)*u,39+(r-39)*u,1);
    }else{
        // One fixed stage. Make n, then fold (n-2,n-1) into n-1.
        const float beats[]={9,15,19,22.3f,25.2f,27.8f,30.2f,32.4f,34.5f,37};
        int i=0;
        while(i<8 && t>=beats[i+1])i++;
        int n=i+2;
        float f=(t-beats[i])/(beats[i+1]-beats[i]);
        float x=right+(mid-right)*ease(f/.25f);
        if(f<.57f){
            float phase=(f-.12f)/.36f,grain=windowed(phase,0,1,.16f);
            sampleMark(n-2,left,y,r,1-grain);
            sampleMark(n-1,x,y,r,1-grain);
            if(phase>.5f)sampleMark(n,right,y,r,1-grain);
            countBands(left,x,right,y,r,rowPigment(n-2),rowPigment(n-1),
                       rowPigment(n),YES,phase,grain);
        }else{
            float back=1-ease((f-.57f)/.34f);
            coloredBands(left,y,left,y,mid,y,r,back,rowPigment(n-1),rowPigment(n-2),NO);
            sampleMark(n,right,y,r,1);
        }
    }
    pearlTitle(@"Sample",1);
    paintOverlay();
}

// Rewind the long row directly, then use the stationary shot from 0:05.
// Hold the seed exactly at 0,1 to avoid bringing back a fragment of 2.
static void lineToStationary(float t){
    if(t<16.5f){
        samplePairs(t);
        return;
    }
    if(t>=26){
        stationaryCount(t-20);
        return;
    }
    clearOverlay();
    sampleBackground();
    float remaining=9-fminf(9,fmaxf(0,(t-18)*1.5f));
    if(remaining>=1){
        int n=1+(int)remaining;
        drawStep(n,(remaining-(n-1)-.02f)/.9f,YES,0,0,NO);
    }else if(remaining>0){
        // The original first split has blue zero as its left source.
        float phase=(remaining-.02f)/.9f,grain=windowed(phase,0,1,.16f);
        sampleMark(0,120,316,39,1-grain);
        sampleMark(1,224,316,39,1-grain);
        if(phase>.5f)sampleMark(2,328,316,39,1-grain);
        countBands(120,224,328,316,39,sea,honey,rowPigment(2),YES,phase,grain);
    }else{
        float shell=ease(t-24)*(1-ease((t-24.9f)/1.1f));
        nestedPearls(0,0,0,shell,YES);
    }
    pearlTitle(@"Sample",ease(t-24));
    paintOverlay();
}
