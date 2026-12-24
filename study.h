// The illustrations use the same type, lighting and clock mechanism as the opening.
enum { ivory=0xe3ebfa, amber=0xffd38a, ice=0x86dcff, quiet=0x9aa9bd };
static void clearOverlay(void){
    if(!dial){
        CGColorSpaceRef rgb=CGColorSpaceCreateDeviceRGB();
        dial=CGBitmapContextCreate(NULL,W,H,8,W*4,rgb,(CGBitmapInfo)kCGImageAlphaPremultipliedLast);
        CGColorSpaceRelease(rgb);
        CGContextTranslateCTM(dial,0,H);CGContextScaleCTM(dial,1,-1);
    }
    CGContextClearRect(dial,CGRectMake(0,0,W,H));
    CGContextSetAlpha(dial,1);
}
static void paintOverlay(void){
    unsigned char *data=CGBitmapContextGetData(dial);
    for(int j=0;j<H;j++)for(int i=0;i<W;i++){
        unsigned char *p=data+4*(j*W+i);
        if(!p[3])continue;
        Vec rgb={p[0],p[1],p[2]};
        add(&rgb,pixels[j][i],1-p[3]/255.f);
        pixels[j][i]=rgb;
    }
    CGContextSetAlpha(dial,1);
}
static void opacity(float a){CGContextSetAlpha(dial,fmaxf(0,fminf(1,a)));}
static void words(NSString *s,float x,float y,float size,unsigned color,float a){
    if(a<=0)return;
    opacity(a);note(s,x,y,size,color,true);opacity(1);
}
static float windowed(float t,float start,float end,float ramp){
    return ease((t-start)/ramp)*ease((end-t)/ramp);
}
static void units(float t){
    clearOverlay();
    float show=windowed(t,0,14,1.5f);
    float marks=windowed(t,1,13,.8f);
    int n=2;
    float step=1;
    for(int i=1;i<=3;i++){
        float change=ease((t-1.4f-2.4f*i)/.95f);
        if(change>0){n=2<<i;step=change;}
    }
    float size=158-137*show;
    opacity(marks);

    rod(226,230,1054,230,1.5,quiet);
    for(int i=0;i<2;i++)rod(226+828*i,221,226+828*i,239,2,quiet);
    words(@"One whole",640,184,33,ivory,marks);
    float sub=1-ease((t-11.8f)/.95f);
    for(int i=0;i<=n;i++){
        float strength=(i%2?step:1);
        if(i%(n/2))strength*=sub;
        orbAt(226+828.f*i/n,360,size,strength);
    }
    float length=828.f/n*(2-step);
    opacity(marks*sub);
    rod(226,430,226+length,430,2,amber);
    for(int i=0;i<2;i++)rod(226+length*i,420,226+length*i,440,2,amber);
    words([NSString stringWithFormat:@"1/%d",n],226+length/2,475,30,amber,marks*step*sub);
    words([NSString stringWithFormat:@"%d equal parts",n],640,555,34,ivory,marks*step*sub);
    paintOverlay();
}
// A matched pair first agrees on every sampled side. At a center crossing,
// change to the complementary phase while keeping the period fixed.
static void complement(float t){
    float show=windowed(t,0,16,1.45f);
    float time=9+t;
    float theta=asinf(90.f/213)*cosf(M_PI*time);
    float blend=ease((t-6.5f)/2);
    float other=asinf(90.f/213)*cosf(M_PI*(time+blend));
    float first=640-255*show, second=895;
    float phase=time-floorf(time);
    float pitch=90*120.f/228, release=262+sqrtf(213*213-90*90);
    orbAt(first+213*sinf(theta),262+213*cosf(theta),30,(1-show)*ease((phase-.36f)/.46f));
    regulator(145,time,release,pitch,roundf(first),1,1,theta);
    if(show>.01f)regulator(145,time,release,pitch,roundf(second),1,ease((show-.28f)/.72f),other);
    for(int k=floorf(time);k>=0;k--){
        float y=release+pitch*fallDistance(time-k);
        if(y>H+32)break;
        orbAt(first+(k%2?-90:90),y,30,1-show);
    }
    clearOverlay();
    float agree=windowed(t,1.4,6.8,.65), opposite=windowed(t,8.4,14.7,.7);
    words(@"In phase",640,145,32,ivory,agree);
    words(@"Opposite phase",640,145,29,ivory,opposite);
    for(int row=0;row<2;row++){
        float x=row?second:first;
        unsigned color=row?ice:amber;
        int n=floorf(t);
        for(int i=0;i<4;i++){
            int k=n-3+i;
            if(k<1)continue;
            float a=windowed(t,1,14.9,.7)*(i==3?1:.30f+.15f*i);
            if(k==7||k==8)a=0;
            bool right=(k%2)^(row==1&&k>=9);
            words(right?@"R":@"L",x+(i-1.5f)*52,580,32,color,a);
        }
    }
    words(@"Same side",640,580,25,ivory,agree);
    words(@"Different sides",640,580,25,ivory,opposite);
    paintOverlay();
}
// Tick zero is chosen so both instruments begin their record on the right.
static int sideAt(int stream,int k){
    return stream?(slowAngle(k)>0?1:-1):(k%2?-1:1);
}
static void observation(float t){
    if(t<1){clockShot(62+t);return;}
    float now=31.5f+t-1;
    float pitch=90*120.f/228,release=262+sqrtf(213*213-90*90);
    float mask=ease((t-1)/2.4f), pan=ease((t-3.5f)/2.5f);
    float chart=ease((t-33)/3);
    float gate=release+pitch*fallDistance(1.5f)-135*pan;
    if(mask<1){
        float theta=asinf(90.f/213)*cosf(M_PI*now);
        float a=slowAngle(now),phase=now-floorf(now);
        for(int j=0;j<2;j++){
            float angle=j?a:theta;
            int x=j?1030:640;
            orbAt(x+213*sinf(angle),262+213*cosf(angle),21,ease((phase-.36f)/.46f));
            regulator(145,j?now/2:now,release,pitch,x,j,1,angle);
        }
        for(int j=0;j<H;j++){
            float fade=1-ease((mask*565-j)/45);
            for(int i=0;i<W;i++){
                Vec *p=&pixels[j][i];
                p->x*=fade;p->y*=fade;p->z*=fade;
            }
        }
    }
    clearOverlay();
    float visible=1-ease((t-32.7f)/1.3f);
    float memory=ease((t-20)/2);
    float active=windowed(t,7,34,1.1f);
    float banner=windowed(t,4.1f,18.8f,1);
    words(@"How fast is the clock?",640,87,43,ivory,banner);
    words(@"Remember which side.",640,87,40,ivory,windowed(t,20,34,1));
    // For a crossing at film-local second t, release index = (31.5 + t - 1) - 1.5.
    // The two measurement windows start twelve releases apart, at the same phase.
    float start=t<21?11:23;
    float elapsed=t-start;
    int count=fmaxf(0,fminf(8,1+floorf(elapsed)));
    float recording=active*(1-windowed(t,19,22,1));
    for(int j=0;j<2;j++){
        float cx=j?1030-110*pan:640-280*pan;
        unsigned color=j?ice:amber;
        if(visible>0)for(int k=floorf(now);k>=0;k--){
            float y=release+pitch*fallDistance(now-k)-135*pan;
            if(y>H+24)break;
            orbAt(cx+90*sideAt(j,k),y,21,visible*(1-mask+mask*ease((y+135*pan-498)/44)));
        }
        // For age 1.5 the rendered center is exactly on the sensing line.
        float hit=elapsed>=0 && elapsed<8?1-ease((elapsed-floorf(elapsed))/.45f):0;
        opacity(active);
        rod(cx-176,gate,cx+176,gate,1+hit*3,color);
        for(int s=-1;s<=1;s+=2)disk(cx+s*176,gate,3+hit*2,color);
        if(hit>0)ring(cx+90*sideAt(j,30+(int)t-1),gate,24+12*(1-hit),2,color);
        words([NSString stringWithFormat:@"%d",count],cx,195,70,color,recording);
        words(@"arrivals",cx,255,23,quiet,recording);
        float x[8],y[8];
        for(int i=0;i<8;i++){
            float fade=elapsed>=i?1:0;
            int k=(int)start+29+i;
            int side=sideAt(j,k);
            x[i]=cx+(i-3.5f)*(47+16*chart);
            y[i]=313+chart*(47-85*side);
            if(chart<1){
                opacity(recording*(1-chart)*.4f);
                ring(x[i],313,16,1.1,color);
            }
            if(fade>0){
                opacity(fade*recording*(1-memory));
                disk(x[i],313,8,color);
                words(side==1?@"R":@"L",x[i],313,22,color,fade*memory*(1-chart)*recording);
                opacity(fade*chart);
                disk(x[i],y[i],7,color);
            }
        }
        float draw=fmaxf(0,(t-36)*2);
        float fill=ease((t-40)/3.2f);
        for(int i=0;i<7;i++){
            float u=ease(draw-i);
            if(u<=0)continue;
            float right=x[i]+63*u,edge=y[i]+u*(y[i+1]-y[i]);
            opacity(.19f*fill);
            ink(color);
            CGContextBeginPath(dial);CGContextMoveToPoint(dial,x[i],y[i]);
            CGContextAddLineToPoint(dial,right,edge);CGContextAddLineToPoint(dial,right,510);
            CGContextAddLineToPoint(dial,x[i],510);CGContextClosePath(dial);CGContextFillPath(dial);
            opacity(.58f*fill);
            rod(x[i],y[i],x[i],510,1,color);
            if(i==6)rod(right,edge,right,510,1,color);
            opacity(1);rod(x[i],y[i],right,edge,2.5f,color);
        }
        opacity(chart*.6);
        rod(x[0],510,x[7],510,1.2,quiet);
        words(@"R",x[0]-32,275,24,quiet,chart);
        words(@"L",x[0]-32,445,24,quiet,chart);
        words(@"Δt",x[0]+31.5f,540,23,color,fill);
        words(j?@"3 changes of side":@"7 changes of side",cx,610,28,color,ease((t-43)/1.4f));
    }
    words(@"Eight arrivals each.",640,94,40,ivory,windowed(t,33.8f,41,1));
    words(@"What did we count?",640,94,42,ivory,ease((t-41)/1.4f));
    paintOverlay();
}
