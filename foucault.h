// Parallel transport on a great circle is the rigid rotation taking
// the starting radius to the current radius about the arc normal.
static Vec carryAlong(Vec a,Vec b,Vec v,float u){
    Vec n=unit3(cross3(a,b));
    float h=u*arcLength(a,b);
    return plus(plus(times(v,cosf(h)),times(cross3(n,v),sinf(h))),
                times(n,dot3(n,v)*(1-cosf(h))));
}
static void bearingArrow(Vec p,Vec q,unsigned color,float alpha){
    Vec d=unit3((Vec){q.x-p.x,q.y-p.y,0});
    routeSegment(p,q,4,color,alpha);
    for(int k=-1;k<=1;k+=2)
        routeSegment(q,plus(q,(Vec){-14*d.x+7*k*d.y,-14*d.y-7*k*d.x}),4,color,alpha);
}
static Vec floorPoint(float angle,float r,float tilt){
    return (Vec){954+r*cosf(angle),345+72*cosf(tilt)-r*sinf(angle)*sinf(tilt),1};
}
static void floorArc(float start,float span,float r,float tilt,float width,unsigned color,float alpha){
    if(alpha<=0)return;
    Vec last=floorPoint(start,r,tilt);
    for(int k=1;k<=180;k++){
        Vec p=floorPoint(start+span*k/180,r,tilt);
        routeSegment(last,p,width,color,alpha);
        last=p;
    }
}
static void foucault(float t){
    static Vec preceding[H][W];
    if(t<1.5f){
        sphereRite(38);
        memcpy(preceding,pixels,sizeof pixels);
    }
    float rise=ramp(t,1.5,5),depart=ramp(t,26,29),move=ramp(t,27,32);
    float mid=ramp(t,43,45),low=ramp(t,56,58);
    float lat=M_PI_2-M_PI/3*mid-M_PI/6*low;
    float start=t<44.0f?32:t<57.0f?45:58;
    float day=fminf(1,fmaxf(0,(t-start)/10));
    float trial=1-windowed(t,43,45,.6)-windowed(t,56,58,.6);
    Globe g={380,352,265,-2*M_PI*day,.59f+.47f*move+.32f*mid};
    globeBackground(g,1);
    Vec a=globePoint(-M_PI/3,0),b=globePoint(0,rise*M_PI_2),c=globePoint(M_PI/3,0);
    Vec A=onGlobe(g,a),B=onGlobe(g,b),C=onGlobe(g,c);
    Vec points[]={a,b,c,a},north={0,1,0},v=north,p=a;
    float u[]={ramp(t,5,9),ramp(t,10,14),ramp(t,15,20)};
    for(int i=0;i<3;i++){
        Vec l=points[i],r=points[i+1];
        globeSegment(g,l,r,true,false,.66f*(1-depart));
        if(u[i]>0){
            p=onArc(l,r,u[i]);
            v=carryAlong(l,r,v,u[i]);
            globeSegment(g,l,p,true,false,1-depart);
        }
    }
    float arrows=windowed(t,3.4,27,1);
    bearingArrow(A,onGlobe(g,plus(a,times(north,.44))),ice,arrows);
    bearingArrow(onGlobe(g,p),onGlobe(g,plus(p,times(v,.44))),amber,arrows);
    words(@"A",A.x-43,A.y,24,ivory,1-depart);
    words(@"B",B.x+36,B.y-22,24,amber,1-depart);
    words(@"C",C.x+43,C.y,24,ivory,1-depart);
    if(t>=26)p=move<1?onArc(a,north,move):globePoint(0,lat);
    Vec station=onGlobe(g,p);
    if(move>0){
        Vec last={0};
        for(int i=0;i<=240;i++){
            Vec q=onGlobe(g,globePoint(i*M_PI/120,lat));
            if(i)routeSegment(last,q,2,amber,move*(q.z>0?.85f:.22f));
            last=q;
        }
        opacity(move);
        ring(station.x,station.y,26,2,amber);
        words(@"One sidereal day",380,48,27,ivory,move);
        words(t<44.0?@"North pole":t<57.0?@"30° N":@"Equator",380,657,29,amber,ramp(t,31.6,32)*trial);
        routeSegment((Vec){227,695},(Vec){533,695},2,ice,.35*move);
        routeSegment((Vec){227,695},(Vec){227+306*day,695},3,amber,ramp(t,31.6,32)*trial);
    }
    words(@"Parallel transport",954,72,36,ivory,1-depart);
    words(t<5?@"Start at A":t<10?@"A → B":t<15?@"B → C":t<20?@"C → A":@"Back at A",954,143,25,amber,1-depart);
    words(@"Foucault’s pendulum",954,60,34,ivory,depart);
    // The dial stays at A until the comparison is complete.
    float tilt=M_PI_2-1.06f*depart+.63f*ramp(t,30,33);
    Vec origin=floorPoint(0,0,tilt);
    floorArc(0,2*M_PI,183,tilt,1.6,ice,.6);
    for(int i=0;i<72;i++){
        float h=i*M_PI/36;
        routeSegment(floorPoint(h,183,tilt),floorPoint(h,i%6?176:166,tilt),i%6?1:2,ice,i%6?.45:.92);
    }
    float returned=ramp(t,19.9,20.6);
    Vec east=unit3(cross3(north,a));
    float excess=atan2f(dot3(v,east),dot3(v,north));
    float initial=M_PI_2-excess;
    // Hold the result during each readout. At the second reset the
    // undirected line agrees modulo pi, so preserve the bob's phase.
    float sweep=-2*M_PI*day*(t<44?1.f:t<57?.5f:0.f);
    float angle=initial+sweep;
    bearingArrow(origin,floorPoint(M_PI_2,151,tilt),ice,1-depart);
    floorArc(M_PI_2,-excess*ramp(t,20,22),91,tilt,3,amber,returned*(1-depart));
    bearingArrow(origin,floorPoint(initial,151,tilt),amber,returned*(1-depart));
    words(@"Starting direction at A",954,593,24,ice,1-ramp(t,19,20));
    words(@"120°",954,578,44,amber,windowed(t,21,27,1));
    words(@"Holonomy",954,636,24,ivory,windowed(t,21,27,1));
    opacity(1);
    disk(origin.x,origin.y,6,ivory);
    Vec bob=origin;
    if(depart>0){
        // One marked end distinguishes a half turn from a full turn.
        routeSegment(floorPoint(initial,-158,tilt),floorPoint(initial,158,tilt),2,ice,depart*.7);
        floorArc(initial,sweep,159,tilt,4,amber,depart*trial);
        routeSegment(floorPoint(angle,-155,tilt),floorPoint(angle,155,tilt),3,amber,depart);
        Vec tip=floorPoint(angle,159,tilt);
        opacity(depart*trial);
        disk(tip.x,tip.y,7,amber);
        float length=287,theta=.40f*cosf((t-29)*M_PI*1.25f)*ramp(t,27,29);
        if(t>=57)theta=-theta;
        Vec anchor=origin;
        anchor.y-=(length+22)*cosf(tilt);
        bob=floorPoint(angle,length*sinf(theta),tilt);
        bob.y-=(22+length*(1-cosf(theta)))*cosf(tilt);
        routeSegment(anchor,bob,2.6,ivory,depart);
        opacity(depart);
        disk(anchor.x,anchor.y,6,ivory);
        words(@"Swing relative to the ground",954,584,23,quiet,depart);
        int degrees=lroundf(-sweep*180/M_PI);
        words(degrees?[NSString stringWithFormat:@"%d° clockwise",degrees]:@"0°",954,640,35,amber,depart*trial);
    }
    paintOverlay();
    memset(depth,0,sizeof depth);
    if(depart<1){
        bead((Vertex){A,{0},19*(1-depart)},silver,1,0);
        bead((Vertex){B,{0},19*(1-depart)},honey,1,1);
        bead((Vertex){C,{0},19*(1-depart)},silver,1,0);
    }
    station.z=2;
    if(t>3)bead((Vertex){station,{0},15*ramp(t,3,5)},honey,1,1.2);
    if(depart>0)bead((Vertex){bob,{0},23*depart},honey,1,1.25);
    if(t<1.5f)for(int j=0;j<H;j++)for(int i=0;i<W;i++)
        pixels[j][i]=mix3(preceding[j][i],pixels[j][i],ramp(t,0,1.5));
}
