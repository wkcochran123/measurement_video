#pragma once
#include "indexing.h"
static void countableShot(float t){
    if(t<73.5f){rationalShot(t);return;}
    for(int j=0;j<H;j++)for(int i=0;i<W;i++){
        float x=(i-640)/740.f,y=(j-305)/510.f;
        pixels[j][i]=times((Vec){10,34,51},1-.9f*ramp(x*x+y*y,0,1));
    }
    clearOverlay();
    // Retrace only the uninterrupted count, skipping the earlier rehearsal.
    const float beats[]={50.25,53.5,56.2,58.5,60.55,62.45,64.2,65.85,67.4,68.9,70.4};
    BOOL replay=t>=89.5f;
    float pos=replay?50.25f+1.1f*(t-89.5f):70.4f-1.5f*1.1f*(t-75.5f);
    int i=0;
    while(i<9 && pos>=beats[i+1])i++;
    float phase=i?((pos-beats[i])/(beats[i+1]-beats[i])-.035f)/.89f:(pos-50.25f)/2.8f;
    float grain=windowed(phase,0,1,.16f),gold=1-ease((t-109.5f)/1.65f);
    for(int j=0;j<10;j++){
        float x=172+104*j;
        if(i!=j || t>=109.5f)goldMark(x,206,39,honey,gold);
        pearlCount(j+1,x,206,39,gold*(i==j?1-grain:1));
    }
    if(t<109.5f){
        for(int j=0;j<i;j++)goldMark(120+104*j,426,39,sea,1);
        transfer(172+104*i,206,426,104,39,phase);
        if(replay){
            // The origin at column zero never receives a numeral.
            for(int j=1;j<=i;j++)pearlCount(j,120+104*j,426,39,j==i?1-grain:1);
            pearlCount(i+1,120+104*(i+1),426,39,ease((phase-.82f)/.18f));
        }
    }else{
        float y=426-110*ease((t-110.35f)/2.15f);
        for(int j=0;j<=10;j++){
            goldMark(120+104*j,y,39,sea,1);
            if(j>0)pearlCount(j,120+104*j,y,39,1);
        }
    }
    opacity(windowed(t,73.5f,111.6f,.65f));
    cardLine(@"FACTS are obviously COUNTABLE.",642,37);
    float finish=ease((t-111.95f)/.85f);
    words(@"COUNTABLE",640,542,27,amber,finish);
    opacity(finish);
    cardLine(@"Given a fact, we can count how many times",604,35);
    cardLine(@"we see that fact *after the fact*.",651,35);
    paintOverlay();
}
