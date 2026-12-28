#pragma once
#include "return-shot.h"
static void goldMark(float x,float y,float r,Vec dye,float alpha){
    if(alpha<=0)return;
    for(int j=y-r-1;j<=y+r+1;j++)for(int i=x-r-1;i<=x+r+1;i++){
        float a=(i-x)/r,b=(j-y)/r,q=a*a+b*b;
        float cover=fminf(1,.5f+r*(1-sqrtf(q)));
        if(cover<=0)continue;
        Vec c=mix3(pearl(a,b,sqrtf(fmaxf(0,1-q))),dye,.648f);
        pixels[j][i]=mix3(pixels[j][i],c,cover*alpha);
    }
}
// Six winding sets. Each set rotates rigidly and follows one of two destinations.
static void smallBT(float x,float y,float ax,float ay,float bx,float by,float r,float phase,Vec dye){
    float grain=ease(phase/.18f)*ease((1-phase)/.18f);
    float u=ease((phase-.1f)/.8f),arc=sinf(M_PI*u);
    if(phase<.5f)goldMark(x,y,r,dye,1-grain);
    else for(int i=0;i<2;i++)goldMark(i?bx:ax,i?by:ay,r,dye,1-grain);
    if(grain<=0)return;
    float dx[6],dy[6],co[6],si[6];
    for(int g=0;g<6;g++){
        int side=g%2?1:-1;
        float angle=side*u*(2.5f+g/2*1.25f),a=g/2*2*M_PI/3+.4f;
        dx[g]=x+u*((g%2?bx:ax)-x)+side*r*(ay==by?.68f:.28f)*arc*cosf(a);
        dy[g]=y+u*((g%2?by:ay)-y)+r*.68f*arc*sinf(a);
        co[g]=cosf(angle);si[g]=sinf(angle);
    }
    for(int k=0;k<N;k++){
        int g=group[k]; Vec p=points[k];
        float X=p.x*co[g]-p.z*si[g],Z=p.x*si[g]+p.z*co[g];
        float h=dx[g]+r*X,v=dy[g]+r*p.y;
        Vec c=mix3(pearl(X,p.y,fabsf(Z)),dye,.648f);
        float light=grain*r*r/12900.f*(Z<0?.16f:1.55f)*(.25f+.75f*fabsf(Z));
        for(int j=(int)v;j<=(int)v+1;j++)for(int i=(int)h;i<=(int)h+1;i++){
            if((unsigned)i<W && (unsigned)j<H)add(&pixels[j][i],c,light*(1-fabsf(h-i))*(1-fabsf(v-j)));
        }
    }
}
static void numberShot(float t){
    if(t<.4f){returnShot(73);return;}
    for(int j=0;j<H;j++)for(int i=0;i<W;i++){
        float x=(i-640)/740.f,y=(j-305)/510.f;
        pixels[j][i]=times((Vec){10,34,51},1-.9f*ramp(x*x+y*y,0,1));
    }
    memset(depth,0,sizeof depth);clearOverlay();
    words(@"FACT",640,630,32,amber,ease((1.1f-t)/.7f));
    words(@"Number",640,630,32,amber,windowed(t,1.15,3.9,.6));
    const float pitch=78,r=30,top=213,low=405,left=94;
    if(t<12.5f){
        float settle=ease((t-2.6f)/1.65f),rise=ease((t-10.8f)/1.7f);
        float start=640-4.5f*pitch*settle-2.5f*pitch*rise;
        float y=316+(top-316)*rise;
        goldMark(start,y,83+(r-83)*settle,honey,1);
        for(int n=1;n<10;n++){
            float u=ease((t-4.05f-(n-1)*.31f)/.48f);
            if(u>0)goldMark(start+(n-1+u)*pitch,y,r*u,honey,u);
        }
    }else if(t<17.5f){
        for(int n=0;n<10;n++){
            float x=left+n*pitch;
            smallBT(x,top,x,top,x,low,r,(t-12.6f-n*.18f)/2.55f,honey);
        }
    }else{
        for(int n=0;n<10;n++)goldMark(left+n*pitch,top,r,honey,1);
        // Forward and reverse use the same edge split. Keep completed columns still.
        float count=t<26?fminf(15,10+(t-17.5f)/.84f):fmaxf(5,15-(t-26)/.64f);
        int whole=(int)count;
        for(int n=0;n<whole-1;n++)goldMark(left+n*pitch,low,r,honey,1);
        float x=left+(whole-1)*pitch;
        smallBT(x,low,x,low,x+pitch,low,r,(count-whole)/.88f,honey);
    }
    words(@"This looks like 10 pearls.",640,630,36,amber,windowed(t,7.25,10.85,.48));
    words(@"This is obviously more.",640,630,36,amber,windowed(t,22,25.85,.5));
    words(@"This is obviously fewer.",640,630,36,amber,windowed(t,32.75,36.8,.5));
    paintOverlay();
}
