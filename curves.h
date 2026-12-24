#import <CoreText/CoreText.h>

// A grayscale type mask keeps text independent of the scene lighting.
static void caption(CFStringRef title,int y,float opacity){
    if(opacity<=0)return;
    enum {width=360,height=64};
    unsigned char mask[width*height]={0};
    CGColorSpaceRef gray=CGColorSpaceCreateDeviceGray();
    CGContextRef ctx=CGBitmapContextCreate(mask,width,height,8,width,gray,(CGBitmapInfo)kCGImageAlphaNone);
    CTFontRef font=CTFontCreateWithName(CFSTR("HelveticaNeue-Light"),CFEqual(title,CFSTR("What if?"))?54:34,NULL);
    NSDictionary *style=@{(__bridge id)kCTFontAttributeName:(__bridge id)font,
                          (__bridge id)kCTKernAttributeName:@2,
                          (__bridge id)kCTForegroundColorFromContextAttributeName:@YES};
    NSAttributedString *string=[[NSAttributedString alloc] initWithString:(__bridge NSString*)title attributes:style];
    CTLineRef line=CTLineCreateWithAttributedString((__bridge CFAttributedStringRef)string);
    CGRect bounds=CTLineGetBoundsWithOptions(line,kCTLineBoundsUseGlyphPathBounds);
    CGContextSetGrayFillColor(ctx,1,1);
    CGContextSetTextPosition(ctx,width*.5-CGRectGetMidX(bounds),height*.5-CGRectGetMidY(bounds));
    CTLineDraw(line,ctx);
    for(int j=0;j<height;j++)for(int i=0;i<width;i++)
        add(&pixels[y+j-height/2][W/2-width/2+i],(Vec){215,224,239},opacity*mask[j*width+i]/255);
    CFRelease(line);
    CFRelease(font);
    CGContextRelease(ctx);
    CGColorSpaceRelease(gray);
}

// Chebyshev polynomials keep the extrema in frame at each degree.
static float profile(float x,int degree){
    if(!degree)return 0;
    float a=1,b=x;
    for(int i=2;i<=degree;i++){
        float next=2*x*b-a;
        a=b;b=next;
    }
    return 164*b;
}
static float heightAt(float x,int a,int b,float mix){
    x=.975f*(2*x/(W-1)-1);
    return H/2-((1-mix)*profile(x,a)+mix*profile(x,b));
}
static void curve(int a,int b,float mix,float opacity){
    if(opacity<=0)return;
    for(int i=0;i<W;i++){
        float y=heightAt(i,a,b,mix);
        float slope=(heightAt(i+1,a,b,mix)-heightAt(i-1,a,b,mix))*.5f;
        float scale=1+slope*slope;
        int reach=ceilf(3*sqrtf(scale));
        for(int j=(int)y-reach;j<=y+reach;j++)
            add(&pixels[j][i],(Vec){207,217,237},opacity*expf(-.54f*(j-y)*(j-y)/scale));
    }
}
static void bending(float t){
    const int degrees[]={0,2,3,4,5,4,3,2,0};
    float beat=fmaxf(0,t-1.5f)/2;
    int i=fminf(7,floorf(beat));
    curve(degrees[i],degrees[i+1],ease((beat-i)/.81f),1);
    float alpha=ease(t/1.4f)*(1-ease((t-17.5f)/1.5f));
    caption(CFSTR("Top"),90,alpha);
    caption(CFSTR("Bottom"),630,alpha);
}

static float rowY(int index,float gap){
    return H/2+(index%2?gap:-gap);
}
static void thirds(float t){
    // First duplicate a single orb. Each subsequent pair contributes
    // a complementary half of the next surface, alternating sides.
    float zoom=ease((t-9)/11);
    float gap=228-108*zoom, pitch=120*gap/228, r=76*gap/228;
    curve(0,0,0,1-ease((t-10)/5));
    float count=fminf(2,fmaxf(0,(t-2)/3.5f));
    float elapsed=fminf(11,fmaxf(0,t-9));
    if(elapsed>9){
        float v=(elapsed-9)/2;
        elapsed=9+2*v*(1+v-v*v);
    }
    count+=elapsed/3.5f+(19-11/3.5f)*powf(elapsed/11,2.5f);
    int last=(int)floorf(count);
    float phase=count-last;
    float start=W/2-count*pitch*.5f;
    float grain=ease(phase/.22f)*(1-ease((phase-.74f)/.22f));
    for(int i=0;i<=last;i++){
        float opacity=ease(t/1.55f)*(i>=last-1?1-.48f*grain:1);
        orbAt(start+i*pitch,rowY(i,gap),r,opacity);
    }
    float dest=start+(last+1)*pitch, y=rowY(last+1,gap);
    if(grain>0){
        float u=ease((phase-.13f)/.72f);
        for(int side=-1;side<=1;side+=2){
            int source=last-(side<0 && last>0);
            flight(side,start+source*pitch,dest,r,u,grain,rowY(source,gap),y,last==0?.44f:(last%2?-.38f:.38f));
        }
    }
    if(phase>.74f)orbAt(dest,y,r,1-grain);
    float text=ease((t-20)/1.5f);
    caption(CFSTR("Top"),120,text);
    caption(CFSTR("Bracket"),360,text);
    caption(CFSTR("Bottom"),600,text);
}
