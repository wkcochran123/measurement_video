#pragma once
#include "resume-count.h"

// Use the original pearl's lighting on a transparent shell. Draw the
// transmitted light behind the pair, then the reflections over it.
static void sampleSurface(float x,float y,float r,float alpha,BOOL front){
    if(alpha<=0)return;
    for(int j=y-r-1;j<=y+r+1;j++)for(int i=x-r-1;i<=x+r+1;i++){
        float a=(i-x)/r,b=(j-y)/r,q=a*a+b*b;
        float cover=fminf(1,.5f+r*(1-sqrtf(q)));
        if(cover<=0)continue;
        float z=sqrtf(fmaxf(0,1-q)),edge=powf(1-z,2);
        Vec nacre=pearl(a,b,z);
        Vec *pixel=&pixels[j][i];
        if(!front){
            *pixel=mix3(*pixel,nacre,alpha*cover*(.11f+.23f*edge));
        }else{
            float glint=powf(fmaxf(0,-.34f*a-.72f*b+.60f*z),85);
            float lip=expf(-powf((z-.2f)*22,2));
            Vec film=mix3(*pixel,nacre,.018f+.4f*edge);
            add(&film,(Vec){128,146,166},edge+.4f*lip);
            add(&film,(Vec){76,80,90},glint);
            *pixel=mix3(*pixel,film,alpha*cover);
        }
    }
}

// A sentence becomes the subject of the next sentence.
static void sampleSentence(int index,NSString *text,float baseline,float alpha){
    if(alpha<=0)return;
    words([NSString stringWithFormat:@"%d",index],148,baseline-11,31,amber,alpha);
    opacity(alpha);
    cardLine(text,baseline,35);
}

static void sampleBackground(void){
    for(int j=0;j<H;j++)for(int i=0;i<W;i++){
        float x=(i-640)/740.f,y=(j-305)/510.f;
        pixels[j][i]=times((Vec){10,34,51},1-.9f*ramp(x*x+y*y,0,1));
    }
}
static void nestedPearls(float slot,float pan,float labels,float shell,BOOL rewind){
    float pitch=104/(1+.18f*slot);
    float origin=120-pan+360*slot/9;
    float y=316+36*ease((slot-1)/5);
    float cx[10],radius[10],alpha[10];
    for(int k=0;k<10;k++){
        float grow=fminf(1,fmaxf(0,slot-k+1));
        float width=k? k-1+grow:0;
        cx[k]=origin+pitch*(.5f+.39f*width);
        radius[k]=pitch*(.98f+.61f*width);
        alpha[k]=shell*ease(grow*3)*(1-.63f*ease((slot-k)/2));
    }
    // Composite outer backs first and outer reflections last.
    for(int k=9;k>=0;k--)sampleSurface(cx[k],y,radius[k],alpha[k],NO);
    for(int j=0;j<=10;j++){
        float captured=ease(slot-j+2);
        if(rewind && !captured)continue;
        float x=120+104*j-pan;
        x+=(origin+j*pitch-x)*captured;
        float py=316+(y-316)*captured;
        float r=39+(.375f*pitch-39)*captured;
        float visibility=rewind?captured:1;
        if(rewind){
            x=origin+fminf(j,slot+1)*pitch;
            py=y;
            r=.375f*pitch*captured;
        }
        ballInView(x,py,r,rowPigment(j),visibility);
        pearlCount(j,x,py,r,labels*visibility);
    }
    for(int k=0;k<10;k++)sampleSurface(cx[k],y,radius[k],alpha[k],YES);
}

static void samplePairs(float t){
    clearOverlay();
    if(t<15){
        trackSteps(t,0,0,YES);
        return;
    }
    sampleBackground();
    float pan=156*(1-ease((t-15)/1.5f));
    float labels=ease((t-16.85f)/1.2f);
    float shell=ease((t-19)/1.25f);
    // ObservationProcess.iterate keeps the whole previous sample. In units
    // of pitch, each shell extends .22 to the left and one slot to the right.
    const float start[]={26,33.5f,36,38,39.8f,41.5f,43,44.4f,45.7f};
    float slot=0;
    for(int i=0;i<9;i++)slot+=ease((t-start[i])/(i<2?1.36f:1.14f));
    nestedPearls(slot,pan,labels,shell,NO);
    pearlTitle(@"Sample",ease((t-18.55f)/.75f));
    sampleSentence(0,@"*x*",576-65*ease(slot),windowed(t,20.2f,33.45f,.48f));
    sampleSentence(1,@"The sentence “*x*” exists.",641-65*ease(slot),
                   windowed(t,21.5f,33.45f,.48f));
    sampleSentence(2,@"The sentence ‘The sentence “*x*” exists’ exists.",641,
                   windowed(t,27.45f,33.45f,.48f));
    paintOverlay();
}
