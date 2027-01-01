#pragma once
#include "natural-shot.h"

static void ballInView(float x,float y,float r,Vec dye,float alpha){
    if(x+r<-2 || x-r>W+2 || alpha<=0)return;
    for(int j=y-r-1;j<=y+r+1;j++)for(int i=MAX(0,(int)(x-r-1));i<W&&i<=x+r+1;i++){
        float a=(i-x)/r,b=(j-y)/r,q=a*a+b*b;
        float cover=fminf(1,.5f+r*(1-sqrtf(q)));
        if(cover<=0)continue;
        Vec c=mix3(pearl(a,b,sqrtf(fmaxf(0,1-q))),dye,.648f);
        pixels[j][i]=mix3(pixels[j][i],c,cover*alpha);
    }
}

// Preserve both original facts. Each new combination is green.
static const Vec derivedPearl={42,205,113};
static Vec factColor(int j){return j==0?sea:derivedPearl;}
static Vec indexColor(int j){return j==0?honey:derivedPearl;}

// The travelling halves
// of the three winding bands complete each other at the right vertex.
static void transfer(float gx,float gy,float by,float pitch,float r,float phase){
    float u=ease((phase-.09f)/.72f),arc=sinf(M_PI*u);
    float grain=windowed(phase,0,1,.155f);
    float tx=gx+pitch/2;
    int column=lroundf((gx-172)/pitch);
    ballInView(gx,gy,r,indexColor(column),1-grain);
    ballInView(gx-pitch/2,by,r,factColor(column),1-grain);
    if(phase>.5f)ballInView(tx,by,r,derivedPearl,1-grain);
    if(grain<=0)return;
    float c[6],s[6];
    for(int g=0;g<6;g++){
        float a=(1+g/2)*2*M_PI*u;
        c[g]=cosf(a);s[g]=sinf(a);
    }
    for(int side=-1;side<=1;side+=2){
        BOOL gold=side<0;
        float x=gold?gx:gx-pitch/2,y=gold?gy:by;
        for(int k=0;k<N;k++){
            int g=group[k];
            BOOL moving=(g%2 && (k/2%2?1:-1)==side);
            Vec p=points[k];
            float X=p.x*c[g]-p.z*s[g],Z=p.x*s[g]+p.z*c[g];
            float h=x+(moving?(tx-x)*u:0)+r*X;
            float v=y+(moving?(by-y)*u:0)+r*(p.y+arc*(moving?side*1.03f+(g/2-1)*.39f:(g/2-1)*.23f));
            Vec dye=gold?indexColor(column):factColor(column);
            Vec color=mix3(pearl(X,p.y,fabsf(Z)),dye,moving?.89f:.65f);
            float power=grain*r*r/(moving?10100.f:15700.f)*(Z<0?.16f:1.55f)*(.25f+.75f*fabsf(Z));
            for(int j=(int)v;j<=(int)v+1;j++)for(int i=(int)h;i<=(int)h+1;i++){
                if((unsigned)i<W && (unsigned)j<H)add(&pixels[j][i],color,power*(1-fabsf(h-i))*(1-fabsf(v-j)));
            }
        }
    }
}
static void rationalShot(float t){
    // Run the two counts at 1.10x and preserve the caption holds.
    if(t>32)t+=.1f*fminf(t-32,38.4f/1.1f);
    if(t<1.25f){naturalShot(73.2f+.9f*ease((1.25f-t)/.95f));return;}
    for(int j=0;j<H;j++)for(int i=0;i<W;i++){
        float x=(i-640)/740.f,y=(j-305)/510.f;
        pixels[j][i]=times((Vec){10,34,51},1-.9f*ramp(x*x+y*y,0,1));
    }
    clearOverlay();
    if(t<4.5f){
        float u=ease((t-3.05f)/1.45f);
        for(int i=0;i<10;i++)goldMark(640+(i-4.5f)*(84+16*u),316,31+8*u,honey,1);
    }else if(t<13){
        tens(12.3f-10.3f*(t-4.5f)/8.5f,0);
    }else if(t<32){
        float place=ease((t-20.9f)/2.1f);
        float gx=640+173*place,gy=316,r=83;
        goldMark(gx,gy,r,honey,1);
        goldMark(467,316,r,sea,ease((t-21.6f)/1.65f));
        pearlTitle(@"We obviously live in a universe of multiple facts,",windowed(t,13.35f,23.7f,.75f));
        opacity(windowed(t,16.95f,23.7f,.75f));
        subtitle(@"that must be unrelated to the fact you are watching this.",0);
        opacity(windowed(t,23.9f,30,.65f));
        subtitle(@"we can probably combine these facts",1);
        subtitle(@"to make a new fact about the universe.",0);
    }else{
        pearlTitle(@"Rational",windowed(t,43,70.4f,.65f));
        opacity(windowed(t,43.35f,70.4f,.65f));
        subtitle(@"just a numbered list of FACTS about the world",0);
        opacity(1);
        // Hold the complete line for a second, then separate the two rows.
        if(t<44.595f){
            float lift=ease((t-43.275f)/1.32f);
            goldMark(120,316+110*lift,39,sea,1);
            pearlCount(0,120,316+110*lift,39,1);
            for(int j=0;j<10;j++){
                float x=224+104*j-52*lift,y=316-110*lift;
                goldMark(x,y,39,indexColor(j),1);
                pearlCount(j+1,x,y,39,1);
            }
            paintOverlay();
            return;
        }
        // Rehearse the first exchange in both directions before proceeding.
        float phase=t<47.5f?(t-44.595f)/2.305f:t<50.25f?(49.9f-t)/2.4f:(t-50.25f)/2.8f;
        int i=0;
        if(t>=53.5f){
            const float beats[]={53.5,56.2,58.5,60.55,62.45,64.2,65.85,67.4,68.9,70.4};
            i=1;
            while(i<9 && t>=beats[i])i++;
            phase=((t-beats[i-1])/(beats[i]-beats[i-1])-.035f)/.89f;
        }
        for(int j=0;j<10;j++){
            float x=172+104*j;
            if(i!=j)goldMark(x,206,39,indexColor(j),1);
            pearlCount(j+1,x,206,39,i==j?1-windowed(phase,0,1,.16f):1);
        }
        for(int j=0;j<i;j++)goldMark(120+104*j,426,39,factColor(j),1);
        transfer(172+104*i,206,426,104,39,phase);
        pearlCount(0,120,426,39,1);
        opacity(windowed(t,70.7f,76.5f,.65f));
        subtitle(@"Each number marks a step in the sequence.",1);
        subtitle(@"We call this *indexing*.",0);
    }
    paintOverlay();
}
