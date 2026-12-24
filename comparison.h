// Use the same Core Graphics layer as the clock face, after both clocks render.
static void note(NSString *text,float x,float y,float size,unsigned color,bool centered){
    CTFontRef font=CTFontCreateWithName(CFSTR("HelveticaNeue"),size,NULL);
    NSDictionary *attrs=@{(__bridge id)kCTFontAttributeName:(__bridge id)font,
        (__bridge id)kCTForegroundColorFromContextAttributeName:@YES};
    NSAttributedString *s=[[NSAttributedString alloc] initWithString:text attributes:attrs];
    CTLineRef line=CTLineCreateWithAttributedString((__bridge CFAttributedStringRef)s);
    CGRect bounds=CTLineGetBoundsWithOptions(line,kCTLineBoundsUseGlyphPathBounds);
    CGContextSaveGState(dial);ink(color);
    CGContextTranslateCTM(dial,x,y);CGContextScaleCTM(dial,1,-1);
    CGContextSetTextMatrix(dial,CGAffineTransformIdentity);
    CGContextSetTextPosition(dial,centered?-CGRectGetMidX(bounds):0,-CGRectGetMidY(bounds));
    CTLineDraw(line,dial);
    CGContextRestoreGState(dial);CFRelease(line);CFRelease(font);
}
static void measureGap(float cx,float top,float bottom,int side,NSString *label,unsigned color){
    float x=cx+side*48;
    rod(x,top,x,bottom,2,color);
    for(int i=0;i<2;i++){
        float y=i?bottom:top;
        ring(cx,y,23,1.6,color);
        rod(cx+side*25,y,x+side*5,y,2,color);
    }
    note(label,x+side*35,(top+bottom)/2,29,color,true);
}
static void comparison(float t,float time,float releaseY,float pitch){
    CGContextClearRect(dial,CGRectMake(0,0,W,H));
    CGContextSaveGState(dial);
    unsigned gold=0xffd38a,blue=0x86dcff;
    CGContextSetAlpha(dial,ease(t/1.25f));
    note(@"1×",807,145,36,gold,true);
    note(@"½×",1197,145,36,blue,true);
    // At the held instant, drops 30 through 27 have all reached uniform speed.
    float y[4];
    for(int i=0;i<4;i++)y[i]=roundf(releaseY+pitch*fallDistance(time-(30-i)));
    CGContextSetAlpha(dial,ease((t-2.5f)/1.15f));
    measureGap(550,y[1],y[3],-1,@"1",gold);
    CGContextSetAlpha(dial,ease((t-3.3f)/1.15f));
    measureGap(940,y[0],y[3],-1,@"1½",blue);
    measureGap(1120,y[1],y[2],1,@"½",blue);
    CGContextSetAlpha(dial,ease((t-5.3f)/1.5f));
    note(@"What if the",62,98,40,0xedeff6,false);
    note(@"Lorentz transform",62,153,40,0xedeff6,false);
    note(@"looked like this?",62,208,40,0xedeff6,false);
    CGContextRestoreGState(dial);
    unsigned char *rgba=CGBitmapContextGetData(dial);
    for(int j=0;j<H;j++)for(int i=0;i<W;i++){
        unsigned char *p=rgba+4*(j*W+i);
        if(!p[3])continue;
        Vec pixel={p[0],p[1],p[2]};
        add(&pixel,pixels[j][i],1-p[3]/255.f);
        pixels[j][i]=pixel;
    }
}
