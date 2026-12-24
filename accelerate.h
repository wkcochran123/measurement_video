// Blend the two sphere surfaces with a smooth minimum near contact.
static void joinPearls(float cx,float cy,float r,float shift){
    int x0=floorf(cx-r-3),x1=ceilf(cx+r+3);
    for(int j=fmaxf(0,cy-r-shift-3);j<H && j<=cy+r+shift+3;j++){
        float dy=j-cy;
        float blend=fmaxf(.001f,r*.3f*ease(shift/r));
        float d=dy-shift*fmaxf(-1,fminf(1,dy/blend));
        float edge=fabsf(dy)-shift;
        for(int i=x0;i<=x1;i++){
            float x=i-cx;
            float cover=fminf(1,.5f+r-hypotf(x,edge));
            if(cover<=0)continue;
            float z=sqrtf(fmaxf(0,r*r-x*x-edge*edge));
            float norm=fmaxf(.001f,sqrtf(x*x+d*d+z*z));
            add(&pixels[j][i],pearl(x/norm,d/norm,z/norm),cover);
        }
    }
}

// Move the right clock into the center, then reduce its projected size.
// Keep rendering the moving pearls in world space below the old frame.
static void accelerate(float t){
    float pan=ease(t/3.5f),zoom=1-.59f*ease((t-4)/10);
    float focus=1030-390*pan;
    float cy=145, pitch=90*120.f/228, release=cy+117+sqrtf(213*213-90*90);
    // Integrate a smooth speed ramp from half speed to three times normal.
    float dt=fmaxf(0,t-3.5f);
    float u=fminf(1,dt/10);
    float elapsed=dt+50*(u*u*u-.5f*u*u*u*u)+5*fmaxf(0,dt-10);
    float time=31.5f+elapsed;
    if(t<1.5f){
        float left=31.5f;
        orbAt(640,cy+330,21,ease(.14f/.46f));
        regulator(cy,left,release,pitch,640,0,1,0);
        for(int k=31;k>=28;k--)
            orbAt(640+(k%2?-90:90),release+pitch*fallDistance(left-k),21,1);
        float fade=1-ease(t/1.5f);
        for(int j=0;j<H;j++)for(int i=0;i<820;i++){
            Vec *v=&pixels[j][i];v->x*=fade;v->y*=fade;v->z*=fade;
        }
    }
    float angle=slowAngle(time), phase=time-floorf(time);
    orbAt(1030+213*sinf(angle),cy+117+213*cosf(angle),21,ease((phase-.36f)/.46f));
    regulator(cy,time/2,release,pitch,1030,1,1,angle);
    // Resample the brass mechanism only. Preserve fine details at small scales.
    static Vec layer[H][W];
    memcpy(layer,pixels,sizeof pixels);
    memset(pixels,0,sizeof pixels);
    float top=29+45*(1-zoom);
    for(int j=0;j<H;j++){
        float y=(j-top)/zoom+29;
        if(y<0||y>=H-1)continue;
        for(int i=0;i<W;i++){
            float x=(i-focus)/zoom+1030;
            if(x<0||x>=W-1)continue;
            int a=x,b=y;
            for(int m=0;m<2;m++)for(int n=0;n<2;n++)
                add(&pixels[j][i],layer[b+m][a+n],(1-fabsf(x-a-n))*(1-fabsf(y-b-m)));
        }
    }
    // Each pair uses the outward and return crossings on the same side.
    // Bring the two centers together around their midpoint, then draw one orb.
    for(int k=(int)floorf(time/2)*2;k>=0;k-=2){
        float age=time-k;
        float x=focus+zoom*213*sinf(slowAngle(k));
        float lower=fallDistance(age);
        float upper=fallDistance(fmaxf(0,age-1));
        float merge=ease((t-.65f)/2.25f)*ease((age-1.45f)/1.22f);
        if(k<=30)merge=ease((t-.65f)/2.25f);
        float middle=(lower+upper)/2;
        float base=top+zoom*(release-29);
        float radius=zoom*(21+8*merge);
        float y=base+zoom*pitch*middle;
        if(y-radius>H+60)break;
        if(merge>=.999f)orbAt(x,y,radius,1);
        else{
            float shift=zoom*pitch*(lower-upper)*.5f*(1-merge);
            if(age>=1)joinPearls(x,y,radius,shift);
            else orbAt(x,y+shift,radius,1);
        }
    }
}
