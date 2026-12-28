#pragma once
#include "counted.h"

// The two contributors send complementary halves of three winding bands.
// Earlier pearls remain whole. Both routes end on the same new surface.
static void nextGold(float left,float pitch,float radius,int n,float phase){
    const float y=316;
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
    const int count[]={1,2,4,8,10};
    const float pitch[]={0,192,165,116,100},rad[]={83,70,60,43,39};
    int k=0;
    while(k<3 && time>=stop[k+1])k++;
    float f=(time-stop[k])/(stop[k+1]-stop[k]),z=ease(f);
    float phase=(f-.045f)/.89f;
    float r=rad[k]+(rad[k+1]-rad[k])*z;
    int n=count[k];
    for(int i=0;i<n;i++){
        float x=640+(i-(n-1)*.5f)*pitch[k];
        BOOL split=n<8 || i==0 || i==7;
        int a=n<8?2*i:i==0?0:i+1;
        float dest=640+(a-(count[k+1]-1)*.5f)*pitch[k+1];
        if(!split){
            float cx=x+(dest-x)*ease((phase-.1f)/.8f);
            goldMark(cx,316,r,honey,1);
            pearlCount(10,cx,316,r,labels);
        }else{
            smallBT(x,316,dest,316,dest+pitch[k+1],316,r,phase,honey);
            pearlCount(10,x,316,r,labels*(1-ease(phase/.15f)));
            for(int b=0;b<2;b++)pearlCount(10,dest+b*pitch[k+1],316,r,labels*ease((phase-.85f)/.15f));
        }
    }
}
static void countGold(int n,float f){
    float progress=n+ease((f-.05f)/.87f);
    float pitch=fminf(192,756/(progress-1));
    nextGold(640-(progress-1)*pitch/2,pitch,pitch*31/84,n,(f-.045f)/.89f);
}
static void naturalShot(float t){
    clearOverlay();
    if(t>=36 && t<54){
        opacity(windowed(t,36.35f,53.65f,1));
        cardLine(@"It is possible to reconfigure the Banach–Tarski magic trick",222,37);
        cardLine(@"to make three balls from two.",277,37);
        cardLine(@"We use this apparent paradox of mathematics to count.",377,37);
        cardLine(@"The next number depends on the two before it.",477,39);
        paintOverlay();
        return;
    }
    for(int j=0;j<H;j++)for(int i=0;i<W;i++){
        float x=(i-640)/740.f,y=(j-305)/510.f;
        pixels[j][i]=times((Vec){10,34,51},1-.9f*ramp(x*x+y*y,0,1));
    }
    if(t<29.5f){
        float clock=t<23.5f?t:12.3f-(t-23.5f)*7.3f/6;
        tens(clock,1-ease((t-18)/1.05f));
        words(@"Natural",640,630,32,amber,windowed(t,.3,2.55,.5));
        opacity(windowed(t,12.55,17.95,.6));
        cardLine(@"You may think this is *obviously* 100.",605,37);
        cardLine(@"Nothing is stopping you.",655,37);
        opacity(windowed(t,19.05,23.35,.6));
        cardLine(@"Except if the numbers went away.",642,37);
    }else if(t<36){
        countGold(2,(t-30.35f)/3.95f);
    }else if(t<72){
        const float starts[]={55.5,58.8,61.35,63.5,65.45,67.25,68.95,70.5,72};
        int i=0;
        while(i<7 && t>=starts[i+1])i++;
        countGold(i+2,(t-starts[i])/(starts[i+1]-starts[i]));
    }else{
        for(int i=0;i<10;i++)goldMark(262+84*i,316,31,honey,1);
        float fade=ease((t-72)/.9f);{
            static NSBitmapImageRep *key;
            if(!key)key=[[NSBitmapImageRep alloc] initWithData:[NSData dataWithContentsOfFile:@"keyframes/002_Natural.png"]];
            if(key.pixelsWide!=W || key.pixelsHigh!=H)exit(3);
            for(int j=0;j<H;j++){
                const unsigned char *p=key.bitmapData+j*key.bytesPerRow;
                for(int i=0;i<W;i++,p+=key.bitsPerPixel/8)pixels[j][i]=mix3(pixels[j][i],(Vec){p[0],p[1],p[2]},fade);
            }
            return;
        }
    }
    paintOverlay();
    float alpha=t<36?ease((36-t)/1.1f):ease((t-54)/1.2f);
    if(alpha<1)for(int j=0;j<H;j++)for(int i=0;i<W;i++)pixels[j][i]=times(pixels[j][i],alpha);
}
