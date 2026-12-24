// A synthetic stellar absorption spectrum. The center of the bracket
// remains at x = 0 throughout the camera move and the reveal.
static Vec spectralColor(float x){
    static const Vec colors[]={
        {70,11,133},{94,32,211},{47,73,255},{12,156,255},
        {8,213,219},{26,225,126},{110,226,48},{206,230,33},
        {255,210,26},{255,143,14},{252,76,10},{223,26,13},{119,5,14}
    };
    float p=fmaxf(0,fminf(11.999f,6+x/96));
    int k=p;
    Vec rgb={0};
    add(&rgb,colors[k],1-(p-k));
    add(&rgb,colors[k+1],p-k);
    return rgb;
}
static float transmission(float x){
    // Cluster fine, faint lines around a handful of broader features.
    static const float lines[][3]={
        {-527,3,.85},{-511,2,.81},{-415,1.8,.6},{-337,3,.8},
        {-211,2.6,.82},{-182,1,.55},{-92,1.6,.54},{-86,1,.45},
        {27,1.3,.6},{135,1.6,.62},{225,2.3,.94},{232,2,.88},
        {364,1,.5},{440,3.4,.94},{507,1.4,.55}
    };
    float f=1;
    for(int i=0;i<sizeof(lines)/sizeof(*lines);i++){
        float d=(x-lines[i][0])/lines[i][1];
        f*=1-lines[i][2]/(1+d*d);
    }
    unsigned seed=317;
    for(int i=0;i<210;i++){
        seed=1664525*seed+1013904223;
        float pos=(seed>>8)*(1160.f/16777216)-580;
        float d=(x-pos)/(.32f+.8f*(seed&255)/255);
        f*=1-(.08f+.47f*((seed>>8)&255)/255)/(1+d*d);
    }
    return f;
}
static void reveal(float t){
    float pull=ease(t/1.85f);
    float scale=expf(logf(102.f)*(1-pull));
    float gap=4*scale;
    float color=ease(t/.57f);
    for(int i=0;i<W;i++){
        float x=(i-W/2+.5f)/scale;
        float dist=fabsf(i-W/2+.5f)-gap;
        if(dist<0 || fabsf(x)>580)continue;
        Vec rgb={0};
        add(&rgb,(Vec){207,217,237},1-color);
        add(&rgb,spectralColor(x),color);
        float gain=transmission(x)*ease(dist/(1.5f*scale))*ease((580-fabsf(x))/12);
        for(int j=0;j<H;j++){
            float y=(j-H/2+.5f)/scale;
            if(fabsf(y)>126)continue;
            float slit=ease((126-fabsf(y))/5)*(1-.18f*y*y/(126*126));
            float grain=1+.018f*sinf(j*1.41f)+.011f*cosf(j*.13f);
            add(&pixels[j][i],rgb,gain*slit*grain);
        }
    }
}
static void spectrumShot(float t){
    if(t>=18){reveal(t-18);return;}
    float zoom=expf(-logf(24)*ease(t/7));
    float gap=120*zoom, pitch=120*gap/228;
    float line=ease((24-2*pitch)/16);
    if(line<1){
        int extent=ceilf(W/(2*pitch))+2;
        for(int i=-extent;i<=extent;i++)
            orbAt(W/2+(i-.5f)*pitch,rowY(i+10,gap),40*zoom,1-line);
    }
    if(line>0){
        float angle=M_PI_2*ease((t-7.5f)/3.5f);
        float s=sinf(angle),c=cosf(angle);
        float magnify=expf(logf(102)*ease((t-11.4f)/3.85f));
        float widen=ease((t-17.45f)/.55f);
        for(int j=0;j<H;j++)for(int i=0;i<W;i++){
            float d=fabsf((j-H/2+.5f)*c-(i-W/2+.5f)*s)/magnify;
            float inner=gap-1,outer=gap+1+10*widen;
            float stroke=ease((d-inner)/(1.5f))*ease((outer+.65f-d)/1.35f);
            add(&pixels[j][i],(Vec){207,217,237},line*stroke);
        }
    }
    float labels=1-ease((t-2.2f)/1.25f);
    gap=fmaxf(58,gap);
    caption(CFSTR("Top"),roundf(360-2*gap),labels);
    caption(CFSTR("Bracket"),360,labels);
    caption(CFSTR("Bottom"),roundf(360+2*gap),labels);
    caption(CFSTR("What if?"),360,ease((t-14.8f)/.85f)*(1-ease((t-17.55f)/.45f)));
}
