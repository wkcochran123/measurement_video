// Parameter rectangle: u runs along the tube and v runs around its rim.
// The first bend preserves arc length across the sheet. The second
// preserves the centerline length while the inside and outside stretch.
enum { NX=96, NY=40 };
static const float minor=1.06f, major=2.544f;
static Vec plus(Vec a,Vec b){return (Vec){a.x+b.x,a.y+b.y,a.z+b.z};}
static Vec times(Vec a,float n){return (Vec){n*a.x,n*a.y,n*a.z};}
static Vec minus(Vec a,Vec b){return plus(a,times(b,-1));}
static Vec mix3(Vec a,Vec b,float u){return plus(times(a,1-u),times(b,u));}
static float dot3(Vec a,Vec b){return a.x*b.x+a.y*b.y+a.z*b.z;}
static Vec cross3(Vec a,Vec b){return (Vec){a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
static Vec unit3(Vec a){return times(a,1/sqrtf(dot3(a,a)+1e-14f));}
static float ramp(float t,float a,float b){return ease((t-a)/(b-a));}
typedef struct {Vec screen,light;float radius;} Vertex;
static Vertex grid[NX+1][NY+1];
static float depth[H][W];
static Vec eye,forward,across,vertical;
static const Vec sea={59,163,228},honey={255,181,83},silver={196,224,255};
static const float focal=800;
static void camera(Vec pos,Vec target){
    eye=pos;forward=unit3(minus(target,pos));
    across=unit3(cross3(forward,(Vec){0,1,0}));
    vertical=cross3(across,forward);
}
static Vec project(Vec p){
    Vec d=minus(p,eye);
    float z=dot3(d,forward),inv=1/fmaxf(.06f,z);
    return (Vec){640+focal*inv*dot3(d,across),360-focal*inv*dot3(d,vertical),z>.06f?inv:0};
}
static void triangle(Vertex A,Vertex B,Vertex C){
    Vec a=A.screen,b=B.screen,c=C.screen;
    if(!a.z||!b.z||!c.z)return;
    int l=fmaxf(0,ceilf(fminf(a.x,fminf(b.x,c.x))));
    int r=fminf(W-1,fmaxf(a.x,fmaxf(b.x,c.x)));
    int top=fmaxf(0,ceilf(fminf(a.y,fminf(b.y,c.y))));
    int bot=fminf(H-1,fmaxf(a.y,fmaxf(b.y,c.y)));
    if(l>r||top>bot)return;
    Vec u=minus(b,a),v=minus(c,a);
    float det=u.x*v.y-u.y*v.x;
    if(fabsf(det)<1e-6f)return;
    float inv=1/det;
    for(int j=top;j<=bot;j++)for(int i=l;i<=r;i++){
        float s=((i-a.x)*v.y-(j-a.y)*v.x)*inv;
        float t=(u.x*(j-a.y)-u.y*(i-a.x))*inv;
        if(s<-.0001f||t<-.0001f||s+t>1.0001f)continue;
        float w=1-s-t,z=w*a.z+s*b.z+t*c.z;
        if(z<depth[j][i])continue;
        depth[j][i]=z;
        pixels[j][i]=plus(times(A.light,w),plus(times(B.light,s),times(C.light,t)));
    }
}
// Antialiased projected threads with a small surface depth bias.
static void thread3(Vec a,Vec b,Vec color,float width){
    if(!a.z||!b.z)return;
    Vec d=minus(b,a);
    float inv=1/(d.x*d.x+d.y*d.y+.0001f);
    int n=ceilf(fmaxf(fabsf(d.x),fabsf(d.y)));
    if(n<1)return;
    if(fminf(a.x,b.x)>W+6||fmaxf(a.x,b.x)<-6||fminf(a.y,b.y)>H+6||fmaxf(a.y,b.y)<-6)return;
    int R=ceilf(width+.5f);
    bool horizontal=fabsf(d.x)>fabsf(d.y);
    for(int k=0;k<=n;k++){
        float u=(float)k/n;
        int x=roundf(a.x+d.x*u),y=roundf(a.y+d.y*u);
        for(int m=-R;m<=R;m++){
            int i=x+(horizontal?0:m),j=y+(horizontal?m:0);
            if(i<0||j<0||i>=W||j>=H)continue;
            float t=fmaxf(0,fminf(1,((i-a.x)*d.x+(j-a.y)*d.y)*inv));
            if((a.z+t*d.z)*1.015f<depth[j][i])continue;
            float dx=i-a.x-t*d.x,dy=j-a.y-t*d.y;
            float alpha=fminf(1,width+.5f-sqrtf(dx*dx+dy*dy));
            if(alpha>0)pixels[j][i]=mix3(pixels[j][i],color,alpha);
        }
    }
}
static void bead(Vertex v,Vec color,float brightness,float tint){
    Vec a=v.screen;
    if(!a.z)return;
    float r=v.radius;
    for(int j=fmaxf(0,a.y-r-1);j<=a.y+r+1&&j<H;j++)
    for(int i=fmaxf(0,a.x-r-1);i<=a.x+r+1&&i<W;i++){
        float x=(i-a.x)/r,y=(j-a.y)/r,q=x*x+y*y;
        if(q>1.8f||a.z*1.09f<depth[j][i])continue;
        float cover=fminf(1,.5f+r*(1-sqrtf(q)));
        if(cover<=0)continue;
        float z=sqrtf(fmaxf(0,1-q));
        Vec c=mix3(pearl(x,y,z),color,.48f*tint);
        pixels[j][i]=mix3(pixels[j][i],times(c,brightness),cover);
    }
}
static Vec surfacePoint(float u,float v,float t,float roll,float bend){
    float y=v*minor,z=0;
    if(roll>.0001f){
        y=minor*sinf(v*roll)/roll;
        z=-minor*((cosf(v*roll)-1)/roll+roll);
    }
    float x=major*u;
    float wave=ramp(t,5,7)*(1-ramp(t,10,14));
    z+=wave*(.46f*sinf(1.72f*x+.94f*y-3*t)+.17f*cosf(2*y-1.8f*t));
    if(bend>.0001f){
        float R=major/bend,angle=u*bend;
        x=(R+y)*sinf(angle);
        y=(R+y)*cosf(angle)-R*.5f*(1+cosf(M_PI*bend));
    }
    return (Vec){x,y,z};
}
static void surfaceCamera(float t){
    if(t>=60){
        float turn=ramp(t,60,64.8f);
        float a=-.57f*(1-turn),b=.62f*(1-turn);
        // Approach the middle of a lattice cell on the near side of the tube.
        float u=-34.5f*2*M_PI/NX, radius=major+minor*sinf(M_PI/NY);
        Vec aim=times((Vec){sinf(u),cosf(u),0},radius*turn);
        float travel=ramp(t,60,71);
        float distance=10.8f*expf(-2.1f*travel)-1.23f*travel;
        Vec direction={cosf(b)*sinf(a),-sinf(b),cosf(b)*cosf(a)};
        Vec pos=plus(aim,times(direction,distance));
        camera(pos,minus(pos,direction));
    }else if(t<24){
        float tilt=ramp(t,2.3f,8),enter=ramp(t,17,24);
        float yaw=-.39f*tilt-.44f*ramp(t,11,18);
        yaw=lerpPos(yaw,-M_PI_2,enter);
        float pitch=(.79f*tilt-.38f*ramp(t,10,17))*(1-enter);
        float distance=12.6f+2.5f*tilt-1.1f*enter+1.95f*ramp(t,10,14)*(1-ramp(t,16,20));
        camera(times((Vec){sinf(yaw)*cosf(pitch),-sinf(pitch),cosf(yaw)*cosf(pitch)},distance),(Vec){0});
    }else if(t<33){
        float p=(t-24)/9;
        float x=-14+19.2f*(p*p*(3-2*p));
        float sway=.14f*sinf(M_PI*p)*sinf(2*M_PI*p);
        camera((Vec){x,sway,.08f*sinf(2*M_PI*p)},(Vec){8,0,0});
    }else{
        // Cross the far rim while looking back at its upper lip.
        float pass=ramp(t,33,37),back=ramp(t,36,43);
        Vec pos={5.2f+5.3f*pass,0,.46f*ramp(t,34.6f,36.8f)};
        Vec target={8,0,.99f*ramp(t,33,34.8f)};
        float close=ramp(t,43,53),orbit=ramp(t,52,59);
        float angle=.81f-.68f*close-.7f*orbit;
        float pitch=.45f+.29f*sinf(close*M_PI)-.25f*close+.42f*orbit;
        float radius=15-4.9f*close+.7f*orbit;
        Vec outside=times((Vec){cosf(pitch)*sinf(angle),-sinf(pitch),cosf(pitch)*cosf(angle)},radius);
        camera(mix3(pos,outside,back),times(target,1-back));
    }
}
#include "passage.h"
static void drawSurface(float t,bool farWall){
    float roll=ramp(t,11.5f,19),bend=ramp(t,43,53);
    float seam=ramp(t,9,12)*(1-ramp(t,19,22));
    float rims=ramp(t,18,21)*(1-ramp(t,53,56));
    float lattice=ramp(t,0,3.5f);
    float flight=ramp(t,24,28)*(1-ramp(t,36,41));
    surfaceCamera(t);
    memset(depth,0,sizeof depth);
    for(int i=0;i<=NX;i++)for(int j=0;j<=NY;j++){
        float u=M_PI*(2.f*i/NX-1),v=M_PI*(2.f*j/NY-1);
        Vec p=surfacePoint(u,v,t,roll,bend);
        if(farWall && p.z>0){
            grid[i][j]=(Vertex){0};
            continue;
        }
        Vec du=minus(surfacePoint(u+.002f,v,t,roll,bend),surfacePoint(u-.002f,v,t,roll,bend));
        Vec dv=minus(surfacePoint(u,v+.002f,t,roll,bend),surfacePoint(u,v-.002f,t,roll,bend));
        Vec n=unit3(cross3(du,dv)),view=unit3(minus(eye,p));
        float rim=1-fabsf(dot3(n,view));
        float key=fabsf(dot3(n,(Vec){-.45,.72,.52}));
        float gleam=fabsf(dot3(n,unit3(plus(view,(Vec){-.45,.72,.52}))));
        float light=.17f+.25f*key+.34f*rim*rim+.23f*powf(gleam,22);
        Vec tint=mix3((Vec){18,61,108},(Vec){65,134,175},.5f+.5f*cosf(v));
        Vec s=project(p);
        float pulse=.5f+.5f*cosf(2.2f*p.x-3*t);
        Vec col=times(tint,lattice*light);
        add(&col,(Vec){12,43,72},flight*pulse*.45f);
        float radius=fmaxf(1.1f,s.z*focal*(.04945f-.03145f*ramp(t,0,5)));
        grid[i][j]=(Vertex){s,col,radius};
    }
    for(int i=0;i<NX;i++)for(int j=0;j<NY;j++){
        Vertex a=grid[i][j],b=grid[i+1][j],c=grid[i+1][j+1],d=grid[i][j+1];
        triangle(a,b,d);triangle(b,c,d);
    }
    for(int i=0;i<=NX;i++)for(int j=0;j<=NY;j++){
        Vec a=grid[i][j].screen;
        bool rim=i==0||i==NX,edge=j==0||j==NY;
        float band=rim?rims:0, gold=edge?seam:0;
        float f=flight*.5f+.5f;
        if(i<NX){
            Vec col=times(mix3(times(silver,(j%5==0?.58f:.32f)*f),honey,gold),lattice);
            thread3(a,grid[i+1][j].screen,col,.48f+gold*1.3f);
        }
        if(j<NY){
            Vec col=times(mix3(times(sea,(i%6==0?.83f:.47f)*f),silver,band),lattice);
            thread3(a,grid[i][j+1].screen,col,.52f+band*1.3f);
        }
    }
    for(int i=0;i<=NX;i++)for(int j=0;j<=NY;j++){
        if((roll==1&&j==NY)||(bend==1&&i==NX))continue;
        Vertex a=grid[i][j];
        bool rim=i==0||i==NX,edge=j==0||j==NY;
        float gold=edge?seam:0;
        float bright=rim?rims:0;
        a.radius*=1+.7f*fmaxf(gold,bright);
        Vec color=mix3(i<NX/2?(Vec){255,210,146}:silver,sea,bright);
        if(t<=0)solidPoint(a.screen.x,a.screen.y,a.radius);
        else bead(a,mix3(color,honey,gold),1-.28f*lattice+.47f*gold+.42f*bright,lattice);
    }
    if(t<3){
        clearOverlay();
        for(int k=0;k<=14;k++){
            int i=startColumn+(k<9?k:9),j=k>9?k-9:0;
            Vertex a=grid[i][j];
            ring(a.screen.x,a.screen.y,a.radius+1.5f,2,k<=9?amber:ice);
        }
        paintOverlay();
        counter(5);
    }
}

static float tubeDistance(void){
    return hypotf(hypotf(eye.x,eye.y)-major,eye.z)-minor;
}
static void surface(float t){
    if(t<60){drawSurface(t,false);return;}
    surfaceCamera(t);
    float opacity=ramp(tubeDistance(),.09f,.55f);
    if(opacity>=1){drawSurface(t,false);return;}
    // Let the far wall show through before the near mesh reaches the clip plane.
    drawSurface(t,true);
    if(opacity<=0)return;
    static Vec interior[H][W];
    memcpy(interior,pixels,sizeof pixels);
    drawSurface(t,false);
    for(int j=0;j<H;j++)for(int i=0;i<W;i++)
        pixels[j][i]=mix3(interior[j][i],pixels[j][i],opacity);
}
