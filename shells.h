// A section through concentric layers. The pearls rotate with the sphere.
static Vec radialPoint(float r,float a){
    return (Vec){380+r*cosf(a),352+r*sinf(a),1};
}
static void shells(float t){
    static Vec lastFrame[H][W];
    if(t<2){
        foucault(72);
        memcpy(lastFrame,pixels,sizeof pixels);
    }
    float split=ramp(t,2,6),fill=ramp(t,12,15),grow=ramp(t,15,25);
    float thin=ramp(t,27,35),flux=ramp(t,38,41),cancel=ramp(t,48,54);
    float outer=265*(1-fill+grow);
    float inner=(265-110*split)*(1-fill)+grow*(212+53*thin);
    Globe g={380,352,265,-.09f*t,1.38f-.82f*ramp(t,0,6)};
    globeBackground(g,1);
    float band=(1-fill)+grow*(1-flux);
    if(outer>inner){
        opacity(.18*band);
        disk(380,352,outer,amber);
        opacity(.85*band);
        disk(380,352,inner,0x10334a);
    }
    for(int i=1;i<=5;i++){
        float r=i*53;
        float show=ramp(outer,r-5,r)*fill*(1-ramp(t,25,27));
        if(i<5)show+=flux*(1-cancel)*(i%2==0?1:0);
        opacity(.72*show);
        ring(380,352,r,1.8,ice);
    }
    opacity(1);
    ring(380,352,outer,3,amber);
    opacity(band*(1-thin));
    ring(380,352,inner,2.5,ice);
    float label=windowed(t,3,13,1.5);
    // Draw the radial bracket against the silhouette.
    float x=380+inner,X=380+outer;
    opacity(label);
    rod(x,352,X,352,3,ivory);
    rod(x,342,x,362,3,ivory);
    rod(X,342,X,362,3,ivory);
    for(int i=-1;i<=1;i++){
        Vec p=radialPoint(i<0?outer:i>0?inner:(inner+outer)/2,i*.51);
        unsigned color=i<0?amber:i>0?ice:ivory;
        float y=352+135*i;
        routeSegment(p,(Vec){733,y},1.6,color,label);
        routeSegment((Vec){733,y},(Vec){799,y},1.6,color,label);
        words(i<0?@"Top":i>0?@"Bottom":@"The bracket",964,y,34,color,label);
    }
    words(@"Thickness",964,97,36,ivory,label);
    float sum=windowed(t,13,26,1.5);
    words(@"One layer at a time",954,162,34,ivory,sum);
    words(@"Volume",954,285,26,quiet,sum);
    words([NSString stringWithFormat:@"%.1f%%",100*grow*grow*grow],954,351,50,amber,sum);
    words(@"V(r) = ∫₀ʳ A(s) ds",954,482,36,ivory,sum);
    float limit=windowed(t,25,39,1.5);
    words(@"The last layer",954,146,36,ivory,limit);
    float h=.2f*(1-thin);
    words([NSString stringWithFormat:@"Δr / r   =   %.4f",h],954,248,27,ice,limit);
    words(h>0?@"ΔV / Δr":@"Limit as Δr → 0",954,335,27,quiet,limit);
    words([NSString stringWithFormat:@"%.4f × A(r)",1-h+h*h/3],954,395,39,amber,limit);
    words(@"dV / dr = A(r) = 4πr²",954,528,35,ivory,limit*ramp(t,32,35));
    float show=windowed(t,40,54,1.5);
    words(@"A shared surface",955,153,34,ivory,show);
    words(@"Out of one layer",955,266,29,amber,show);
    words(@"Into its neighbor",955,329,29,ice,show);
    words(@"+Φ  −  Φ  =  0",955,450,39,ivory,show*ramp(t,44,46));
    for(int j=1;j<=3;j++){
        float r=j==3?265:106*j;
        float a=flux*(j==3?1:1-cancel);
        for(int i=0;i<12;i++){
            float theta=i*M_PI/6;
            bearingArrow(radialPoint(r,theta),radialPoint(r+42,theta),amber,a);
            if(j<3)bearingArrow(radialPoint(r,theta),radialPoint(r-42,theta),ice,a*ramp(t,42,44));
        }
    }
    float end=ramp(t,53,55);
    words(@"Gauss’s theorem",955,178,36,ivory,end);
    words(@"Only the outer boundary remains",955,281,24,amber,end);
    words(@"∭ div F dV  =  ∯ F · n dS",955,396,32,ivory,end);
    words(@"Total divergence   =   Outward flux",955,478,23,quiet,end);
    paintOverlay();
    memset(depth,0,sizeof depth);
    for(int k=0;k<2;k++){
        float r=k?inner:outer;
        float visibility=k?band*(1-thin):1;
        if(r<2||visibility<.01)continue;
        for(int j=-5;j<=5;j++){
            int count=lroundf(30*cosf(j*M_PI/12));
            for(int i=0;i<count;i++){
                Vec p=onGlobe(g,times(globePoint(2*M_PI*i/count,j*M_PI/12),r/265));
                if(p.z<=0)continue;
                float size=(2+3*p.z)*visibility*ramp(p.z,0,.09)*r/265;
                if(size>.1)bead((Vertex){p,{0},size},k?sea:honey,1,1);
            }
        }
    }
    if(t<2)for(int j=0;j<H;j++)for(int i=0;i<W;i++)
        pixels[j][i]=mix3(lastFrame[j][i],pixels[j][i],ramp(t,0,2));
}
