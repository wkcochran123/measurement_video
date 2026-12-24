// A brass regulator. Drawing coordinates run down the frame, like the orb renderer.
static CGContextRef dial;
static void ink(unsigned color){
    CGFloat r=(color>>16)/255.,g=((color>>8)&255)/255.,b=(color&255)/255.;
    CGContextSetRGBFillColor(dial,r,g,b,1);
    CGContextSetRGBStrokeColor(dial,r,g,b,1);
}
static CGRect circle(float x,float y,float r){return CGRectMake(x-r,y-r,2*r,2*r);}
static void disk(float x,float y,float r,unsigned color){
    ink(color);CGContextFillEllipseInRect(dial,circle(x,y,r));
}
static void ring(float x,float y,float r,float w,unsigned color){
    ink(color);CGContextSetLineWidth(dial,w);CGContextStrokeEllipseInRect(dial,circle(x,y,r));
}
static void rod(float x,float y,float X,float Y,float w,unsigned color){
    ink(color);CGContextSetLineWidth(dial,w);
    CGContextMoveToPoint(dial,x,y);CGContextAddLineToPoint(dial,X,Y);CGContextStrokePath(dial);
}
static void brass(float x,float y,float r){
    CGContextSaveGState(dial);
    CGContextAddEllipseInRect(dial,circle(x,y,r));CGContextClip(dial);
    CGFloat colors[]={.48,.27,.09,1, 1,.91,.67,1, .74,.49,.22,1, .35,.19,.08,1, .94,.76,.45,1, .48,.27,.09,1};
    CGColorSpaceRef rgb=CGColorSpaceCreateDeviceRGB();
    CGGradientRef grad=CGGradientCreateWithColorComponents(rgb,colors,NULL,6);
    CGContextDrawLinearGradient(dial,grad,CGPointMake(x-r*.8,y-r*.6),CGPointMake(x+r*.8,y+r*.6),0);
    CGGradientRelease(grad);CGColorSpaceRelease(rgb);CGContextRestoreGState(dial);
    ring(x,y,r,.9,0xffdea1);
}
static void numeral(int n,float x,float y){
    CTFontRef font=CTFontCreateWithName(CFSTR("Baskerville"),19,NULL);
    NSDictionary *attrs=@{(__bridge id)kCTFontAttributeName:(__bridge id)font,
        (__bridge id)kCTForegroundColorFromContextAttributeName:@YES};
    NSAttributedString *s=[[NSAttributedString alloc] initWithString:[NSString stringWithFormat:@"%d",n] attributes:attrs];
    CTLineRef l=CTLineCreateWithAttributedString((__bridge CFAttributedStringRef)s);
    CGRect b=CTLineGetBoundsWithOptions(l,kCTLineBoundsUseGlyphPathBounds);
    CGContextSaveGState(dial);ink(0xffebbf);
    CGContextTranslateCTM(dial,x,y);CGContextScaleCTM(dial,1,-1);
    CGContextSetTextMatrix(dial,CGAffineTransformIdentity);
    CGContextSetTextPosition(dial,-CGRectGetMidX(b),-CGRectGetMidY(b));
    CTLineDraw(l,dial);
    CGContextRestoreGState(dial);CFRelease(l);CFRelease(font);
}
static void distanceScale(float origin,float unit,float time){
    if(time<=0)return;
    CGContextSaveGState(dial);
    CGContextSetAlpha(dial,ease(time/1.45f));
    float x=W/2-235;
    rod(x,origin,x,H,1.5,0xc2a778);
    for(int i=0;origin+i*unit/10<H;i++){
        float y=origin+i*unit/10;
        int major=i%10==0;
        rod(x,y,x+(major?42:i%5==0?27:13),y,major?2:1,major?0xffdeaa:0xb79c75);
        if(major)numeral(i/10,x-24,y);
    }
    CTFontRef font=CTFontCreateWithName(CFSTR("HelveticaNeue-Light"),34,NULL);
    NSDictionary *attrs=@{(__bridge id)kCTFontAttributeName:(__bridge id)font,
        (__bridge id)kCTKernAttributeName:@2,
        (__bridge id)kCTForegroundColorFromContextAttributeName:@YES};
    NSAttributedString *s=[[NSAttributedString alloc] initWithString:@"Distance" attributes:attrs];
    CTLineRef title=CTLineCreateWithAttributedString((__bridge CFAttributedStringRef)s);
    ink(0xd7e0ef);
    CGContextTranslateCTM(dial,x-17,origin-43);
    CGContextScaleCTM(dial,1,-1);
    CGContextSetTextMatrix(dial,CGAffineTransformIdentity);
    CGContextSetTextPosition(dial,-CTLineGetTypographicBounds(title,NULL,NULL,NULL)/2,0);
    CTLineDraw(title,dial);
    CFRelease(title);CFRelease(font);
    CGContextRestoreGState(dial);
}
static void regulator(float cy,float time,float releaseY,float pitch,int cx,int paired,float opacity){
    static unsigned char rgba[H][W][4];
    if(!dial){
        CGColorSpaceRef rgb=CGColorSpaceCreateDeviceRGB();
        dial=CGBitmapContextCreate(rgba,W,H,8,W*4,rgb,(CGBitmapInfo)kCGImageAlphaPremultipliedLast);
        CGColorSpaceRelease(rgb);
        CGContextTranslateCTM(dial,0,H);CGContextScaleCTM(dial,1,-1);
    }
    CGContextClearRect(dial,CGRectMake(0,0,W,H));
    CGContextSaveGState(dial);CGContextTranslateCTM(dial,cx,cy);
    float theta=asinf(90.f/213)*cosf(M_PI*time);
    float x=213*sinf(theta),y=117+213*cosf(theta);
    // Pivot, polished suspension and the socket that carries the next pearl.
    brass(0,117,19);
    rod(0,117,x,y,10,0x76502a);rod(-1,117,x-1,y,5,0xf1cb83);
    rod(-2,117,x-2,y,1,0xffefd1);
    brass(0,118,8);
    if(paired){
        rod(x-39,y,x+39,y,12,0xc59148);
        brass(x,y,8);
    }
    for(int i=-paired;i<=paired;i+=2){
        float socket=x+i*39;
        brass(socket,y,40);disk(socket,y,34,0x100f11);ring(socket,y,32,1,0xf7dca4);
        CGContextSaveGState(dial);CGContextSetBlendMode(dial,kCGBlendModeClear);
        CGContextFillEllipseInRect(dial,circle(socket,y,31));CGContextRestoreGState(dial);
    }
    brass(0,0,116);ring(0,0,112,1.6,0x69411c);
    disk(0,0,105,0x101822);ring(0,0,104,1,0xffe1a2);
    ring(0,0,87,.7,0x967445);ring(0,0,58,.7,0x967445);
    ring(0,0,55,.5,0x634e33);
    for(int i=0;i<60;i++){
        float a=M_PI*i/30,dx=sinf(a),dy=-cosf(a),r=i%5?95:89;
        rod(r*dx,r*dy,100*dx,100*dy,i%5?1:2.6,0xf1d69f);
        if(i%5==0)numeral(i?i/5:12,73*dx,73*dy);
    }
    float minutes=10+time/60;
    float angles[]={M_PI*(10+minutes/60)/6,M_PI*minutes/30,M_PI*time/30};
    for(int i=0;i<3;i++){
        float dx=sinf(angles[i]),dy=-cosf(angles[i]),r=i==0?49:i==1?81:95;
        rod(-dx*15,-dy*15,dx*r,dy*r,i==0?6:i==1?3.5:1.5,i==2?0xec8755:0xffdfa0);
    }
    brass(0,0,7);disk(0,0,2.5,0x26190e);
    CGContextRestoreGState(dial);
    if(!paired)distanceScale(releaseY,2*pitch,time-9);
    for(int j=0;j<H;j++)for(int i=cx-(!paired && time>9?370:175);i<cx+175;i++){
        unsigned char *p=rgba[j][i];
        if(!p[3])continue;
        Vec pixel={opacity*p[0],opacity*p[1],opacity*p[2]};
        add(&pixel,pixels[j][i],1-opacity*p[3]/255.f);
        pixels[j][i]=pixel;
    }
}

static float fallDistance(float age){
    return age<.44f?1.99f*powf(age/.44f,2):age+1.55f;
}

static void slowClock(float time,float cy,float releaseY,float pitch){
    const int cx=1030;
    float opacity=ease((time-15)/1.45f);
    float ticks=time/2, phase=ticks-floorf(ticks);
    float angle=asinf(90.f/213)*cosf(M_PI*ticks);
    for(int side=-1;side<=1;side+=2)
        orbAt(cx+213*sinf(angle)+39*side,cy+117+213*cosf(angle),30,
              opacity*ease((phase-.36f)/.46f));
    regulator(cy,ticks,releaseY,pitch,cx,1,opacity);
    // The clock is slower, but released pearls follow the same fall in real seconds.
    for(int k=(int)floorf(ticks);k>=0;k--){
        float age=time-2*k;
        float y=releaseY+pitch*fallDistance(age);
        if(y>H+32)break;
        for(int side=-1;side<=1;side+=2)
            orbAt(cx+(k%2?-90:90)+39*side,y,30,opacity);
    }
}

static void clockShot(float t){
    if(t<3){reveal(1.85f*(1-t/3));return;}
    if(t<7){
        // Reverse the widening of the rails, then retreat from the gap.
        float u=fmaxf(0,t-3.55f)/3.45f;
        float mag=expf(logf(102)*(1-ease(u)));
        float widen=1-ease((t-3)/.55f);
        for(int i=0;i<W;i++){
            float d=fabsf(i-W/2+.5f)/mag;
            float a=ease((d-4)/1.5f)*ease((6.65f+10*widen-d)/1.35f);
            if(a>0)for(int j=0;j<H;j++)add(&pixels[j][i],(Vec){207,217,237},a);
        }
        return;
    }
    float gap=5*expf(logf(18)*ease((t-7)/7));
    float scale=gap/90, pitch=gap*120/228, radius=gap/3;
    float lines=ease((24-2*pitch)/16);
    if(lines>0){
        for(int i=0;i<W;i++){
            float d=fabsf(i-W/2+.5f)-gap;
            float a=lines*ease((d+1)/1.5f)*ease((1.65f-d)/1.35f);
            if(a>0)for(int j=0;j<H;j++)add(&pixels[j][i],(Vec){207,217,237},a);
        }
    }
    if(lines>=1)return;
    float cy=-1015+1160*ease((t-14)/8);
    float time=t-22, phase=time-floorf(time);
    float releaseY=cy+117+sqrtf(213*213-90*90);
    if(cy>-390){
        float theta=asinf(90.f/213)*cosf(M_PI*time);
        float y=cy+117+213*cosf(theta);
        orbAt(W/2+213*sinf(theta),y,30,ease((phase-.36f)/.46f));
        regulator(cy,time,releaseY,pitch,W/2,0,1);
    }
    // Each half swing releases one pearl. Match the velocity of the column
    // after a short free fall and catch at its head.
    // During the pullback both columns extend beyond the frame.
    int first=(int)floorf(time);
    if(t<14)first+=ceilf((H/2+radius)/pitch)+2;
    for(int k=first;;k--){
        float age=time-k;
        float travel=t>=14?fallDistance(age):age+1.55f;
        float y=H/2+(releaseY-H/2)*scale+pitch*travel;
        if(y>H+radius+2)break;
        if(y>=-radius-2)orbAt(W/2+(k%2?-gap:gap),y,radius,1-lines);
    }

    if(time>15)slowClock(time,cy,releaseY,pitch);
}
