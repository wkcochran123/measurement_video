// Episode 4, lines 351–355, 878–906 and 932–959.
// Hold the end stations fixed. Measure the two routes in the same units.
static void routeSegment(Vec a,Vec b,float width,unsigned color,float alpha){
    opacity(alpha);
    rod(a.x,a.y,b.x,b.y,width,color);
}
static void traveler(Vec p,unsigned color,float alpha){
    for(int i=6;i>0;i--){
        opacity(alpha*.045f);
        disk(p.x,p.y,i*4,color);
    }
    opacity(alpha);
    disk(p.x,p.y,9,color);
    disk(p.x,p.y,4,0xffffff);
}
static void rite(float t){
    float zoom=ramp(t,1,5);
    float pitch=lerpPos(532/4.74f,260,zoom);
    float y=360+54*zoom;
    float x=lerpPos(129+4*532/4.74f,640,zoom);
    float r=lerpPos(158/4.74f,27,zoom);
    Vec a={x-pitch,y,1},c={x+pitch,y,1};
    float lift=windowed(t,5,21,3);
    float slide=windowed(t,21,28,2.6f);
    float below=windowed(t,25,31,2.5f);
    float h=lift*260-112*below;
    // Successively halve the perpendicular excursion.
    for(int k=0;k<4;k++)h+=ldexpf(160,-k)*windowed(t,31+2.8f*k,33.8f+2.8f*k,1.12f);
    Vec b={x+139*slide,y-h,1};
    float ab=hypotf(b.x-a.x,b.y-a.y),bc=hypotf(c.x-b.x,c.y-b.y);
    float direct=c.x-a.x,extra=fmaxf(0,(ab+bc-direct)/pitch);
    float mark=ramp(t,3.5f,5.5f);
    float measure=ramp(t,8,10);
    float trace=windowed(t,16.5f,31,2);
    float end=ramp(t,42,44);
    for(int j=0;j<H;j++)for(int i=0;i<W;i++){
        float d=hypotf((i-640)*.75f,j-360);
        pixels[j][i]=times((Vec){8,27,42},zoom*(1-.87f*ramp(d,30,615)));
    }
    clearOverlay();
    words(@"Doing the rite",640,65,36,ivory,windowed(t,1,9,1.4f));
    words(@"Same speed",640,65,31,ivory,windowed(t,9,16.8f,1));
    words(@"Keep the endpoints fixed",640,65,31,ivory,windowed(t,17,30.5f,1.2f));
    words(@"Halve the displacement",640,65,31,ivory,windowed(t,30.5f,42,1.1f));
    words(@"The triangle inequality",640,65,34,ivory,end);
    // Faint alternatives are visited paths, all with the same endpoints.
    for(int k=1;k<=6;k++){
        Vec v={640,414-260*k/6.f,1};
        float alpha=trace*.21f*ramp(260-h,260-260*k/6.f,268-260*k/6.f);
        routeSegment(a,v,1.4,amber,alpha);
        routeSegment(v,c,1.4,amber,alpha);
    }
    float small=windowed(t,30.8f,42.5f,1);
    for(int k=0;k<4;k++){
        Vec v={640,414-ldexpf(160,-k),1};
        float alpha=small*.21f*ramp(t,32.2f+2.8f*k,32.8f+2.8f*k);
        routeSegment(a,v,1.2,amber,alpha);
        routeSegment(v,c,1.2,amber,alpha);
    }
    routeSegment(a,c,7,0x55c5ff,mark);
    routeSegment(a,b,3.4f,amber,mark);
    routeSegment(b,c,3.4f,amber,mark);
    opacity(windowed(t,8,18,.6f));
    rod(621,173,640,192,2,quiet);
    rod(640,192,659,173,2,quiet);
    float unit=windowed(t,8,17.9f,1);
    words(@"√2",472,264,26,amber,unit);
    words(@"√2",808,264,26,amber,unit);
    words(@"2",640,458,26,ice,unit);
    // Both dots travel exactly 145 screen units per second.
    float traveled=fmaxf(0,(t-10)*145);
    float race=windowed(t,9.6f,16.8f,.5f);
    if(race>0){
        Vec p=mix3(a,c,fminf(1,traveled/direct));
        Vec q=traveled<ab?mix3(a,b,traveled/ab):mix3(b,c,fminf(1,(traveled-ab)/bc));
        traveler(p,ice,race);
        traveler(q,amber,race);
        opacity(race*ramp(traveled,direct-25,direct));
        ring(c.x,c.y,36,3,ice);
        opacity(race*ramp(traveled,ab+bc-25,ab+bc));
        ring(c.x,c.y,44,3,amber);
    }
    // The gold excess beyond the direct route vanishes at equality.
    float m=measure*(1-end);
    if(m>0){
        float left=380,base=520;
        routeSegment((Vec){left,591},(Vec){left+base,591},3,ice,m);
        routeSegment((Vec){left,608},(Vec){left+base,608},3,amber,m);
        routeSegment((Vec){left+base,608},(Vec){left+base+extra*pitch,608},5,amber,m);
        opacity(m);
        disk(left+base+extra*pitch,608,5,amber);
        words(@"AC",337,585,21,ice,m);
        words(@"AB + BC",312,615,21,amber,m);
        NSString *value=extra>0 && extra<.0005f?@"< 0.001":[NSString stringWithFormat:@"%.3f",extra];
        words([@"Extra distance    " stringByAppendingString:value],640,664,24,ivory,m);
    }
    words(@"A",a.x-52,a.y,24,ivory,mark);
    words(@"C",c.x+52,c.y,24,ivory,mark);
    words(@"B",b.x,b.y-49,24,amber,mark*(1-windowed(t,25,31,1.25f)));
    words(@"AC  ≤  AB + BC",640,603,38,ivory,end);
    paintOverlay();
    for(int i=0;i<10;i++){
        float fade=abs(i-4)<=1?1:1-ramp(t,1,3.8f);
        if(fade<=0)continue;
        Vec p=i==4?b:(Vec){x+(i-4)*pitch,y,1};
        for(int j=fmaxf(0,p.y-r-1);j<=p.y+r+1&&j<H;j++)
        for(int l=fmaxf(0,p.x-r-1);l<=p.x+r+1&&l<W;l++){
            float u=(l-p.x)/r,v=(j-p.y)/r,d=hypotf(u,v);
            if(d>=1)continue;
            Vec col=pearl(u,v,sqrtf(1-d*d));
            float shine=ramp(col.x,180,255);
            Vec warm={col.x*1.19f+.12f*col.z,col.y*(.65f+.26f*shine),col.z*(.28f+.47f*shine)};
            pixels[j][l]=mix3(pixels[j][l],mix3(warm,col,i==4?0:zoom),fade*fminf(1,r*(1-d)));
        }
    }
}
