#import <AVFoundation/AVFoundation.h>
#include <math.h>

enum { W=1280, H=720, R=158, FPS=30, N=96000 };
typedef struct {float x,y,z;} Vec;
static int group[N];
static Vec points[N], pixels[H][W];
static float ease(float t){
    t=fminf(1,fmaxf(0,t));
    return t*t*t*(10+t*(-15+6*t));
}
static void add(Vec *p,Vec c,float a){
    p->x+=c.x*a; p->y+=c.y*a; p->z+=c.z*a;
}
static Vec pearl(float x,float y,float z){
    float d=fmaxf(0,.19f-.46f*x-.72f*y+.42f*z);
    float rim=powf(1-z,3), shine=powf(fmaxf(0,-.33f*x-.49f*y+.807f*z),36);
    return (Vec){17+177*d+165*rim+60*shine,28+163*d+185*rim+66*shine,51+139*d+205*rim+71*shine};
}
static void sphere(int cx,float alpha){
    for(int j=-R;j<=R;j++) for(int i=-R;i<=R;i++){
        float x=(float)i/R,y=(float)j/R,r=hypotf(x,y);
        if(r>1)continue;
        add(&pixels[H/2+j][cx+i],pearl(x,y,sqrtf(fmaxf(0,1-r*r))),alpha*fminf(1,(1-r)*R));
    }
}
static void band(int g,int half,float dx,float dy,float c,float s,float opacity){
    for(int k=0;k<N;k++){
        if(group[k]!=g || (half && (k/2%2 ? 1 : -1)!=half))continue;
        Vec p=points[k];
        float x=p.x*c-p.z*s,z=p.x*s+p.z*c,y=p.y;
        float X=W/2+dx+R*x,Y=H/2+dy+R*y;
        int i=X,j=Y;
        Vec col=pearl(x,y,fabsf(z));
        float f=opacity*(z<0?.22:1.5)*(.35+.65*fabsf(z));
        for(int b=-1;b<=2;b++) for(int l=-1;l<=2;l++){
            float m=i+l-X,n=j+b-Y;
            add(&pixels[j+b][i+l],col,f*fmaxf(0,1-.48f*(m*m+n*n)));
        }
    }
}

// Six interleaved samples of the same sphere. Each group moves rigidly.
static void scatter(float u,float opacity){
    for(int g=0;g<6;g++){
        int side=g%2?1:-1;
        float a=g/2*2*M_PI/3+.4, arc=sinf(M_PI*u);
        float dx=side*(266*u+84*arc*cosf(a)),dy=159*arc*sinf(a);
        float angle=side*u*(2.5+g/2*1.25),c=cosf(angle),s=sinf(angle);
        band(g,0,dx,dy,c,s,opacity);
    }
}
// Routes -1 and +1 borrow from one parent. Route 0 takes
// complementary samples from both, with the same final orientation.
static void third(float t,int route){
    float u=ease((t-.35f)/2.65f);
    float grain=ease(t/.65f)*(1-ease((t-2.8f)/.7f));
    float arc=sinf(M_PI*u);
    for(int side=-1;side<=1;side+=2){
        int origin=side*414;
        if(route && route!=side){
            sphere(W/2+origin,1);
            continue;
        }
        sphere(W/2+origin,1-grain);
        if(!grain)continue;
        for(int g=0;g<6;g++){
            int moving=g%2;
            float angle=(g/2+1)*2*M_PI*u;
            float dx=origin*(1-moving*u);
            float dy=arc*(g/2-1)*(moving?136:34);
            if(!route && moving){
                // One half of each winding band comes from each side.
                band(g,-side,origin,0,1,0,grain);
                dy+=side*38*arc;
            }
            band(g,(!route && moving)?side:0,dx,dy,cosf(angle),sinf(angle),grain);
        }
    }
    if(t>2.8f)sphere(W/2,1-grain);
}
static void counting(float t){
    if(t<2){
        int offset=266+roundf(148*ease(t/1.65f));
        sphere(W/2-offset,1);
        sphere(W/2+offset,1);
        return;
    }
    t-=2;
    if(t>=13){third(t-13,0);return;}
    int route=t<6.5f?-1:1;
    float local=fmodf(t,6.5f);
    // Hold the result, then run the exact motion back to the pair.
    third(fminf(local,(6-local)*2),route);
}
// World coordinates are in orb spacings. The camera tracks the growing row.
static void orbAt(float cx,float cy,float radius,float alpha){
    int reach=ceilf(radius+1);
    for(int j=-reach;j<=reach;j++){
        if(roundf(cy)+j<0 || roundf(cy)+j>=H)continue;
        for(int i=fmaxf(0,floorf(cx)-reach);i<=cx+reach && i<W;i++){
            float x=(i-cx)/radius,y=j/radius,r=hypotf(x,y);
            float cover=fminf(1,.5f+radius*(1-r));
            if(cover<=0)continue;
            add(&pixels[(int)roundf(cy)+j][i],pearl(x,y,sqrtf(fmaxf(0,1-r*r))),alpha*cover);
        }
    }
}

// Send alternating points of each winding band from each parent.
// The two paths pass on opposite sides of the row.
static void flight(int side,float from,float to,float radius,float u,float alpha,float startY,float endY,float bend){
    float arc=sinf(M_PI*u);
    float center=from+(to-from)*u;
    for(int g=1;g<6;g+=2){
        float theta=side*(g/2+1)*2*M_PI*u;
        float c=cosf(theta),s=sinf(theta);
        float lift=side*arc*fminf(340-radius,radius*((side<0?1.97f:1.12f)+.38f*(g/2-1)));
        for(int k=side<0?1:3;k<N;k+=4){
            if(group[k]!=g)continue;
            Vec p=points[k];
            float x=p.x*c-p.z*s,z=p.x*s+p.z*c;
            float X=center+radius*x,Y=startY+(endY-startY)*u+bend*lift+radius*p.y;
            int i=floorf(X),j=floorf(Y);
            if(i<0||i>=W-1||j<0||j>=H-1)continue;
            Vec col=pearl(x,p.y,fabsf(z));
            float weight=alpha*(z<0?.3f:3.8f)*(.4f+.6f*fabsf(z))*radius*radius/(R*R);
            for(int b=0;b<2;b++)for(int l=0;l<2;l++)
                add(&pixels[j+b][i+l],col,weight*(1-fabsf(X-i-l))*(1-fabsf(Y-j-b)));
        }
    }
}
static void lineShot(float t){
    float clock=fminf(t,19);
    if(clock<1)clock=clock*clock*(2-clock);
    if(clock>17){
        float v=(clock-17)/2;
        clock=17+2*v*(1+v-v*v);
    }
    float steps=expm1f(.21f*clock+.009f*clock*clock);
    int n=3+(int)steps;
    float phase=steps-floorf(steps);
    float span=2+steps;
    float lead=.65f*ease(clock/1.85f);
    float pitch=1144/(span+lead+316.f/414);
    float first=(W-pitch*(span+lead))/2, radius=pitch*R/414;
    // Below pixel resolution integrate the row into a continuous stroke.
    float line=ease((10-pitch)/8);
    if(line<1){
        float grain=ease(phase/.19f)*(1-ease((phase-.74f)/.20f));
        for(int i=0;i<n;i++){
            float strength=i>=n-2?1-.38f*grain:1;
            orbAt(first+i*pitch,H/2,radius,strength*(1-line));
        }
        float target=first+n*pitch;
        if(grain>0){
            float u=ease((phase-.12f)/.69f);
            for(int side=-1;side<=1;side+=2)
                flight(side,target-(side<0?2:1)*pitch,target,radius,u,grain*(1-line),H/2,H/2,1);
        }
        if(phase>.74f)orbAt(target,H/2,radius,(1-grain)*(1-line));
    }
    if(line>0){
        float margin=first*(1-ease((t-17)/2));
        for(int i=0;i<W;i++){
            float a=line*ease((fminf(i,W-1-i)+1-margin)/2);
            for(int j=-2;j<=2;j++)
                add(&pixels[H/2+j][i],(Vec){207,217,237},a*expf(-.54f*j*j));
        }
    }
}
#include "curves.h"
#include "spectrum.h"
#include "clock.h"
#include "study.h"
static void openingTransform(float t){
    float appear=ease((t-1)/1.4),grain=ease((t-3.4)/.85)*(1-ease((t-7.25)/.95));
    float u=ease((t-3.95)/3.65);
    if(grain>0)scatter(u,grain);
    if(t<5)sphere(W/2,appear*(1-grain));
    else for(int side=-1;side<=1;side+=2)sphere(W/2+side*266,1-grain);
}
#include "groups.h"
#include "surface.h"
#include "frinka.h"
#include "field.h"
#include "rite.h"
#include "sphereRite.h"
#include "foucault.h"
#include "shells.h"
#include "storyboard/animatic.h"
static unsigned char channel(float x){return fminf(255,x);}
static void frame(float t,CVPixelBufferRef buf,BOOL loop){
    memset(pixels,0,sizeof pixels);
    if(board)boardFrame(t);
    else if(t>=938)shells(t-938);
    else if(t>=866)foucault(t-866);
    else if(t>=828)sphereRite(t-828);
    else if(t>=782)rite(t-782);
    else if(loop)dive(t,0);
    else if(t>=736)returnToCounting(t-736);
    else if(t>=415)frinka(t-415);
    else if(t>=355)surface(t-355);
    else if(t>=315)passage(t-315);
    else if(t>=293)again(t-293);
    else if(t>=266)groups(t-266);
    else if(t>=218)observation(t-218);
    else if(t>=187)clockShot(t-156);
    else if(t>=171)complement(t-171);
    else if(t>=140)clockShot(t-140);
    else if(t>=116)spectrumShot(t-116);
    else if(t>=92)thirds(t-92);
    else if(t>=72)bending(t-72);
    else if(t>=66)lineShot(20-8*powf(sinf(M_PI*(t-66)/6),2));
    else if(t>=45)lineShot(t-45);
    else if(t>=31)units(t-31);
    else if(t>=10)counting(t-10);
    else openingTransform(t);
    CVPixelBufferLockBaseAddress(buf,0);
    for(int j=0;j<H;j++){
        unsigned char *row=CVPixelBufferGetBaseAddress(buf)+j*CVPixelBufferGetBytesPerRow(buf);
        for(int i=0;i<W;i++){
            Vec p=pixels[j][i];
            row[4*i]=channel(p.z); row[4*i+1]=channel(p.y); row[4*i+2]=channel(p.x); row[4*i+3]=255;
        }
    }
    CVPixelBufferUnlockBaseAddress(buf,0);
}
int main(int argc,char **argv){ @autoreleasepool {
    BOOL clip=argc==4 && strcmp(argv[1],"--clip")==0;
    if(argc>1 && !strcmp(argv[1],"--clip") && !clip)return 2;
    boardPilot=argc==2 && strcmp(argv[1],"--pilot")==0;
    boardLater=argc==2 && strcmp(argv[1],"--later")==0;
    if((clip || boardLater || boardPilot || (argc==2 && strcmp(argv[1],"--storyboard")==0)) && !loadBoard(clip?@(argv[2]):nil)){
        NSLog(@"Run make storyboard to generate the cue sheet.");return 1;
    }
    BOOL loop=argc==2 && strcmp(argv[1],"--loop")==0;
    for(int k=0;k<N;k++){
        double y=2*(k+.5)/N-1,r=sqrt(1-y*y),a=k*2.399963229728653;
        points[k]=(Vec){r*cos(a),y,r*sin(a)};
        // Each side gets a dense half-sample. Split each into three winding bands.
        double phase=a+4*y+0.6*sin(6*y);
        group[k]=2*(int)floor(3*(phase/(2*M_PI)-floor(phase/(2*M_PI))))+k%2;
    }
    BOOL study=argc==2 && strcmp(argv[1],"--surface")==0;
    BOOL track=argc==2 && strcmp(argv[1],"--track")==0;
    BOOL last=argc==2 && strcmp(argv[1],"--frinka")==0;
    BOOL wavesOnly=argc==2 && strcmp(argv[1],"--waves")==0;
    BOOL circlesOnly=argc==2 && strcmp(argv[1],"--circles")==0;
    BOOL fieldOnly=argc==2 && strcmp(argv[1],"--field")==0;
    BOOL tubeOnly=argc==2 && strcmp(argv[1],"--tube")==0;
    BOOL boundaryOnly=argc==2 && strcmp(argv[1],"--boundary")==0;
    BOOL riteOnly=argc==2 && strcmp(argv[1],"--rite")==0;
    BOOL pendOnly=argc==2 && strcmp(argv[1],"--foucault")==0;
    BOOL gauss=argc==2 && strcmp(argv[1],"--gauss")==0;
    BOOL ep4=argc==2 && strcmp(argv[1],"--episode4")==0;
    BOOL sphereOnly=argc==2 && strcmp(argv[1],"--sphere-rite")==0;
    NSURL *url=[NSURL fileURLWithPath:clip?@(argv[3]):boardLater?@"renders/later.mp4":boardPilot?@"renders/Transitions.mp4":board?@"renders/animatic.mp4":loop?@"renders/dive-loop.mp4":study?@"renders/surface.mp4":track?@"renders/two-pairs.mp4":pendOnly?@"renders/foucault.mp4":gauss?@"renders/gauss.mp4":ep4?@"renders/episode4.mp4":sphereOnly?@"renders/sphere-rite.mp4":riteOnly?@"renders/rite-both.mp4":boundaryOnly?@"renders/boundary.mp4":tubeOnly?@"renders/corner-shell.mp4":fieldOnly?@"renders/linked.mp4":circlesOnly?@"renders/planes.mp4":wavesOnly?@"renders/waves-tube.mp4":last?@"renders/frinkahedron-shell.mp4":@"renders/film-shell.mp4"];
    [[NSFileManager defaultManager] removeItemAtURL:url error:NULL];
    NSError *error=nil;
    AVAssetWriter *writer=[[AVAssetWriter alloc] initWithURL:url fileType:AVFileTypeMPEG4 error:&error];
    if(!writer){NSLog(@"%@",error);return 1;}
    AVAssetWriterInput *input=[AVAssetWriterInput assetWriterInputWithMediaType:AVMediaTypeVideo outputSettings:
        @{AVVideoCodecKey:AVVideoCodecTypeH264, AVVideoWidthKey:@(W), AVVideoHeightKey:@(H),
          AVVideoCompressionPropertiesKey:@{AVVideoAverageBitRateKey:@14000000}}];
    AVAssetWriterInputPixelBufferAdaptor *adapter=[AVAssetWriterInputPixelBufferAdaptor
        assetWriterInputPixelBufferAdaptorWithAssetWriterInput:input sourcePixelBufferAttributes:
        @{(id)kCVPixelBufferPixelFormatTypeKey:@(kCVPixelFormatType_32BGRA),(id)kCVPixelBufferWidthKey:@(W),(id)kCVPixelBufferHeightKey:@(H)}];
    [writer addInput:input];
    if(![writer startWriting]){NSLog(@"%@",writer.error);return 1;}
    [writer startSessionAtSourceTime:kCMTimeZero];
    for(int i=0;i<(board?boardDuration:loop?10:study?60:track?46:pendOnly?74:gauss?60:ep4?156:sphereOnly?40:riteOnly?84:boundaryOnly?44:tubeOnly?98:fieldOnly?50:circlesOnly?36:wavesOnly?166:last?321:782)*FPS;i++) @autoreleasepool {
        while(!input.readyForMoreMediaData){
            if(writer.error){NSLog(@"%@",writer.error);return 1;}
            [NSThread sleepForTimeInterval:.005];
        }
        CVPixelBufferRef buf=NULL;
        if(CVPixelBufferPoolCreatePixelBuffer(NULL,adapter.pixelBufferPool,&buf))return 1;
        frame((float)i/FPS+(study?355:track?315:pendOnly?864:gauss?938:ep4?782:sphereOnly?826:riteOnly?782:boundaryOnly?415:tubeOnly?506:fieldOnly?732:circlesOnly?700:wavesOnly?570:last?415:0),buf,loop);
        BOOL ok=[adapter appendPixelBuffer:buf withPresentationTime:CMTimeMake(i,FPS)];
        CVPixelBufferRelease(buf);
        if(!ok){NSLog(@"%@",writer.error);return 1;}
    }
    [input markAsFinished];
    dispatch_semaphore_t done=dispatch_semaphore_create(0);
    [writer finishWritingWithCompletionHandler:^{dispatch_semaphore_signal(done);}];
    dispatch_semaphore_wait(done,DISPATCH_TIME_FOREVER);
    if(writer.error){NSLog(@"%@",writer.error);return 1;}
    return 0;
}}
