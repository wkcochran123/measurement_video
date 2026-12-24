// Card 1, section 2.1. Project a product of plane polygons from R4 to
// R3, then photograph that image with an independently moving camera.
static unsigned skySeed=0x81ac1;
static float randomSky(void){
    skySeed=1664525*skySeed+1013904223;
    return (skySeed>>8)*(1.f/16777216);
}
static float scatterSky(void){return randomSky()+randomSky()+randomSky()-1.5f;}
static Vec cosmos[H][W];
static void glow(int x,int y,int rad,Vec c,float strength){
    for(int j=y-rad;j<=y+rad;j++)for(int i=x-rad;i<=x+rad;i++){
        if(i<0||i>=W||j<0||j>=H)continue;
        float d=((i-x)*(i-x)+(j-y)*(j-y))/(float)(rad*rad);
        if(d<1)add(&cosmos[j][i],c,strength*(1-d)*(1-d)*(1-d));
    }
}
static void skyMap(void){
    static bool ready=false;
    if(ready)return;
    ready=true;
    for(int n=0;n<215000;n++){
        float r=powf(randomSky(),1.17f)*575;
        float a=(n%3)*2*M_PI/3+logf(1+r/65)*3.2f+scatterSky()*.48f;
        float x=r*cosf(a),y=.41f*r*sinf(a)+scatterSky()*(24+r*.033f);
        int i=640+.934f*x-.357f*y,j=362+.357f*x+.934f*y;
        Vec c=mix3((Vec){255,174,101},(Vec){69,136,255},ramp(r,0,215));
        float power=expf(-r/195);
        if(n%5==0)glow(i,j,14,c,.014f*power);
        if(n%3==0)glow(i,j,2,mix3(c,silver,randomSky()),power*randomSky()*.35f);
        if(n%197==0)glow(i,j,26,(Vec){168,78,189},power*.10f);
    }
    for(int j=0;j<H;j++)for(int i=0;i<W;i++){
        Vec *c=&cosmos[j][i];
        float d=hypotf(i-640,(j-360)*1.6f);
        add(c,(Vec){255,208,167},3*expf(-d/45));
        add(c,(Vec){6,14,32},.28f+.7f*expf(-d/260));
        *c=(Vec){255*(1-expf(-c->x/220)),255*(1-expf(-c->y/220)),255*(1-expf(-c->z/220))};
    }
    for(int n=0;n<4700;n++){
        int i=randomSky()*W,j=randomSky()*H;
        float k=powf(randomSky(),5);
        Vec c=mix3((Vec){255,206,140},silver,randomSky());
        glow(i,j,1+(k>.8f),c,.12f+.93f*k);
        if(k>.93f)glow(i,j,5,c,.19f);
        if(k>.992f){
            glow(i,j,12,c,.13f);
            for(int d=-8;d<=8;d++){
                glow(i+d,j,1,c,.42f*expf(-abs(d)*.44f));
                glow(i,j+d,1,c,.42f*expf(-abs(d)*.44f));
            }
        }
    }
}
static void universe(float t){
    float open=1;
    if(t<11){
        surface(60+t);
        open=ramp(-tubeDistance(),0,.94f);
        if(open<=0)return;
    }
    skyMap();
    float scale=.54f+.46f*ramp(t,3,11);
    float leave=ramp(t,16,22);
    float side=lerpPos(1150,222,leave);
    float turn=.16f*(1-ramp(t,3,12)),c=cosf(turn),s=sinf(turn);
    float size=scale*side/1150;
    if(t<16)size=scale;
    for(int j=0;j<H;j++)for(int i=0;i<W;i++){
        float x=i-640,y=j-360;
        if(fabsf(x)>side||fabsf(y)>side)continue;
        float rad=hypotf(x,y);
        int X=640+(x*c+y*s)/size,Y=360+(y*c-x*s)/size;
        Vec col=(X>=0&&X<W&&Y>=0&&Y<H)?cosmos[Y][X]:(Vec){1,3,8};
        float vignette=1-.72f*ramp(hypotf(X-640,Y-360),240,365);
        float shade=1-.68f*windowed(t,10.6f,15.7f,1.3f)*expf(-rad*rad/44000);
        pixels[j][i]=mix3(pixels[j][i],times(col,vignette*shade),open);
    }
    if(t>=10&&t<16){
        clearOverlay();
        words(@"What if?",640,360,58,ivory,windowed(t,11,15.4f,1.2f));
        paintOverlay();
    }
}
static Vec nodes[6][6];
static Vec coords[6][6];
static void rotatePair(float *x,float *y,float a){
    float old=*x;
    *x=old*cosf(a)-*y*sinf(a);
    *y=old*sinf(a)+*y*cosf(a);
}
static const float coreRadius=3.f/7;
static Vec swingPoint(Vec p,float angle){
    if(!angle)return p;
    p.z+=1;
    rotatePair(&p.z,&p.x,angle);
    p.z-=1;
    return p;
}
static float swingAngle(float s){
    if(s<=0 || s>=7)return 0;
    // First contact when r cos(a) + (1+r) sin(a) reaches the side x=1.
    float r=coreRadius;
    float limit=asinf(1/hypotf(r,1+r))-atan2f(r,1+r);
    if(s<1.6f)return limit*(1-cosf(M_PI_2*s/1.6f));
    if(s<3.6f)return limit*(1-(s-1.6f));
    float u=s-3.6f;
    return -limit*expf(-1.05f*u)*cosf(2.7f*u)*(1-ramp(u,2,3.4f));
}
static void productPoints(float t,float angle){
    float split=ramp(t,62,68);
    float turn=2*M_PI*ramp(t,27,39);
    float p[6][2]={{-1,-1},{0,-1},{1,-1},{1,1},{0,1},{-1,1}};
    for(int j=0;j<6;j++){
        float a=(j-2.5f)*M_PI/3;
        p[j][0]=lerpPos(p[j][0],cosf(a),split);
        p[j][1]=lerpPos(p[j][1],sinf(a),split);
    }
    for(int i=0;i<6;i++)for(int j=0;j<6;j++){
        float x=p[i][0],y=p[i][1],z=p[j][0],w=p[j][1];
        rotatePair(&x,&w,turn);
        rotatePair(&y,&z,.58f*sinf(turn));
        rotatePair(&x,&y,turn);
        coords[i][j]=times((Vec){x,y,z},1.5f/(2.5f-w));
        if(w<0 && angle)coords[i][j]=swingPoint(coords[i][j],angle);
        nodes[i][j]=project(coords[i][j]);
    }
}
static Vertex corner(Vec p,Vec col){return (Vertex){p,col,0};}
static void pane(Vec a,Vec b,Vec c,Vec d,Vec color){
    Vertex A=corner(a,color),B=corner(b,color),C=corner(c,color),D=corner(d,color);
    triangle(A,B,C);triangle(A,C,D);
}
static void block(float r,float opacity,Vec color,float angle){
    if(opacity<=0)return;
    static Vec saved[H][W];
    memcpy(saved,pixels,sizeof pixels);
    memset(depth,0,sizeof depth);
    Vec q[8];
    for(int i=0;i<8;i++)q[i]=project(swingPoint((Vec){(i&1)?r:-r,(i&2)?r:-r,(i&4)?r:-r},angle));
    for(int k=0;k<3;k++)for(int b=0;b<2;b++){
        int a=b<<k,dx=1<<((k+1)%3),dy=1<<((k+2)%3);
        float shade=k==0?.43f:k==1?.94f:.71f;
        pane(q[a],q[a+dx],q[a+dx+dy],q[a+dy],times(color,shade));
    }
    for(int n=0;n<8;n++)for(int k=1;k<=4;k*=2)if(!(n&k))
        thread3(q[n],q[n+k],mix3(color,silver,.45),1.1);
    for(int j=0;j<H;j++)for(int i=0;i<W;i++)if(depth[j][i]){
        float glint=.12f*(1-(float)j/H)+.04f*cosf((i+j)*.008f);
        add(&pixels[j][i],silver,glint);
        pixels[j][i]=mix3(saved[j][i],pixels[j][i],opacity);
    }
    memset(depth,0,sizeof depth);
}
static Vec seamPoint(float a,float b){
    Vec lo=mix3(coords[2][2],coords[3][2],a);
    Vec hi=mix3(coords[2][3],coords[3][3],a);
    return mix3(lo,hi,b);
}
#include "tube.h"
#include "waves.h"
#include "rounding.h"
static void seamFace(float t){
    if(t>=90){waves(t-90);return;}
    float reveal=ramp(t,56,61)*(1-ramp(t,61,64)),macro=ramp(t,73,86);
    if(reveal<=0)return;
    Vec a=project(seamPoint(0,0)),b=project(seamPoint(1,0));
    Vec c=project(seamPoint(1,reveal)),d=project(seamPoint(0,reveal));
    pane(a,b,c,d,(Vec){16,54,77});
    memset(depth,0,sizeof depth);
    for(int k=0;k<=24;k++){
        float u=k/24.f;
        thread3(project(seamPoint(u,0)),project(seamPoint(u,reveal)),times(sea,.32),.6f);
        if(k%2==0 && u<=reveal)
            thread3(project(seamPoint(0,u)),project(seamPoint(1,u)),times(honey,.45),.6f);
    }
    thread3(a,b,sea,1.3);thread3(b,c,honey,1.3);
    thread3(c,d,sea,1.3);thread3(d,a,honey,1.3);
    for(int i=0;i<=24;i++)for(int j=0;j<=12;j++){
        if(j/12.f>reveal)continue;
        Vec p=project(seamPoint(i/24.f,j/12.f));
        if(!p.z)continue;
        float radius=fmaxf(1.45f,p.z*focal*.0077f);
        bead((Vertex){p,{0},radius},silver,1,.42f*(1-macro));
    }
}
// Illuminate only the struck pane. Keep the orange edge visible through it.
static void impact(float age,float side){
    if(age<-.0001f || age>=.55f)return;
    float r=coreRadius;
    float z=sqrtf(r*r+(1+r)*(1+r)-1)-1;
    float strength=1-ramp(age,0,.55f);
    Vec a=project((Vec){side,-r,z}),b=project((Vec){side,r,z});
    Vec q[4];
    for(int k=0;k<4;k++)
        q[k]=project((Vec){side,(k&1)?1:-1,(k&2)?1:-1});
    static Vec saved[H][W];
    memcpy(saved,pixels,sizeof pixels);
    memset(depth,0,sizeof depth);
    pane(q[0],q[1],q[3],q[2],times(honey,.32f));
    for(int k=0;k<2;k++){
        thread3(q[k],q[k+2],honey,1.8f);
        thread3(q[2*k],q[2*k+1],honey,1.8f);
    }
    thread3(a,b,(Vec){255,239,177},4);
    for(int j=0;j<H;j++)for(int i=0;i<W;i++){
        Vec old=saved[j][i],lit=pixels[j][i];
        if(depth[j][i])add(&lit,old,.85f);
        pixels[j][i]=mix3(old,lit,strength);
    }
    memset(depth,0,sizeof depth);
}
static void contactSpacing(float lens,float elapsed,Vec contact){
    if(lens<=.1f)return;
    float radius=coreRadius/11;
    float appear=ramp(lens,.1f,.44f);
    Vec centers[2];
    for(int row=-5;row<=5;row++)for(int side=0;side<2;side++){
        Vec point=plus(contact,(Vec){(2*side-1)*radius,row*2*radius,0});
        Vec p=project(point);
        if(!row)centers[side]=p;
        float light=row?1-.82f*ramp(lens,.5f,1):1;
        bead((Vertex){p,{0},p.z*focal*radius*appear},side?sea:honey,light,.88f);
    }
    float alpha=windowed(elapsed,2.65f,5.35f,.5f);
    if(alpha<=0)return;
    clearOverlay();
    opacity(alpha);
    float x=centers[0].x,y=centers[0].y,X=centers[1].x;
    float end=lerpPos(x,X,ramp(elapsed,2.65f,3.4f));
    rod(x,y,end,y,7,0x0b1723);
    rod(x,y,end,y,2,ivory);
    for(int i=0;i<2;i++){
        float u=i?end:x;
        disk(u,y,8,0x0b1723);
        disk(u,y,4,ivory);
    }
    words(@"Distance",640,540,32,ivory,alpha);
    words(@"1 pearl diameter",640,582,24,ice,alpha);
    paintOverlay();
}
static void frinka(float t){
    float elapsed=t-56.6f;
    float lens=windowed(elapsed,0,8,2.65f);
    t-=fminf(8,fmaxf(0,elapsed));
    float s=t-55,angle=swingAngle(s);
    t-=fminf(7,fmaxf(0,s));
    // This clock excludes the two earlier impact holds. Return to the
    // original local patch coordinates when the tube reaches the waves.
    if(t>=64 && t<130){
        if(t<94)cornerStudy(t-64);
        else if(t<112){
            float u=t-94;
            if(u>16){float v=(u-16)*.5f;u=16+2*v*(1+v-v*v);}
            again(4+u);
        }else tubeBuild(t-112);
        return;
    }
    if(t>=130)t-=40;

    if(t<22)universe(t);
    if(t<19)return;
    float pose=windowed(t,22,30,3);
    float orbit=ramp(t,39,55);
    float zoom=ramp(t,73,88);
    float yaw=.61f*pose+orbit*(2*M_PI-.38f)-.4054f*zoom;
    float elevation=.43f*pose+.46f*sinf(orbit*M_PI*2)+.18f*orbit*(1-zoom);
    float dist=4.6036f+1.12f*pose+1.8f*windowed(t,27,40,3)+.91f*windowed(t,39,55,3);
    if(t>=64)dist-=1.36f*ramp(t,62,69);
    dist*=expf(-3.26f*zoom)*(1+.43f*ramp(t,90,92));
    Vec aim=times((Vec){.541266f,0,.541266f},ramp(t,73,81));
    Vec contact=swingPoint((Vec){coreRadius,0,coreRadius},swingAngle(1.6f));
    aim=mix3(aim,contact,lens);
    yaw=lerpPos(yaw,2*M_PI,lens);
    elevation*=1-lens;
    focal=800*expf(2.93f*lens);
    Vec dir={sinf(yaw)*cosf(elevation),sinf(elevation),cosf(yaw)*cosf(elevation)};
    camera(plus(aim,times(dir,dist)),aim);
    productPoints(t<64?fminf(t,62):t,angle);
    memset(depth,0,sizeof depth);
    float build=ramp(t,19,22);
    float outer=(1-.94f*ramp(t,25,28)+.94f*windowed(t,42,51,2.5f))*(1-ramp(t,59,62));
    float split=t<64?0:ramp(t,62,68);
    float wire=(1-ramp(t,76,81))*(1-ramp(lens,.4f,.87f));
    if(build>=1&&wire>0){
        for(int i=0;i<6;i++)for(int j=0;j<6;j++){
            bool midI=i==1||i==4,midJ=j==1||j==4;
            Vec p=nodes[i][j];
            Vec a=nodes[(i+1)%6][j],b=nodes[i][(j+1)%6];
            Vec gold=mix3(honey,sea,split);
            if(!midJ||split>0)thread3(p,a,times(j==0||j==2?gold:silver,wire*(midJ?split:1)),1.13);
            if(!midI||split>0)thread3(p,b,times(mix3(silver,honey,split),wire*(midI?split:1)),1.04);
        }
        for(int i=0;i<6;i++)for(int j=0;j<6;j++){
            bool mid=i==1||i==4||j==1||j==4;
            float r=(mid?split:1)*wire*5;
            if(r>.5)bead((Vertex){nodes[i][j],{0},r},silver,1.3f,.35f);
        }
    }
    float inner=ramp(t,52,55)*(1-ramp(t,61,64));
    block(coreRadius,inner*(1-.94f*ramp(lens,.4f,.95f)),(Vec){245,159,73},angle);
    block(1,build*outer*(1-windowed(t,27,39,1.25f)),(Vec){112,164,213},0);
    impact(s-1.6f+.55f*ramp(lens,0,.53f),1);
    impact(s-3.6f,-1);
    contactSpacing(lens,elapsed,contact);
    seamFace(t);
    focal=800;
    if(t>67&&t<75){
        clearOverlay();
        words(@"The Frinkahedron",640,654,36,ivory,windowed(t,67,75,1.5f));
        paintOverlay();
    }
}
