#pragma once
#include "encoded.h"

// The number always belongs to the left position. Only the moving bands
// cross the gap. Neither the row nor the caption moves.
static void sidewaysPair(int n,float f,BOOL toRight){
    const float left=118+116*(n-1),right=left+58,r=24;
    float src=toRight?left:right,dst=toRight?right:left;
    float u=ease((f-.10f)/.78f),arc=sinf(M_PI*u);
    float grain=windowed(f,0,1,.17f);
    float arrival=ease((f-.59f)/.32f);
    Vec numbered=toRight?mix3(derivedPearl,honey,ease((f-.54f)/.38f)):mix3(honey,derivedPearl,arrival);
    goldMark(left,316,r,numbered,1-grain*(toRight?1:arrival));
    goldMark(right,316,r,derivedPearl,1-grain*(toRight?arrival:1));
    if(grain>0){
        float cx[6],cy[6],c[6],s[6];
        for(int g=0;g<6;g++){
            float angle=(g%2?1:-1)*u*(2.5f+g/2*1.25f);
            c[g]=cosf(angle); s[g]=sinf(angle);
            cx[g]=src+(g%2?u*(dst-src):0);
            cy[g]=316+r*arc*(g/2-1)*(g%2?1.22f:.42f);
        }
        for(int k=0;k<N;k++){
            int g=group[k];Vec p=points[k];
            float a=p.x*c[g]-p.z*s[g],z=p.x*s[g]+p.z*c[g];
            float xx=cx[g]+r*a,yy=cy[g]+r*p.y;
            Vec dye=toRight && !(g%2)?numbered:derivedPearl;
            Vec col=mix3(pearl(a,p.y,fabsf(z)),dye,.78f);
            float power=grain*r*r/13800.f*(z<0?.16f:1.55f)*(.25f+.75f*fabsf(z));
            for(int j=yy;j<=(int)yy+1;j++)for(int i=xx;i<=(int)xx+1;i++)
                add(&pixels[j][i],col,power*(1-fabsf(xx-i))*(1-fabsf(yy-j)));
        }
    }
    pearlCount(n,left,316,r,1);
}
static void sidewaysShot(float t){
    for(int j=0;j<H;j++)for(int i=0;i<W;i++){
        float x=(i-640)/740.f,y=(j-305)/510.f;
        pixels[j][i]=times((Vec){10,34,51},1-.9f*ramp(x*x+y*y,0,1));
    }
    clearOverlay();
    goldMark(60,316,24,sea,1);
    pearlCount(0,60,316,24,1);
    BOOL right=t>=6.7f && t<12.4f;
    float start=t<6.7f?1: right?6.7f:12.4f;
    for(int n=1;n<=10;n++)
        sidewaysPair(n,(t-start-.285f*(right?n-1:10-n))/1.92f,right);
    pearlTitle(@"ENCODED",1);
    subtitle(@"A numbered list of true rational deductions",1);
    subtitle(@"about facts about the world.",0);
    paintOverlay();
}
