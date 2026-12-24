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
static void spanMark(float x,float y,float half,NSString *value,unsigned color){
    if(y<400){ink(0);CGContextFillRect(dial,CGRectMake(x-35,y-4,70,46));}
    rod(x-half,y,x+half,y,2,color);
    for(int side=-1;side<=1;side+=2)
        rod(x+side*half,y-9,x+side*half,y+9,2,color);
    note(value,x,y+24,23,color,true);
}
static void comparison(float t,float pitch){
    CGContextClearRect(dial,CGRectMake(0,0,W,H));
    CGContextSaveGState(dial);
    unsigned gold=0xffd38a,blue=0x86dcff;
    CGContextSetAlpha(dial,ease(t/1.25f));
    note(@"1×",807,145,36,gold,true);
    note(@"½×",1197,145,36,blue,true);
    CGContextSetAlpha(dial,ease((t-3.5f)/1.15f));
    float wide=213*sinf(sqrtf(2)*asinf(90.f/213));
    spanMark(640,518,90,@"1.90",gold);
    spanMark(1030,518,90,@"1.90",blue);
    note(@"Orb spacing",154,518,25,0xd7e0ef,true);
    CGContextSetAlpha(dial,ease((t-4.3f)/1.15f));
    spanMark(640,315,90,@"1.90",gold);
    spanMark(1030,315,wide,[NSString stringWithFormat:@"%.2f",wide/pitch],blue);
    note(@"Swing width",154,315,25,0xd7e0ef,true);
    CGContextSetAlpha(dial,ease((t-5.3f)/1.5f));
    note(@"What if the",62,98,40,0xedeff6,false);
    note(@"Lorentz transform",62,153,40,0xedeff6,false);
    note(@"looked like this?",62,208,40,0xedeff6,false);
    CGContextRestoreGState(dial);
    float alpha=1-ease(t-12);
    unsigned char *rgba=CGBitmapContextGetData(dial);
    for(int j=0;j<H;j++)for(int i=0;i<W;i++){
        unsigned char *p=rgba+4*(j*W+i);
        if(!p[3])continue;
        Vec pixel={alpha*p[0],alpha*p[1],alpha*p[2]};
        add(&pixel,pixels[j][i],1-alpha*p[3]/255.f);
        pixels[j][i]=pixel;
    }
}
