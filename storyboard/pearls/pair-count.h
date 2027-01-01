#pragma once
#include "countable.h"

// Keep both source colors visible until the two halves meet.
static void firstCombination(float t){
    float phase=(t-30.1f)/3.2f, u=ease((phase-.06f)/.72f);
    float grain=windowed(phase,0,1,.16f),arc=sinf(M_PI*u);
    float settle=ease((t-33.85f)/1.7f),r=83-44*settle;
    // Make room on the viewer's right. Preserve the order through the zoom.
    float x[]={467-45*u-302*settle,813-173*u-416*settle};
    const float y[]={316,316};
    float tx=858-530*settle,ty=316;
    for(int i=0;i<2;i++)goldMark(x[i],y[i],r,i?honey:sea,1-grain);
    if(phase>.5f)goldMark(tx,ty,r,derivedPearl,1-grain);
    if(grain>0){
        float co[6],si[6];
        for(int g=0;g<6;g++){
            float a=(g/2+1)*2*M_PI*u;
            co[g]=cosf(a);si[g]=sinf(a);
        }
        for(int i=0;i<2;i++)for(int k=0;k<N;k++){
            int g=group[k];Vec p=points[k];
            BOOL moving=g%2 && (p.y<0)==i;
            float X=p.x*co[g]-p.z*si[g],Z=p.x*si[g]+p.z*co[g];
            float h=x[i]+r*X+(moving?(tx-x[i])*u:0);
            float v=y[i]+r*(p.y+arc*((g/2-1)*.34f+(moving?(i?-1.22f:1.7f):0)));
            Vec dye=i?honey:sea;
            if(moving)dye=mix3(dye,derivedPearl,ease((phase-.78f)/.2f));
            Vec color=mix3(pearl(X,p.y,fabsf(Z)),dye,moving?.8f:.65f);
            float light=grain*r*r/12900.f*(Z<0?.16f:1.55f)*(.25f+.75f*fabsf(Z));
            for(int b=(int)v;b<=(int)v+1;b++)for(int a=(int)h;a<=(int)h+1;a++)
                add(&pixels[b][a],color,light*(1-fabsf(h-a))*(1-fabsf(v-b)));
        }
    }
    float labels=ease((settle-.5f)*2);
    pearlCount(1,x[1],y[1],r,labels);
    pearlCount(2,tx,ty,r,labels);
}

// One part blue and n-1 parts gold. Use the established green for an
// equal mix, with a yellow-green midpoint on the way back to gold.
static Vec rowPigment(int n){
    if(n==0)return sea;
    if(n==1)return honey;
    float blue=1.f/n;
    const Vec lime={160,210,66};
    return blue<=.25f ? mix3(honey,lime,4*blue)
                      : mix3(lime,derivedPearl,4*blue-1);
}

// A finite palette for the paint, independent of lighting and video compression.
static Vec screenPigment(int n){
    Vec p=rowPigment(n);
    return (Vec){roundf(p.x),roundf(p.y),roundf(p.z)};
}

static void countBands(float left,float right,float tx,float y,float r,Vec first,Vec second,
                       Vec target,BOOL graded,float phase,float grain){
    float u=ease((phase-.09f)/.78f),arc=sinf(M_PI*u);
    if(grain<=0)return;
    float c[6],s[6];
    for(int g=0;g<6;g++){
        float angle=(1+g/2)*2*M_PI*u;
        c[g]=cosf(angle);s[g]=sinf(angle);
    }
    for(int side=-1;side<=1;side+=2){
        float x=side<0?left:right;
        Vec source=side<0?first:second;
        Vec arriving=graded?mix3(source,target,ease((phase-.69f)/.18f)):source;
        for(int k=0;k<N;k++){
            int g=group[k];
            BOOL moving=g%2 && (k/2%2?1:-1)==side;
            Vec p=points[k];
            float X=p.x*c[g]-p.z*s[g],Z=p.x*s[g]+p.z*c[g];
            float h=x+(moving?(tx-x)*u:0)+r*X;
            float bend=side*1.75f;
            float v=y+r*(p.y+arc*(moving?bend+(g/2-1)*.45f:(g/2-1)*.23f));
            Vec color=mix3(pearl(X,p.y,fabsf(Z)),moving?arriving:source,moving?.89f:.65f);
            float power=grain*r*r/(moving?10100.f:15700.f)*(Z<0?.16f:1.55f)*(.25f+.75f*fabsf(Z));
            for(int j=(int)v;j<=(int)v+1;j++)for(int i=(int)h;i<=(int)h+1;i++)
                if((unsigned)i<W && (unsigned)j<H)add(&pixels[j][i],color,power*(1-fabsf(h-i))*(1-fabsf(v-j)));
        }
    }
}

// After the first exchange each numbered slot uses its two predecessors.
static void drawStep(int n,float phase,BOOL graded,float pan,float labels,BOOL tracking){
    Vec target=tracking?screenPigment(n+1):graded?rowPigment(n+1):derivedPearl;
    float grain=windowed(phase,0,1,.16f);
    const float r=39,tx=224+104*n-pan;
    ballInView(120-pan,316,r,sea,1);
    for(int j=MAX(0,(int)floorf((pan-224-r)/104));j<n;j++){
        float x=224+104*j-pan,a=j<n-2?1:1-grain;
        Vec dye=tracking?screenPigment(j+1):graded?rowPigment(j+1):indexColor(j);
        ballInView(x,316,r,dye,a);
        if(labels>0)pearlCount(j+1,x,316,r,a*labels);
    }
    if(phase>.5f){
        ballInView(tx,316,r,target,1-grain);
        if(labels>0)pearlCount(n+1,tx,316,r,(1-grain)*labels);
    }
    if(grain<=0)return;
    Vec first=tracking?screenPigment(n-1):graded?rowPigment(n-1):indexColor(n-2);
    Vec second=tracking?screenPigment(n):graded?rowPigment(n):indexColor(n-1);
    countBands(tx-208,tx-104,tx,316,r,first,second,target,graded,phase,grain);
}
static void countingRow(float t,BOOL graded){
    if(t<30){countableShot(t);return;}
    if(!graded && t>=49){countableShot(t-7);return;}
    for(int j=0;j<H;j++)for(int i=0;i<W;i++){
        float x=(i-640)/740.f,y=(j-305)/510.f;
        pixels[j][i]=times((Vec){10,34,51},1-.9f*ramp(x*x+y*y,0,1));
    }
    clearOverlay();
    if(t<35.55f){firstCombination(t);paintOverlay();return;}
    const float beats[]={35.55,38.1,40.05,41.75,43.25,44.6,45.85,47.05,48.25};
    int k=0;
    while(k<7 && t>=beats[k+1])k++;
    float f=(t-beats[k])/(beats[k+1]-beats[k]);
    drawStep(k+2,(f-.02f)/.88f,graded,0,1,NO);
    // Name the origin only after the tenth pearl settles.
    pearlCount(0,120,316,39,ease((t-beats[8])/.7f));
    paintOverlay();
}
static void pairCount(float t){ countingRow(t,NO); }
static void gradedRow(float t){ countingRow(t,YES); }

// Track the leading pearls at the same 39 px radius and 104 px pitch.
// The count advances forty times over 28 seconds. Ease the camera into
// and out of the tracking shot while the row stays on the same baseline.
static void followCount(float t){
    for(int j=0;j<H;j++)for(int i=0;i<W;i++){
        float x=(i-640)/740.f,y=(j-305)/510.f;
        pixels[j][i]=times((Vec){10,34,51},1-.9f*ramp(x*x+y*y,0,1));
    }
    clearOverlay();
    float labels=1-ease((t-.35f)/1.15f);
    float elapsed=fminf(28,fmaxf(0,t-2.25f));
    float steps=elapsed*(1+elapsed*3/196);
    float advance=steps+1.5f;
    if(t<2.25f){
        float u=ease((t-.75f)/1.5f);
        advance=(t-.75f)*u;
    }else if(t>29.25f){
        float u=fminf(1,t-29.25f);
        advance=fminf(41.5f,advance+u*u*(1-u)*13/7);
    }
    int done=(int)steps;
    if(t<2.25f){
        for(int j=0;j<=10;j++){
            float x=120+104*(j-advance);
            ballInView(x,316,39,rowPigment(j),1);
            if(labels>0)pearlCount(j,x,316,39,labels);
        }
    }else drawStep(10+done,(steps-done-.02f)/.9f,YES,104*advance,0,YES);
    opacity(windowed(t,1.6f,8.6f,.55f));
    subtitle(@"As the count gets larger, the pearl",1);
    subtitle(@"gets *less and less blue*.",0);
    opacity(windowed(t,8.8f,16.4f,.55f));
    subtitle(@"I can no longer tell it apart from pearl number 1",1);
    subtitle(@"just by looking.",0);
    opacity(windowed(t,16.6f,25.2f,.55f));
    subtitle(@"After a few thousand iterations, even the movie",1);
    subtitle(@"can no longer show a difference in color.",0);
    opacity(windowed(t,25.4f,32.5f,.55f));
    subtitle(@"Yet the amount of blue never quite reaches *zero*.",0);
    paintOverlay();
}
