// Intrinsic arc lengths and ambient straight-line distances on one unit sphere.
static float arcLength(Vec a,Vec b){
    Vec v=cross3(a,b);
    return atan2f(sqrtf(dot3(v,v)),dot3(a,b));
}
static float chordLength(Vec a,Vec b){
    Vec d=minus(b,a);
    return sqrtf(dot3(d,d));
}
static Vec globePoint(float lon,float lat){
    return (Vec){cosf(lat)*sinf(lon),sinf(lat),cosf(lat)*cosf(lon)};
}
typedef struct {float x,y,r,turn,pitch;} Globe;
static Vec onGlobe(Globe g,Vec v){
    rotatePair(&v.x,&v.z,g.turn);
    rotatePair(&v.y,&v.z,g.pitch);
    return (Vec){g.x+g.r*v.x,g.y-g.r*v.y,v.z};
}
static Vec onArc(Vec a,Vec b,float u){
    float angle=arcLength(a,b);
    if(angle<1e-5f)return a;
    return times(plus(times(a,sinf((1-u)*angle)),times(b,sinf(u*angle))),1/sinf(angle));
}
static void globeSegment(Globe g,Vec a,Vec b,bool arc,bool direct,float alpha){
    if(alpha<=0)return;
    Vec last=onGlobe(g,a);
    for(int i=1;i<=120;i++){
        float u=i/120.f;
        Vec p=onGlobe(g,arc?onArc(a,b,u):mix3(a,b,u));
        if(!direct||(i-1)%6<4)routeSegment(last,p,direct?3.2f:4.1f,arc?amber:ice,alpha);
        last=p;
    }
}
static void globeMetric(float y,NSString *name,unsigned color,float direct,float via,float alpha,bool equal){
    if(alpha<=0)return;
    words(name,963,y,28,color,alpha);
    words(@"AC",842,y+48,21,quiet,alpha);
    words(@"AB + BC",1084,y+48,21,quiet,alpha);
    words([NSString stringWithFormat:@"%.3f",direct],842,y+92,33,ivory,alpha);
    words([NSString stringWithFormat:@"%.3f",via],1084,y+92,33,ivory,alpha);
    words(equal?@"=":(via-direct<.001f?@"≤":@"<"),963,y+92,34,color,alpha);
    float x=796;
    routeSegment((Vec){x,y+136},(Vec){x+direct*104,y+136},3,color,alpha*.74f);
    routeSegment((Vec){x,y+150},(Vec){x+via*104,y+150},4,color,alpha);
    opacity(alpha);
    disk(x+direct*104,y+136,4,color);
    disk(x+via*104,y+150,4,color);
}
static void globeBackground(Globe g,float lift){
    for(int j=0;j<H;j++)for(int i=0;i<W;i++){
        float d=hypotf((i-640)*.75f,j-360);
        Vec bg=times((Vec){8,27,42},1-.87f*ramp(d,30,615));
        float x=(i-g.x)/g.r,y=(j-g.y)/g.r,q=x*x+y*y;
        if(q<=1){
            float z=sqrtf(1-q);
            Vec glass=times((Vec){28,87,126},.22f+.38f*z-.16f*x-.22f*y);
            add(&glass,silver,.32f*powf(1-z,3));
            bg=mix3(bg,glass,lift);
        }
        pixels[j][i]=bg;
    }
    clearOverlay();
    opacity(lift*.64f);
    ring(g.x,g.y,g.r,1.4f,ice);
    for(int k=0;k<17;k++){
        Vec last={0};
        for(int n=0;n<=128;n++){
            float u=M_PI*n/128;
            Vec v=k<12?globePoint(k*M_PI/6,u-M_PI_2):globePoint(2*u,(k-14)*M_PI/6);
            Vec p=onGlobe(g,v);
            if(n>0)routeSegment(last,p,.9f,ice,lift*(p.z>0?.19f:.04f));
            last=p;
        }
    }
}
static void sphereRite(float t){
    float lift=ramp(t,0,5),show=ramp(t,3,5);
    float travel=windowed(t,6,32,6);
    Globe g={lerpPos(640,380,lift),lerpPos(414,352,lift),lerpPos(260/sinf(M_PI/3),265,lift),
        .21f*travel*cosf(.38f*t),.59f*lift+.18f*travel*sinf(.42f*t)};
    // A and C are fixed. B can move on the sphere, including along the
    // short equatorial arc between them.
    float lat=.98f*windowed(t,5,22,4)-.55f*windowed(t,26,34,3);
    float lon=.47f*windowed(t,21.5f,30,3);
    Vec a=globePoint(-M_PI/3,0),b=globePoint(lon,lat),c=globePoint(M_PI/3,0);
    Vec A=onGlobe(g,a),B=onGlobe(g,b),C=onGlobe(g,c);
    globeBackground(g,lift);
    globeSegment(g,a,c,false,true,1);
    globeSegment(g,a,b,false,false,lift);
    globeSegment(g,b,c,false,false,lift);
    globeSegment(g,a,c,true,true,show);
    globeSegment(g,a,b,true,false,1);
    globeSegment(g,b,c,true,false,1);
    float race=windowed(t,10,17.5f,.6f);
    if(race>0){
        float dist=fmaxf(0,(t-10.5f)*.55f),ab=arcLength(a,b);
        Vec p=onArc(a,c,fminf(1,dist/arcLength(a,c)));
        Vec q=dist<ab?onArc(a,b,dist/ab):onArc(b,c,fminf(1,(dist-ab)/arcLength(b,c)));
        traveler(onGlobe(g,p),ivory,race);
        traveler(onGlobe(g,q),amber,race);
        opacity(race*ramp(dist,arcLength(a,c)-.04f,arcLength(a,c)));
        ring(C.x,C.y,29,2,ivory);
        opacity(race*ramp(dist,ab+arcLength(b,c)-.04f,ab+arcLength(b,c)));
        ring(C.x,C.y,35,2,amber);
    }
    words(@"A",A.x-44,A.y,24,ivory,1);
    float labelTurn=M_PI*ramp(g.pitch-lat,-.1f,.36f);
    words(@"B",B.x+46*sinf(labelTurn),B.y-46*cosf(labelTurn),24,amber,1);
    words(@"C",C.x+48,C.y,24,ivory,1);
    words(@"The triangle inequality",640,65,34,ivory,1-lift);
    words(@"AC  ≤  AB + BC",640,603,38,ivory,1-lift);
    words(@"AC  ≤  AB + BC",963,75,34,ivory,show);
    globeMetric(164,@"Through the sphere",ice,chordLength(a,c),chordLength(a,b)+chordLength(b,c),show,false);
    globeMetric(401,@"Along the surface",amber,arcLength(a,c),arcLength(a,b)+arcLength(b,c),show,fabsf(lat)<1e-6f);
    words(@"Unit sphere",963,637,21,quiet,show);
    words(@"Same speed on both arcs",380,48,24,ivory,race);
    words(@"B lies on the shortest arc",380,48,24,amber,windowed(t,22,26,.6f)+ramp(t,34,35));
    paintOverlay();
    memset(depth,0,sizeof depth);
    float size=27-8*lift;
    bead((Vertex){{A.x,A.y,1},{0},size},silver,1,0);
    bead((Vertex){{B.x,B.y,1},{0},size},(Vec){255,124,34},1,1.36f);
    bead((Vertex){{C.x,C.y,1},{0},size},silver,1,0);
}
