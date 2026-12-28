#pragma once
#define numberShot comparisonShot
#include "ten-shot.h"
#undef numberShot

// Viewed from slightly above. Draw the mouth behind the incoming sphere,
// then the front of the bowl and the lifted cap in front of it.
static void shellPart(float x,float y,float r,float lift,int part){
    float cy=y-(part==2?lift:0);
    for(int j=cy-r-2;j<=cy+r+2;j++)for(int i=x-r-1;i<=x+r+1;i++){
        float a=(i-x)/r,b=(j-cy)/r,q=a*a+b*b;
        float edge=fminf(1,.5f+r*(1-sqrtf(q)));
        if(edge<=0)continue;
        float z=sqrtf(fmaxf(0,1-q)),rim=.21f*sqrtf(fmaxf(0,1-a*a));
        Vec c=mix3(pearl(a,b,z),honey,.648f);
        if(part==0){
            float d=sqrtf(a*a+b*b/(.21f*.21f));
            edge*=fminf(1,.5f+.21f*r*(1-d));
            if(edge<=0)continue;
            c=mix3((Vec){77,39,14},(Vec){173,98,33},.45f+.45f*b/.21f);
            c=mix3(c,(Vec){255,218,145},ease((d-.77f)/.15f));
        }else{
            float dist=(b-rim)*r*(part==1?1:-1);
            edge*=fminf(1,.5f+dist);
            if(edge<=0)continue;
            c=mix3(c,part==1?(Vec){255,221,154}:(Vec){139,81,31},.8f*ease((2-dist)/2)*ease(lift/7));
        }
        pixels[j][i]=mix3(pixels[j][i],c,edge);
    }
}
static void pearlCount(int value,float x,float y,float radius,float alpha){
    words([NSString stringWithFormat:@"%d",value],x,y,radius*68/83,0x172b39,alpha);
}
static void numberShot(float t){
    if(t>44)t+=.1f*fminf(t-44,17/1.1f);
    if(t<37){comparisonShot(t);return;}
    for(int j=0;j<H;j++)for(int i=0;i<W;i++){
        float x=(i-640)/740.f,y=(j-305)/510.f;
        pixels[j][i]=times((Vec){10,34,51},1-.9f*ramp(x*x+y*y,0,1));
    }
    clearOverlay();
    if(t<44){
        float u=ease((t-42.3f)/1.7f);
        for(int n=0;n<5;n++)goldMark(94+n*78,405,30,honey,1-ease((t-41.6f)/1.15f));
        for(int n=0;n<10;n++)goldMark(94+78*n+u*(60+30*n),213+u*147,30+10*u,honey,1);
        for(int n=0;n<10;n++)
            pearlCount(1,94+78*n+u*(60+30*n),213+u*147,30+10*u,ease((t-42.76f-n*.055f)/.45f));
        opacity(windowed(t,37,41.65,.52));
        cardLine(@"The different values are *obviously* DISTINGUISHABLE.",642,35);
    }else if(t<61){
        const float start[]={44,46.8,49,50.55,52.1,53.65,55.2,56.75,58.3,61};
        int k=0;
        while(t>=start[k+1])k++;
        float f=(t-start[k])/(start[k+1]-start[k]);
        float slide=ease((f-.57f)/.43f),remaining=9-k-slide;
        float pitch=fminf(198,1080/(1+remaining)),r=pitch/2.7f;
        float x=640-pitch*remaining/2+pitch*(1-slide),y=360;
        for(int n=1;n<=8-k;n++)goldMark(x+n*pitch,y,r,honey,1);
        for(int n=1;n<=8-k;n++)pearlCount(1,x+n*pitch,y,r,1);
        float open=windowed(f,.015f,.925f,.29f);
        float cross=ease((f-.19f)/.36f),fall=ease((f-.54f)/.25f);
        float height=1.27f*r*ease((f-.07f)/.26f)*(1-fall);
        if(open>0)shellPart(x,y,r,2.36f*r*open,0);
        float inner=r*(1-.26f*ease((f-.08f)/.31f));
        goldMark(x-pitch*(1-cross),y-height,inner,honey,1);
        pearlCount(k+1,x-pitch*(1-cross),y-height,inner,1-ease((f-.60f)/.10f));
        pearlCount(1,x,y,r,1-ease((f-.015f)/.09f));
        float reveal=ease((f-.864f)/.1f);
        pearlCount(k+2,x,y,r*(.74f+.26f*reveal+.09f*windowed(f,.93f,1,.034f)),reveal);
        if(open>0){
            shellPart(x,y,r,2.36f*r*open,1);
            shellPart(x,y,r,2.36f*r*open,2);
        }else goldMark(x,y,r,honey,1);
    }else{
        float u=ease((t-61)/1.25f);
        goldMark(640,360-44*u,198/2.7f+(83-198/2.7f)*u,honey,1);
        pearlCount(10,640,360-44*u,198/2.7f+(83-198/2.7f)*u,1);
        opacity(windowed(t,62.55,68.5,.65));
        cardLine(@"This pearl apparently *carries* ten copies.",642,37);
    }
    paintOverlay();
}
