// A thin translucent shell keeps every previous level visible.
// Project the normal of a spherical surface for the grazing reflection and softbox.
static void shell(float cx,float cy,float r,Vec tint,float alpha){
    if(alpha<=0)return;
    for(int j=fmaxf(0,cy-r-1);j<=cy+r+1 && j<H;j++)
    for(int i=fmaxf(0,cx-r-1);i<=cx+r+1 && i<W;i++){
        float x=(i-cx)/r,y=(j-cy)/r,q=x*x+y*y;
        if(q>=1)continue;
        float z=sqrtf(1-q);
        float edge=1-z;
        float rim=edge*edge*edge;
        float u=.8f*x+.6f*y, v=.6f*x-.8f*y;
        float a=(u+.80f)*14,b=(v-.12f)*3.2f;
        float shine=.48f*expf(-a*a-b*b);
        float glint=fmaxf(0,.52f*x+.78f*y+.348f*z);
        glint*=glint;glint*=glint;glint*=glint;
        float cover=alpha*fminf(1,(1-q)*r*.65f);
        Vec *p=&pixels[j][i];
        float film=cover*(.028f+.16f*edge*edge+.74f*rim+.11f*glint);
        add(p,tint,film);
        add(p,(Vec){235,245,255},cover*(shine+.4f*rim));
    }
}
static float lerpPos(float a,float b,float u){return a+(b-a)*u;}
static void groups(float t){
    float dissolve=ease(t/1.6f);
    if(dissolve<1){
        observation(47.9f);
        for(int j=0;j<H;j++)for(int i=0;i<W;i++){
            Vec *p=&pixels[j][i];
            p->x*=1-dissolve;p->y*=1-dissolve;p->z*=1-dissolve;
        }
    }
    float settle=ease((t-1.7f)/2.8f);
    float pair=ease((t-5)/2.6f);
    float stack=ease((t-9)/3.5f);
    float unite=ease((t-14)/3.2f);
    float pull=ease((t-19.4f)/4.2f);
    float zoom=1-.48f*pull;
    for(int j=0;j<2;j++){
        float center=640+(j?280:-280)*zoom;
        Vec tint=j?(Vec){83,185,255}:(Vec){250,169,71};
        for(int g=0;g<4;g++){
            int side=g<2?-1:1, row=g%2?1:-1;
            float x0=(g-1.5f)*126;
            float dx=lerpPos(63,49,pair);
            float spread=lerpPos(126,137,pair);
            float px=lerpPos((g-1.5f)*spread,side*147,ease((t-10)/2.6f));
            px=lerpPos(px,side*125,unite);
            float py=row*61*stack;
            // A small change of viewing angle shows the two beads as one moving group.
            float angle=.23f*pair*sinf((t-5)*1.28f+row*.6f);
            for(int m=0;m<2;m++){
                int k=52+g*2+m;
                float sign=m?1:-1;
                float startX=x0+sign*31.5f;
                float startY=-85*sideAt(j,k);
                float x=lerpPos(startX,px+sign*dx*.5f*cosf(angle),settle);
                float y=lerpPos(startY,py+sign*dx*.5f*sinf(angle),settle);
                float radius=lerpPos(7,20,ease((t-.25f)/1.9f));
                orbAt(center+zoom*x,360+zoom*y,zoom*radius,dissolve);
            }
            shell(center+zoom*px,360+zoom*py,51*zoom,tint,ease((t-6.35f)/1.55f));
        }
        float offset=lerpPos(147,125,unite);
        for(int side=-1;side<=1;side+=2)
            shell(center+side*zoom*offset,360,119*zoom,tint,ease((t-11.9f)/1.6f));
        shell(center,360,257*zoom,tint,ease((t-16)/1.8f));
    }
    shell(640,360,296,(Vec){174,194,227},ease((t-22.9f)/1.7f));
}

// The whole collection now plays the role of the single opening pearl.
static void again(float t){
    if(t<4){
        float solid=ease(t/2.25f);
        if(solid<1){
            groups(27+t);
            for(int j=0;j<H;j++)for(int i=0;i<W;i++){
                Vec *v=&pixels[j][i];
                v->x*=1-solid;v->y*=1-solid;v->z*=1-solid;
            }
        }
        orbAt(W/2,H/2,lerpPos(296,R,ease((t-1.75f)/2.25f)),solid);
        return;
    }
    if(t<10){
        openingTransform(t-1);
        return;
    }
    // Follow the leading pair. Every new center is one spacing to its right.
    float elapsed=t-10;
    float steps=.25f*elapsed+5*elapsed*elapsed/144;
    int n=2+(int)steps;
    float phase=steps-floorf(steps);
    float pitch=532/(1+.40f*steps+.54f*ease(elapsed/2.6f));
    float radius=pitch*R/532;
    float first=374-245*ease(elapsed/3.4f);
    float grain=ease(phase/.19f)*(1-ease((phase-.74f)/.2f));
    for(int i=0;i<n;i++){
        float strength=i>=n-2?1-.38f*grain:1;
        orbAt(first+i*pitch,H/2,radius,strength);
    }
    float target=first+n*pitch;
    if(grain>0){
        float u=ease((phase-.12f)/.69f);
        for(int side=-1;side<=1;side+=2)
            flight(side,target-(side<0?2:1)*pitch,target,radius,u,grain,H/2,H/2,1);
    }
    if(phase>.74f)orbAt(target,H/2,radius,1-grain);
}

// At each scale a pearl contains the same two groups of eight. Only descend
// into children large enough to resolve, and discard branches outside the shot.
static void nested(float cx,float cy,float r,float opacity){
    if(cx+r<0||cx-r>=W||cy+r<0||cy-r>=H||opacity<=0)return;
    float open=ease((r-39)/102);
    if(open<1)orbAt(cx,cy,r,opacity*(1-open));
    if(open<=0)return;
    float a=opacity*open, unit=r*(.52f/296);
    for(int side=-1;side<=1;side+=2){
        float eight=cx+side*280*unit;
        if(eight+257*unit<0||eight-257*unit>=W)continue;
        Vec tint=side>0?(Vec){83,185,255}:(Vec){250,169,71};
        for(int col=-1;col<=1;col+=2){
            float four=eight+col*125*unit;
            if(four+119*unit<0||four-119*unit>=W)continue;
            for(int row=-1;row<=1;row+=2){
                float y=cy+row*61*unit;
                for(int bead=-1;bead<=1;bead+=2)
                    nested(four+bead*24.5f*unit,y,20*unit,a);
                shell(four,y,51*unit,tint,a*(1-ease((51*unit-360)/420)));
            }
            shell(four,cy,119*unit,tint,a*(1-ease((119*unit-360)/420)));
        }
        shell(eight,cy,257*unit,tint,a*(1-ease((257*unit-360)/420)));
    }
    shell(cx,cy,r,(Vec){174,194,227},a*(1-ease((r-360)/420)));
}

// Follow the upper inner pair in the blue half. Zoom about its fixed point
// so a full turn in log scale returns to the same composition and velocity.
static void dive(float seconds, int isolated){
    const float ratio=296.f/(20*.52f);
    float scale=powf(ratio,fmodf(seconds,10)/10);
    float dx=(280-125+24.5f)*.52f/(1-1/ratio);
    float dy=-61*.52f/(1-1/ratio);
    // Include one generation of surroundings at the seam.
    float parent=isolated ? scale : scale*ratio;
    nested(W/2+dx*(1-parent),H/2+dy*(1-parent),296*parent,1);
}

static void inside(float t){
    if(t<9){
        float pitch=532/4.74f;
        float end=lerpPos(129+9*pitch,W/2,ease((t-.7f)/2.8f));
        float startR=158/4.74f;
        float radius=startR*powf(296/startR,ease((t-3.55f)/3.35f));
        float reveal=ease((t-6.5f)/2.35f);
        for(int i=9;i>=0;i--){
            float x=end-i*pitch*radius/startR;
            if(x+radius<0)continue;
            orbAt(x,H/2,radius,1-reveal);
        }
        if(reveal>0)nested(end,H/2,radius,reveal);
        return;
    }
    float u=t-9;
    float seconds=u<2?u*u*.25f:u-1;
    dive(seconds,seconds<10);
}
