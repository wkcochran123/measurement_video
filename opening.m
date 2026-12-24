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
static unsigned char channel(float x){return fminf(255,x);}
static void frame(float t,CVPixelBufferRef buf){
    memset(pixels,0,sizeof pixels);
    if(t>=10)counting(t-10);
    else {
        float appear=ease((t-1)/1.4),grain=ease((t-3.4)/.85)*(1-ease((t-7.25)/.95));
        float u=ease((t-3.95)/3.65);
        if(grain>0)scatter(u,grain);
        if(t<5)sphere(W/2,appear*(1-grain));
        else for(int side=-1;side<=1;side+=2)sphere(W/2+side*266,1-grain);
    }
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
int main(void){ @autoreleasepool {
    for(int k=0;k<N;k++){
        double y=2*(k+.5)/N-1,r=sqrt(1-y*y),a=k*2.399963229728653;
        points[k]=(Vec){r*cos(a),y,r*sin(a)};
        // Each side gets a dense half-sample. Split each into three winding bands.
        double phase=a+4*y+0.6*sin(6*y);
        group[k]=2*(int)floor(3*(phase/(2*M_PI)-floor(phase/(2*M_PI))))+k%2;
    }
    NSURL *url=[NSURL fileURLWithPath:@"renders/counting.mp4"];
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
    for(int i=0;i<31*FPS;i++) @autoreleasepool {
        while(!input.readyForMoreMediaData){
            if(writer.error){NSLog(@"%@",writer.error);return 1;}
            [NSThread sleepForTimeInterval:.005];
        }
        CVPixelBufferRef buf=NULL;
        if(CVPixelBufferPoolCreatePixelBuffer(NULL,adapter.pixelBufferPool,&buf))return 1;
        frame((float)i/FPS,buf);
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
