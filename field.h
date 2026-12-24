static void filament(Vec a,Vec b,Vec color,float gain){
    float dx=b.x-a.x,dy=b.y-a.y;
    float length=hypotf(dx,dy);
    int n=1+(int)length;
    for(int m=0;m<n;m++){
        float f=(m+.5f)/n,x=a.x+dx*f,y=a.y+dy*f;
        int ix=floorf(x),iy=floorf(y);
        if(ix<2||ix>=W-2||iy<2||iy>=H-2)continue;
        for(int j=iy-1;j<=iy+2;j++)for(int i=ix-1;i<=ix+2;i++){
            float q=(x-i)*(x-i)+(y-j)*(y-j);
            float k=fmaxf(0,1-q*.26f);
            add(&pixels[j][i],color,gain*length/n*(k*k*k*.38f+.045f*k));
        }
    }
}
// The projected endpoints use exactly the same unit vectors as the
// two pearls. A rotating control point keeps the arc continuous even
// where the endpoints are antipodal and a shortest arc is ambiguous.
static void orbitArc(OrbitView view,float radius,float angle,float length,
                     float gain,float warmth,float time,bool live){
    float c=cosf(angle),s=sinf(angle);
    Vec gold={c,s,0},blue={0,-s,c};
    Vec guide={(c+s)*M_SQRT1_2,0,(c-s)*M_SQRT1_2};
    Vec last={0};
    for(int i=0;i<=144;i++){
        float u=length*i/144.f,v=1-u;
        Vec q=plus(times(gold,v*v),times(blue,u*u));
        Vec point=unit3(plus(q,times(guide,2*u*v)));
        Vec screen=orbitScreen(view,times(point,radius));
        float pulse=u-fmodf(time*.52f,1);
        float power=gain*(.74f+.26f*screen.z/radius);
        Vec col=mix3(mix3(honey,sea,ramp(u,.15f,.85f)),(Vec){255,144,50},warmth);
        if(live){
            col=mix3(col,silver,.62f*sinf(M_PI*u));
            power*=1+2*expf(-pulse*pulse*500);
        }
        if(i){
            filament(last,screen,col,power);
            if(live){
                Vec diff=minus(screen,last);
                Vec normal=unit3((Vec){-diff.y,diff.x,0});
                for(int side=-1;side<=1;side+=2){
                    Vec off=times(normal,side*1.35f);
                    filament(plus(last,off),plus(screen,off),col,power*.55f);
                }
            }
        }
        last=screen;
    }
}
static void fieldLines(float t){
    float dissolve=ramp(t,0,2),pull=ramp(t,18,25),solid=ramp(t,21,26);
    float radius=lerpPos(159.3f,283,ramp(t,3,8))*(1-pull)+R*pull;
    float angle=M_PI/3*fmaxf(0,t-3)*ramp(t,2,5);
    OrbitView view=orbitView(32+t);
    float tracks=1-ramp(t,15,21);
    for(int y=0;y<H;y++)for(int x=0;x<W;x++){
        float d=hypotf((x-640)*.52f,y-360);
        pixels[y][x]=times((Vec){9,32,52},(1-.82f*ramp(d,50,585))*(1-ramp(t,12,24)));
    }
    Vec gold={0},blue={0};
    if(tracks>0){
        clearOverlay();
        gold=inclinedOrbit(32+t,1,radius,(Vec){cosf(angle),sinf(angle),0});
        blue=inclinedOrbit(32+t,-1,radius,(Vec){cosf(angle),-sinf(angle),0});
        paintOverlay();
        if(tracks<1)for(int y=0;y<H;y++)for(int x=0;x<W;x++)
            pixels[y][x]=times(pixels[y][x],tracks);
    }
    float warm=ramp(t,16,22);
    // Hold one moving connection for a full cycle before leaving traces.
    for(int k=1;k<=76;k++){
        float lag=k*6.f/77;
        float gain=ramp(t,15+lag,15.6f+lag)*(1-solid);
        if(gain>0)orbitArc(view,radius,angle-lag*M_PI/3,1,.44f*gain,warm,t-lag,false);
    }
    if(t>7)orbitArc(view,radius,angle,ramp(t,7,9),1.7f*(1-solid),warm,t,true);
    if(tracks>0){
        bead((Vertex){gold,{0},22*gold.z*tracks},honey,1,1.25f);
        bead((Vertex){blue,{0},22*blue.z*tracks},sea,1,1.25f);
    }
    if(t<2){
        static Vec orbits[H][W];
        memcpy(orbits,pixels,sizeof pixels);
        memset(pixels,0,sizeof pixels);
        frinka(265);
        for(int y=0;y<H;y++)for(int x=0;x<W;x++)
            pixels[y][x]=mix3(pixels[y][x],orbits[y][x],dissolve);
    }
    if(solid>0)orbAt(640,360,radius,solid);
}
static void returnToCounting(float t){
    if(t<26)fieldLines(t);
    else{
        float elapsed=fminf(18,t-26);
        if(elapsed>16){
            float u=(elapsed-16)*.5f;
            elapsed=16+2*u*(1+u-u*u);
        }
        again(4+elapsed);
    }
    float gold=ramp(t,21,26);
    if(gold>0)for(int j=0;j<H;j++)for(int i=0;i<W;i++){
        Vec *p=&pixels[j][i];
        float shine=ramp(p->x,180,255);
        Vec warm={p->x*1.19f+.12f*p->z,p->y*(.65f+.26f*shine),p->z*(.28f+.47f*shine)};
        *p=mix3(*p,warm,gold);
    }
}
