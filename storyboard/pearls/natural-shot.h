#pragma once
#include "counted.h"

// The two contributors send complementary halves of three winding bands.
// Earlier pearls remain whole. Both routes end on the same new surface.
static void nextGold(float left,float pitch,float radius,int n,float phase,float y){
    float u=ease((phase-.1f)/.78f),arc=sinf(M_PI*u);
    float grain=windowed(phase,0,1,.17f);
    float target=left+n*pitch;
    for(int i=0;i<n;i++)
        goldMark(left+i*pitch,y,radius,honey,i<n-2?1:1-grain);
    if(phase>.5f)goldMark(target,y,radius,honey,1-grain);
    if(grain<=0)return;
    float c[6],s[6];
    for(int g=0;g<6;g++){
        float a=(1+g/2)*2*M_PI*u;
        c[g]=cosf(a);s[g]=sinf(a);
    }
    for(int side=-1;side<=1;side+=2){
        float x=target-(side<0?2:1)*pitch;
        for(int k=0;k<N;k++){
            int g=group[k];
            BOOL travel=(g%2 && (k/2%2?1:-1)==side);
            Vec p=points[k];
            float X=p.x*c[g]-p.z*s[g],Z=p.x*s[g]+p.z*c[g];
            float h=x+(travel?(target-x)*u:0)+radius*X;
            float v=y+radius*(p.y+arc*(travel?side*1.94f+(g/2-1)*.54f:(g/2-1)*.33f));
            Vec color=mix3(pearl(X,p.y,fabsf(Z)),honey,.648f);
            float power=grain*radius*radius/13200.f*(Z<0?.16f:1.55f)*(.25f+.75f*fabsf(Z));
            for(int j=(int)v;j<=(int)v+1;j++)for(int i=(int)h;i<=(int)h+1;i++)
                if((unsigned)i<W && (unsigned)j<H)add(&pixels[j][i],color,power*(1-fabsf(h-i))*(1-fabsf(v-j)));
        }
    }
}
static void tens(float time,float labels){
    const float stop[]={2,5,7.6,10,12.3};
    const float pitch[]={0,192,165,116,100},rad[]={83,70,60,43,39};
    splitRow(time,stop,pitch,rad,labels);
}
static void countGoldAt(int n,float f,float y){
    float progress=n+ease((f-.05f)/.87f);
    float pitch=fminf(192,756/(progress-1));
    nextGold(640-(progress-1)*pitch/2,pitch,pitch*31/84,n,(f-.045f)/.89f,y);
}
static void countGold(int n,float f){ countGoldAt(n,f,316); }
// Return to a single pearl, show a direct three-way split, then repeat
// the two-source construction on precisely the same three positions.
static void sleeveTrick(float t){
    const float r=192*31.f/84;
    if(t<2.5f)countGold(2,(2.5f-t)/2.5f);
    else if(t<4.9f)smallBT(640,316,544,316,736,316,r,(4.9f-t)/2.4f,honey);
    else if(t<13.4f){
        splitBands(640,316,448,316,832,316,r,(t-8.3f)/4.2f,honey,YES);
        opacity(windowed(t,5.0f,8.35f,.45f));
        subtitle(@"Nothing up my sleeve.",0);
    }else if(t<15.6f)countGold(2,(15.6f-t)/2.2f);
    else{
        countGold(2,(t-15.6f)/3.3f);
        opacity(windowed(t,19.0f,24.0f,.65f));
        subtitle(@"That’s how the coin ends up under all three cards.",0);
    }
}
static void naturalShot(float t){
    clearOverlay();
    for(int j=0;j<H;j++)for(int i=0;i<W;i++){
        float x=(i-640)/740.f,y=(j-305)/510.f;
        pixels[j][i]=times((Vec){10,34,51},1-.9f*ramp(x*x+y*y,0,1));
    }
    if(t<29.5f){
        float clock=t<23.5f?t:12.3f-(t-23.5f)*7.3f/6;
        tens(clock,1-ease((t-18)/1.05f));
        pearlTitle(@"Natural",windowed(t,.3,2.55,.5));
        opacity(windowed(t,12.55,17.95,.6));
        subtitle(@"You may think this is *obviously* 100.",1);
        subtitle(@"Nothing is stopping you.",0);
        opacity(windowed(t,19.05,23.35,.6));
        subtitle(@"Except if the numbers went away.",0);
    }else if(t<36){
        countGold(2,(t-30.35f)/3.95f);
    }else if(t<60){
        sleeveTrick(t-36);
    }else if(t<73.2f){
        // The trick ends on three. Continue directly from three to ten.
        const float starts[]={60,62.55,64.7,66.65,68.45,70.15,71.7,73.2};
        int i=0;
        while(i<6 && t>=starts[i+1])i++;
        countGold(i+3,(t-starts[i])/(starts[i+1]-starts[i]));
    }else{
        for(int i=0;i<10;i++)goldMark(262+84*i,316,31,honey,1);
        float fade=ease((t-73.2f)/.9f);
        pearlTitle(@"ADMISSIBLE",fade);
        opacity(fade);
        subtitle(@"The last two carry the count to the right.",0);
    }
    paintOverlay();
}
