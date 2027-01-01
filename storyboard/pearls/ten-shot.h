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
// Six winding sets. Each set rotates rigidly and follows a destination.
static void coloredBands(float x,float y,float ax,float ay,float bx,float by,float r,float phase,Vec dye,Vec leftDye,BOOL keepCenter){
    float grain=ease(phase/.18f)*ease((1-phase)/.18f);
    float u=ease((phase-.1f)/.8f),arc=sinf(M_PI*u);
    if(phase<.5f)goldMark(x,y,r,dye,1-grain);
    else{
        goldMark(ax,ay,r,leftDye,1-grain);
        goldMark(bx,by,r,dye,1-grain);
        if(keepCenter)goldMark(x,y,r,dye,1-grain);
    }
    if(grain<=0)return;
    float dx[6],dy[6],co[6],si[6];
    for(int g=0;g<6;g++){
        int side=g%2?1:-1;
        float angle=side*u*(2.5f+g/2*1.25f),a=g/2*2*M_PI/3+.4f;
        // For three pearls, one pair of bands reforms at the origin.
        BOOL center=keepCenter && g>=4;
        dx[g]=x+u*((center?x:g%2?bx:ax)-x)+side*r*(ay==by?.68f:.28f)*arc*cosf(a);
        dy[g]=y+u*((center?y:g%2?by:ay)-y)+r*.68f*arc*sinf(a);
        co[g]=cosf(angle);si[g]=sinf(angle);
    }
    for(int k=0;k<N;k++){
        int g=group[k]; Vec p=points[k];
        float X=p.x*co[g]-p.z*si[g],Z=p.x*si[g]+p.z*co[g];
        float h=dx[g]+r*X,v=dy[g]+r*p.y;
        Vec c=mix3(pearl(X,p.y,fabsf(Z)),g%2?dye:mix3(dye,leftDye,u),.648f);
        float light=grain*r*r*(keepCenter?1.5f:1)/12900.f*(Z<0?.16f:1.55f)*(.25f+.75f*fabsf(Z));
        for(int j=(int)v;j<=(int)v+1;j++)for(int i=(int)h;i<=(int)h+1;i++){
            if((unsigned)i<W && (unsigned)j<H)add(&pixels[j][i],c,light*(1-fabsf(h-i))*(1-fabsf(v-j)));
        }
    }
}
static void splitBands(float x,float y,float ax,float ay,float bx,float by,float r,float phase,Vec dye,BOOL keepCenter){
    coloredBands(x,y,ax,ay,bx,by,r,phase,dye,dye,keepCenter);
}
static void smallBT(float x,float y,float ax,float ay,float bx,float by,float r,float phase,Vec dye){
    splitBands(x,y,ax,ay,bx,by,r,phase,dye,NO);
}
static void pearlCount(int value,float x,float y,float radius,float alpha){
    words([NSString stringWithFormat:@"%d",value],x,y,radius*(value>=100?.66f:68.f/83),0x172b39,alpha);
}

// Number and Natural use the same four BT passes. Only the outer
// pearls split on the last pass, leaving the six middle pearls whole.
static void splitRow(float time,const float stop[5],const float pitch[5],
                     const float rad[5],float labels){
    const int count[]={1,2,4,8,10};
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
static void numberShot(float t){
    if(t<.4f){returnShot(73);return;}
    for(int j=0;j<H;j++)for(int i=0;i<W;i++){
        float x=(i-640)/740.f,y=(j-305)/510.f;
        pixels[j][i]=times((Vec){10,34,51},1-.9f*ramp(x*x+y*y,0,1));
    }
    memset(depth,0,sizeof depth);clearOverlay();
    pearlTitle(@"FACT",ease((1.1f-t)/.7f));
    pearlTitle(@"Number",windowed(t,1.15,3.9,.6));
    const float pitch=78,r=30,top=213,low=405,left=94;
    if(t<7.25f){
        const float stops[]={.95f,2.95f,4.55f,5.95f,7.25f};
        const float spacing[]={0,204,158,98,pitch};
        const float radii[]={83,73,57,37,r};
        splitRow(t,stops,spacing,radii,0);
    }else if(t<12.5f){
        float rise=ease((t-10.8f)/1.7f);
        float start=640-4.5f*pitch-2.5f*pitch*rise;
        float y=316+(top-316)*rise;
        for(int n=0;n<10;n++)goldMark(start+n*pitch,y,r,honey,1);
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
    opacity(windowed(t,7.25,10.85,.48));subtitle(@"This looks like 10 pearls.",0);
    opacity(windowed(t,22,25.85,.5));subtitle(@"This is obviously more.",0);
    opacity(windowed(t,32.75,36.8,.5));subtitle(@"This is obviously fewer.",0);
    paintOverlay();
}
