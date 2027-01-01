#pragma once
#include "sequence-step.h"

// Unwind a numbered green fact into a gold index and a green fact.
// The numeral follows the gold surface all the way through the lift.
static void unwindIndex(int n,float x,float y,float r,float f,float combine,float settle){
    float u=ease(f),lift=118*u*(1-settle);
    float cx=x+15*sinf(M_PI*u),cy=y-lift;
    float spread=windowed(f,0,1,.23f);
    float bx=x+29*combine+29*settle;
    float by=y+34*sinf(M_PI*combine);
    if(f<=0){
        goldMark(x,y,r,derivedPearl,1);pearlCount(n,x,y,r,1);return;
    }
    if(spread>0){
        goldMark(x,y,r,derivedPearl,1-spread);
        for(int k=0;k<N;k++){
            int g=group[k];
            BOOL up=g%2;
            float theta=(up?1:-1)*u*(2.5f+g/2*1.25f);
            Vec p=points[k];
            float a=p.x*cosf(theta)-p.z*sinf(theta),z=p.x*sinf(theta)+p.z*cosf(theta);
            float xx=(up?cx:x)+r*(a+(g/2-1)*.47f*sinf(M_PI*u));
            float yy=(up?cy:y)+r*p.y;
            Vec dye=up?mix3(derivedPearl,honey,ease(f/.5f)):derivedPearl;
            Vec c=mix3(pearl(a,p.y,fabsf(z)),dye,.78f);
            float power=spread*r*r/12000.f*(z<0?.16f:1.55f)*(.25f+.75f*fabsf(z));
            for(int j=yy;j<=((int)yy)+1;j++)for(int i=xx;i<=((int)xx)+1;i++)
                add(&pixels[j][i],c,power*(1-fabsf(xx-i))*(1-fabsf(yy-j)));
        }
    }else goldMark(bx,by,r,derivedPearl,1);
    if(f>.5f)goldMark(cx,cy,r,honey,1-spread);
    pearlCount(n,cx,cy,r,1);
}
static void encodedShot(float t){
    if(t<14.5f){sequenceShot(2*t);return;}
    for(int j=0;j<H;j++)for(int i=0;i<W;i++){
        float x=(i-640)/740.f,y=(j-305)/510.f;
        pixels[j][i]=times((Vec){10,34,51},1-.9f*ramp(x*x+y*y,0,1));
    }
    clearOverlay();
    float align=ease((t-15.3f)/3.4f),r=39-15*align;
    float settle=ease((t-40.5f)/1.85f);
    float pitch=52+6*align;
    float y=426-110*align;
    goldMark(640-10*pitch,y,r,sea,1);
    pearlCount(0,640-10*pitch,y,r,1);
    for(int i=0;i<10;i++){
        float x=640+(2*i-9)*pitch;
        float start=i==0?26.5f:29.55f+(i-1)*.91f;
        float f=(t-start)/(i==0?1.9f:1.25f);
        float combine=ease((t-start-(i==0?2.05f:1.29f))/(i==0?1.25f:.94f));
        float otherX=x+pitch-29*combine+29*settle;
        if(combine<1)goldMark(otherX,y+34*sinf(M_PI*combine),r,derivedPearl,1);
        unwindIndex(i+1,x,206+110*align,r,f,combine,settle);
    }
    opacity(windowed(t,14.8f,26.35f,.68f));
    subtitle(@"A limiting process ensures every other FACT",2);
    subtitle(@"is rationally numbered because given two true facts",1);
    subtitle(@"it is a fact both are true.",0);
    float final=ease((t-42.45f)/.85f);
    pearlTitle(@"ENCODED",final);
    opacity(final);
    subtitle(@"A numbered list of true rational deductions",1);
    subtitle(@"about facts about the world.",0);
    paintOverlay();
}
