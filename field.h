// The two tangent circles start with cylindrical coordinates
// rho = sin²(u), height = sin(u)cos(u). Open their common point into
// two poles, sweep copies around the axis, then resolve a spherical shell.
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
static void fieldLines(float t){
    float emerge=ramp(t,0,3);
    if(t<3)frinka(265);
    float shell=ramp(t,13,22),solid=ramp(t,21,26);
    float pull=ramp(t,13,25);
    float size=lerpPos(159.3f,458,ramp(t,3,11))*(1-pull)+R*pull;
    float cx=640+39.825f*(1-ramp(t,2,6));
    float tilt=.47f*windowed(t,9,24,6);
    float sweep=ramp(t,8,19),spin=2*M_PI*ramp(t,10,27);
    float warm=ramp(t,12,21);
    for(int y=0;y<H;y++)for(int x=0;x<W;x++){
        float d=hypotf((x-640)*.52f,y-360);
        Vec bg=times((Vec){9,32,52},(1-.82f*ramp(d,50,585))*(1-ramp(t,9,25)));
        pixels[y][x]=mix3(pixels[y][x],bg,emerge);
    }
    for(int layer=0;layer<5;layer++)for(int k=0;k<14;k++){
        float reveal=layer==0&&k==0?emerge:ramp(t,4+layer*.65f+k*.39f,6+layer*.65f+k*.39f);
        if(reveal<=0)continue;
        float extent=size*(1-.153f*layer);
        float azimuth=k*M_PI/14*sweep+spin;
        for(int side=0;side<2;side++){
            Vec last={0};
            Vec color=mix3(side?honey:sea,(Vec){255,136+layer*12,52},warm);
            float pulse=fmodf(.5f+(t-3)*.24f-.067f*k-.14f*layer+5,1);
            for(int j=0;j<=240;j++){
                float u=M_PI*j/240,s=sinf(u),c=cosf(u);
                float rho=extent*s*lerpPos(s,1,shell)-39.825f*(1-emerge);
                float height=extent*c*lerpPos(s,1,shell);
                float a=azimuth+side*M_PI+1.05f*c*windowed(t,10,26,5);
                float z=rho*sinf(a);
                Vec p={cx+rho*cosf(a),360-height*cosf(tilt)+z*sinf(tilt),height*sinf(tilt)+z*cosf(tilt)};
                float d=j/240.f-pulse;
                float lit=expf(-d*d*570);
                float front=.68f+.32f*p.z/extent;
                float gain=reveal*(1-solid)*front*(1+2.6f*lit);
                gain*=lerpPos(.89f,.58f,ramp(t,5,13))*(1-.15f*layer);
                gain/=1+4*windowed(t,4,11,2)*ramp(t,4,8);
                gain*=1+lit*ramp(t,8,12);
                gain*=lerpPos(1,.22f+.78f*s,ramp(t,4,10));
                if(j)filament(last,p,color,gain);
                if(layer==0 && k%2==0 && j==lroundf(240*pulse)){
                    // Glints follow the field, feathering as they pass a pole.
                    float power=reveal*(1-solid)*front*s*ramp(t,6,12);
                    for(int y=p.y-10;y<p.y+10;y++)for(int x=p.x-10;x<p.x+10;x++){
                        if(x<0||y<0||x>=W||y>=H)continue;
                        float q=(x-p.x)*(x-p.x)+(y-p.y)*(y-p.y);
                        add(&pixels[y][x],color,power*(2*expf(-q/8)+.29f*expf(-q/36)));
                    }
                }
                last=p;
            }
        }
    }
    if(solid>0)orbAt(640,360,size,solid);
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
