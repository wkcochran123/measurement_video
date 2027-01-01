#pragma once
// Asterisks mark the words the viewer should linger on.
static void cardLine(NSString *text, float baseline, float size){
    NSMutableAttributedString *s=[NSMutableAttributedString new];
    BOOL emphasis=NO;
    for(NSString *part in [text componentsSeparatedByString:@"*"]){
        CTFontRef font=CTFontCreateWithName(emphasis?CFSTR("Georgia-Italic"):CFSTR("Georgia"),size,NULL);
        CGColorRef color=emphasis?CGColorCreateGenericRGB(1,.825,.54,1):CGColorCreateGenericRGB(.95,.94,.90,1);
        [s appendAttributedString:[[NSAttributedString alloc] initWithString:part attributes:@{
            (__bridge id)kCTFontAttributeName:(__bridge id)font,
            (__bridge id)kCTForegroundColorAttributeName:(__bridge id)color}]];
        CFRelease(font); CGColorRelease(color); emphasis=!emphasis;
    }
    CTLineRef line=CTLineCreateWithAttributedString((__bridge CFAttributedStringRef)s);
    CGRect box=CTLineGetBoundsWithOptions(line,kCTLineBoundsUseGlyphPathBounds);
    if(box.size.width>1150){NSLog(@"Oversize line %@",text);exit(2);}
    CGContextSaveGState(dial);
    CGContextTranslateCTM(dial,640,baseline);CGContextScaleCTM(dial,1,-1);
    CGContextSetTextMatrix(dial,CGAffineTransformIdentity);
    CGContextSetTextPosition(dial,-CGRectGetMidX(box),0);
    CTLineDraw(line,dial);
    CGContextRestoreGState(dial); CFRelease(line);
}
// Shared typography for the animated scenes. Full-screen cards have their own layout.
static void pearlTitle(NSString *title,float alpha){
    words(title,640,65,40,amber,alpha);
}
static void subtitle(NSString *text,int linesAboveBottom){
    cardLine(text,650-48*linesAboveBottom,35);
}
static void factShot(float t){
    if(t>=14 && t<26){
        float s=t-14;
        if(s<9)openingTransform(s<3.5f?s*3.4f/3.5f:3.4f+(s-3.5f)*4.8f/5.5f);
        else for(int side=-1;side<=1;side+=2)sphere(W/2+side*266,ease((12-s)/1.25f));
        return;
    }
    clearOverlay();
    if(t<14){
        opacity(windowed(t,.35,14,.85));
        cardLine(@"A FACT is a pearl of wisdom that is *obviously* true.",271,43);
        cardLine(@"It is a FACT you are watching this.",374,43);
        cardLine(@"If it isn’t *obviously* true, it cannot be a FACT.",477,43);
    }else if(t<46){
        opacity(windowed(t,26.25,46,1));
        cardLine(@"It is a FACT that in 1924 Stefan Banach and Alfred Tarski",235,38);
        cardLine(@"demonstrated that, using a mathematical principle",291,38);
        cardLine(@"called the *axiom of choice*,",347,38);
        cardLine(@"one solid ball can be decomposed and reassembled",429,38);
        cardLine(@"into two, each the same size and volume as the original.",485,38);
    }else{
        for(int side=-1;side<=1;side+=2)sphere(W/2+side*266,ease((t-46)/1.55));
        if(t<54){
            opacity(windowed(t,47.85,53.9,.65));
            subtitle(@"Whether you see one pearl or two",1);
            subtitle(@"is *your choice*.",0);
        }else{
            opacity(windowed(t,54.15,63.15,.75));
            subtitle(@"This film explores what happens if you believe that",1);
            subtitle(@"two pearls have been mathematically created from one.",0);
        }
    }
    paintOverlay();
}
