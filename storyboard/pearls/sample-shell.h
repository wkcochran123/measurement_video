#pragma once
#include "cauchy.h"

// Back and front faces of a thin shell. The edge has a longer path through
// the material, so the silhouette stays visible even at high transparency.
static void glassFace(float cx,float cy,float r,float clear,BOOL front,int layer){
    BOOL gold=layer>=4,green=layer==0;
    for(int j=cy-r-1;j<=cy+r+1;j++)for(int i=cx-r-1;i<=cx+r+1;i++){
        float x=(i-cx)/r,y=(j-cy)/r,q=x*x+y*y;
        float cover=fminf(1,.5f+r*(1-sqrtf(q)));
        if(cover<=0)continue;
        float z=sqrtf(fmaxf(0,1-q));
        float edge=powf(1-z,2.6f);
        float light=fmaxf(0,-.48f*x-.78f*y+.39f*z);
        float spec=powf(fmaxf(0,-.34f*x-.52f*y+.783f*z),85);
        float bounce=powf(fmaxf(0,.57f*x+.77f*y+.285f*z),54);
        float lip=expf(-powf((z-.196f)*23,2));
        Vec col=pixels[j][i];
        if(!front){
            Vec back=mix3((Vec){4,22,53},(Vec){32,155,211},.16f+.55f*(1-z)+.24f*y);
            if(green)back=mix3((Vec){4,38,28},(Vec){38,179,113},.16f+.55f*(1-z)+.24f*y);
            if(gold)back=mix3((Vec){49,22,9},(Vec){209,127,31},.18f+.5f*(1-z)+.18f*y);
            add(&back,(Vec){64,102,126},bounce);
            pixels[j][i]=mix3(col,back,cover*clear*.78f);
        }else{
            Vec opaque=mix3(pearl(x,y,z),gold?honey:green?derivedPearl:sea,.648f);
            Vec tint=mix3((Vec){11,65,114},(Vec){99,199,243},light);
            if(green)tint=mix3((Vec){12,95,54},(Vec){100,232,160},light);
            if(gold)tint=mix3((Vec){133,60,8},(Vec){255,184,80},light);
            Vec glass=mix3(col,tint,.024f+.27f*(1-z)*(1-z));
            add(&glass,gold?(Vec){238,169,85}:green?(Vec){116,225,165}:(Vec){126,183,207},edge);
            add(&glass,(Vec){55,65,72},spec);
            add(&glass,gold?(Vec){96,66,24}:green?(Vec){32,96,54}:(Vec){32,78,91},lip*(.24f+.7f*light));
            add(&glass,(Vec){5,26,36},bounce);
            pixels[j][i]=mix3(col,mix3(opaque,glass,clear),cover);
        }
    }
}
static void italicIndex(float x,float y,float size,float a){
    if(a<=0)return;
    CTFontRef font=CTFontCreateWithName(CFSTR("Georgia-Italic"),size,NULL);
    NSAttributedString *str=[[NSAttributedString alloc] initWithString:@"i" attributes:@{
        (__bridge id)kCTFontAttributeName:(__bridge id)font,
        (__bridge id)kCTForegroundColorFromContextAttributeName:@YES}];
    CTLineRef line=CTLineCreateWithAttributedString((__bridge CFAttributedStringRef)str);
    CGRect b=CTLineGetBoundsWithOptions(line,kCTLineBoundsUseGlyphPathBounds);
    CGContextSaveGState(dial);opacity(a);ink(0x142b3c);
    CGContextTranslateCTM(dial,x,y);CGContextScaleCTM(dial,1,-1);
    CGContextSetTextMatrix(dial,CGAffineTransformIdentity);
    CGContextSetTextPosition(dial,-CGRectGetMidX(b),-CGRectGetMidY(b));
    CTLineDraw(line,dial);CGContextRestoreGState(dial);
    CFRelease(line);CFRelease(font);
}
static void inductives(float time){
    // Pause with both Limits opaque, and again before the Sample closes.
    float t=time-fminf(3,fmaxf(0,time-8.2f))-fminf(3,fmaxf(0,time-36.6f));
    float zoom=windowed(t,3,37.7f,3.25f);
    float r=80+146*zoom,y=316+17*zoom,spacing=r*(2.85f+1.1f*zoom);
    for(int j=0;j<H;j++)for(int i=0;i<W;i++){
        float a=(i-640)/740.f,b=(j-305)/510.f;
        pixels[j][i]=times((Vec){10,34,51},1-.9f*ramp(a*a+b*b,0,1));
    }
    clearOverlay();
    for(int k=0;k<5;k++)if(k!=2){
        float x=640+(k-2)*spacing;
        if(x+r<0||x-r>=W)continue;
        ballInView(x,y,r,factColor(k),1);
        pearlCount(k,x,y,r,1);
    }
    const float begin[]={6.4,9.2,12,14.8,20.65,23.55};
    NSArray *names=@[@"Sample",@"Limit",@"Sequence",@"Rational",@"Natural",@"Number",@"FACT"];
    float reveal[7]={0},cx[7],cy[7],rad[7];
    // Sample contains two Limits. Only the left one opens.
    for(int k=0;k<7;k++){
        cx[k]=k?640-.468f*r:640;
        cy[k]=y;
        rad[k]=k?r*(.422f-.064f*(k-1)):r;
        if(k<6)reveal[k]=ease((t-begin[k])/1.35f)*ease((34.35f-k*.75f-t)/.75f);
    }
    float right=640+.468f*r;
    if(reveal[0]>0){
        for(int k=0;k<6;k++)if(reveal[k]>0)glassFace(cx[k],cy[k],rad[k],reveal[k],NO,k);
        goldMark(right,y,rad[1],honey,1);
    }
    for(int k=6;k>=0;k--)if(!k||reveal[k-1]>0)glassFace(cx[k],cy[k],rad[k],reveal[k],YES,k);
    pearlCount(2,640,y,r,1-ease(reveal[0]*2.3f));
    pearlCount(2,right,y,rad[1],ease((reveal[0]-.35f)/.65f));
    italicIndex(cx[4],cy[4],rad[4]*1.23f,windowed(t,16.3f,21.05f,.75f));
    float old=1-ease(t/.75f);
    pearlTitle(@"RESIDUE",old);
    opacity(old);subtitle(@"The green being passed back and forth.",0);opacity(1);
    for(int k=0;k<7;k++){
        float start=k?begin[k-1]+.5f:.82f,end=k<6?begin[k]+.43f:26.9f;
        pearlTitle(names[k],windowed(t,start,end,.48f));
    }
    // Recap from the innermost fact out as each shell closes.
    float centers[]={173,309,461,622,803,992,1138};
    for(int j=0;j<7;j++){
        float a=windowed(t,27+.14f*j,35.3f,.52f);
        float active=windowed(t,29.05f+.75f*j,30.3f+.75f*j,.32f);
        words(names[6-j],centers[j],646,28,ivory,a*(1-active));
        words(names[6-j],centers[j],646,28,amber,a*active);
        if(j)words(@"·",.5f*(centers[j-1]+centers[j]),646,25,quiet,a);
    }
    paintOverlay();
}
