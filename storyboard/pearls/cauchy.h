#pragma once
#include "sideways.h"
static void greenShell(float x,float y,float r,float lift,int part){
    float cy=y-(part==2?lift:0);
    for(int j=cy-r-2;j<=cy+r+2;j++)for(int i=x-r-1;i<=x+r+1;i++){
        float a=(i-x)/r,b=(j-cy)/r,q=a*a+b*b;
        float edge=fminf(1,.5f+r*(1-sqrtf(q)));
        if(edge<=0)continue;
        float z=sqrtf(fmaxf(0,1-q)),rim=.21f*sqrtf(fmaxf(0,1-a*a));
        Vec c=mix3(pearl(a,b,z),derivedPearl,.648f);
        if(part==0){
            float d=sqrtf(a*a+b*b/(.21f*.21f));
            edge*=fminf(1,.5f+.21f*r*(1-d));
            if(edge<=0)continue;
            c=mix3((Vec){5,55,32},(Vec){24,144,80},.45f+.45f*b/.21f);
            c=mix3(c,(Vec){153,255,192},ease((d-.77f)/.15f));
        }else{
            float dist=(b-rim)*r*(part==1?1:-1);
            edge*=fminf(1,.5f+dist);
            if(edge<=0)continue;
            c=mix3(c,part==1?(Vec){178,255,205}:(Vec){18,104,58},.8f*ease((2-dist)/2)*ease(lift/7));
        }
        pixels[j][i]=mix3(pixels[j][i],c,edge);
    }
}
// Two complementary band sets travel from adjacent facts to their midpoint below.
static void below(float x,float pitch,float y,float bottom,float r,float phase,int a,int b){
    float u=ease((phase-.1f)/.78f),arc=sinf(M_PI*u),grain=windowed(phase,0,1,.16f);
    float c[6],s[6];
    for(int g=0;g<6;g++){
        float angle=(g/2+1)*2*M_PI*u;
        c[g]=cosf(angle);s[g]=sinf(angle);
    }
    if(phase>.5f)goldMark(x,bottom,r,derivedPearl,1-grain);
    for(int side=-1;side<=1;side+=2){
        float sx=x+side*pitch*.5f;
        goldMark(sx,y,r,derivedPearl,1-grain);
        int value=side<0?a:b;
        if(value)pearlCount(value,sx,y,r,1-grain);
        if(grain<=0)continue;
        for(int k=0;k<N;k++){
            int g=group[k];
            BOOL moving=g%2 && (k/2%2?1:-1)==side;
            Vec p=points[k];
            float X=p.x*c[g]-p.z*s[g],Z=p.x*s[g]+p.z*c[g];
            float h=sx+(moving?(x-sx)*u:0)+r*(X+arc*(moving?side*.55f+(g/2-1)*.25f:0));
            float v=y+(moving?(bottom-y)*u:0)+r*(p.y+arc*(g/2-1)*.29f);
            Vec color=mix3(pearl(X,p.y,fabsf(Z)),derivedPearl,moving?.89f:.65f);
            float power=grain*r*r/(moving?10100.f:15700.f)*(Z<0?.16f:1.55f)*(.25f+.75f*fabsf(Z));
            for(int j=(int)v;j<=(int)v+1;j++)for(int i=(int)h;i<=(int)h+1;i++)
                if((unsigned)i<W && (unsigned)j<H)add(&pixels[j][i],color,power*(1-fabsf(h-i))*(1-fabsf(v-j)));
        }
    }
}
// A lid rises, the smaller pearl drops into the open bowl, and the lid reseats.
static void swallow(float x,float y,float r,float f,float px,float py,float pr,int label,int inside,int result){
    float open=windowed(f,.01f,.96f,.28f),lift=2.45f*r*open;
    if(open>0)greenShell(x,y,r,lift,0);
    if(f<.82f){
        goldMark(px,py,pr,derivedPearl,1);
        if(inside)pearlCount(inside,px,py,pr,1-ease((f-.6f)/.1f));
    }
    if(open>0){greenShell(x,y,r,lift,1);greenShell(x,y,r,lift,2);}
    else goldMark(x,y,r,derivedPearl,1);
    if(label)pearlCount(label,x,y,r,1-ease(f/.1f));
    if(result)pearlCount(result,x,y,r,ease((f-.89f)/.1f));
}

// Keep each completed pair in view while the next one starts.
static void foldRow(float t){
    const int pairs=4; const float pitch=140,r=48;
    const float top=274,base=484;
    float left=640-pairs*pitch;
    float makeEnd=10, upperEnd=makeEnd+7,lowerEnd=upperEnd+7;
    float slide=ease((t-lowerEnd)/2.2f);
    float nextPitch=228, nextRadius=80;
    float radius=r+(nextRadius-r)*slide;
    float endY=316;
    float origin=ease((t-makeEnd)/1.6f);
    float zx=left+(640-pairs*nextPitch/2-left)*slide;
    float zy=top+(base-top)*origin+(endY-base)*slide;
    goldMark(zx,zy,radius,sea,1);
    pearlCount(0,zx,zy,radius,1);
    for(int k=0;k<pairs;k++){
        float x=left+(2*k+1.5f)*pitch, ax=x-pitch/2;
        int a=k+1,b=0;
        float stagger=k/(float)(pairs-1);
        if(t<makeEnd){
            float f=(t-.25f-(makeEnd-3.15f)*stagger)/2.65f;
            below(x,pitch,top,base,r,f,a,b);
        }else if(t<upperEnd){
            goldMark(x,base,r,derivedPearl,1);
            float f=(t-makeEnd-.18f-(upperEnd-makeEnd-2.8f)*stagger)/2.48f;
            float cross=ease((f-.21f)/.34f),up=ease((f-.055f)/.24f);
            swallow(ax,top,r,f,ax+pitch*(1-cross),top-1.29f*r*up*(1-ease((f-.56f)/.23f)),r*(1-.29f*up),a,b,a);
        }else if(t<lowerEnd){
            float f=(t-upperEnd-.2f-(lowerEnd-upperEnd-2.9f)*stagger)/2.52f;
            float cross=ease((f-.34f)/.23f),down=ease((f-.08f)/.29f);
            float py=top+(base-1.29f*r-top)*down+1.29f*r*ease((f-.56f)/.23f);
            float px=ax+(x-ax)*cross-.75f*r*sinf(M_PI*down);
            swallow(x,base,r,f,px,py,r*(1-.29f*down),0,a,k+1);
        }else{
            float px=x+(640+(k+1-pairs*.5f)*nextPitch-x)*slide,py=base+(endY-base)*slide;
            goldMark(px,py,radius,derivedPearl,1);
            pearlCount(k+1,px,py,radius,1);
        }
    }
}
// One strip of green travels between neighbors, then retraces its path.
static void passGreen(float time){
    float leg=time<4.25f?time:8.5f-time;
    int i=MIN(3,MAX(0,(int)floorf(leg)));
    float u=ease(leg-i),arc=sinf(M_PI*u);
    for(int j=0;j<5;j++){
        float x=184+228*j;
        float pulse=(j==i?1-u:j==i+1?u:0)*windowed(time,0,8.5f,.6f);
        goldMark(x,316,80,mix3(factColor(j),(Vec){161,255,201},pulse*.62f),1);
        pearlCount(j,x,316,80,1);
    }
    if(arc<.001f)return;
    float c=cosf(u*2*M_PI),s=sinf(u*2*M_PI);
    for(int k=0;k<N;k++){
        if(group[k]!=1)continue;
        Vec p=points[k];
        float X=p.x*c-p.z*s,Z=p.x*s+p.z*c;
        float r=80-33*arc;
        float xx=184+228*(i+u)+r*X, yy=316-110*arc+r*p.y;
        Vec col=mix3(pearl(X,p.y,fabsf(Z)),derivedPearl,.68f);
        for(int y=yy;y<=(int)yy+1;y++)for(int x=xx;x<=(int)xx+1;x++)
            add(&pixels[y][x],col,arc*(Z>0?.52f:.135f)*(1-fabsf(xx-x))*(1-fabsf(yy-y)));
    }
}
static void cauchyShot(float t){
    if(t<.5f){sidewaysShot(18);return;}
    for(int j=0;j<H;j++)for(int i=0;i<W;i++){
        float x=(i-640)/740.f,y=(j-305)/510.f;
        pixels[j][i]=times((Vec){10,34,51},1-.9f*ramp(x*x+y*y,0,1));
    }
    clearOverlay();
    if(t<5){
        float zoom=ease((t-.9f)/3.55f),pitch=58+82*zoom,r=24+24*zoom;
        for(int j=0;j<=20;j++){
            float x=60+20*zoom+pitch*j,y=316-42*zoom;
            ballInView(x,y,r,factColor(j),1);
            if((j==0 || j%2) && x<W+r)pearlCount((j+1)/2,x,y,r,1);
        }
        float old=ease((1.35f-t)/.85f);
        pearlTitle(@"ENCODED",old);
        opacity(old);
        subtitle(@"A numbered list of true rational deductions",1);
        subtitle(@"about facts about the world.",0);
    }else if(t<32)foldRow(t-5);
    else passGreen((t-32.5f)/1.55f);
    float intro=windowed(t,4.1f,28.8f,.7f);
    pearlTitle(@"Cauchy Process",intro);
    opacity(intro);
    subtitle(@"Two rational facts, one different from the other.",0);
    float end=ease((t-31.25f)/.85f);
    pearlTitle(@"RESIDUE",end);
    opacity(end);
    subtitle(@"The green being passed back and forth.",0);
    paintOverlay();
}
