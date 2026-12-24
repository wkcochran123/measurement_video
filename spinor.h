// Two periodic component signals on the double cover, sampled over 4 pi.
// The choice of opposite half-angle modes supplies the spin-1/2 law.
enum { spinN=1024 };
static Vec modes[2][spinN];
static void inverseFFT(Vec *z){
    for(int i=1,j=0;i<spinN;i++){
        int bit=spinN/2;
        while(j&bit){j^=bit;bit>>=1;}
        j^=bit;
        if(i<j){Vec tmp=z[i];z[i]=z[j];z[j]=tmp;}
    }
    for(int m=2;m<=spinN;m*=2)for(int i=0;i<spinN;i+=m)
        for(int j=0;j<m/2;j++){
            Vec u=z[i+j],v=z[i+j+m/2];
            rotatePair(&v.x,&v.y,2*M_PI*j/m);
            z[i+j]=plus(u,v);
            z[i+j+m/2]=minus(u,v);
        }
    for(int i=0;i<spinN;i++)z[i]=times(z[i],1.f/spinN);
}
static Vec spinComponent(int side,float turns){
    static bool ready=false;
    if(!ready){
        for(int k=0;k<2;k++){
            modes[k][k?1:spinN-1].x=spinN*sqrtf(.5f);
            inverseFFT(modes[k]);
        }
        ready=true;
    }
    float index=turns*spinN*.5f;
    int n=floorf(index);
    return mix3(modes[side][n%spinN],modes[side][(n+1)%spinN],index-n);
}
static void spinStudy(float t){
    float split=ramp(t,0,3),show=ramp(t,2.6f,5);
    float turns=ramp(t,6,14)+ramp(t,17,25);
    Vec z[2]={spinComponent(0,turns),spinComponent(1,turns)};
    // The physical direction is 2 conjugate(z0) z1.
    float dx=2*dot3(z[0],z[1]),dy=2*cross3(z[0],z[1]).z;
    clearOverlay();
    float px[2],py[2];
    for(int k=0;k<2;k++){
        float x=640+(k?340:-340)*split;
        float y=360;
        unsigned col=k?ice:amber;
        px[k]=x+136*show*sqrtf(2)*z[k].x;
        py[k]=y-136*show*sqrtf(2)*z[k].y;
        opacity(.45f*show);
        ring(x,y,136,1.8,col);
        opacity(show);
        disk(x,y,4,col);
        rod(x,y,px[k],py[k],2.2,col);
        ring(x+136,y,36,1.3,col);
        words(k?@"+θ / 2":@"−θ / 2",x,570,26,col,show);
    }
    opacity(.48f*show);
    ring(640,360,85,1.7,ivory);
    opacity(show);
    float X=640+85*dx,Y=360-85*dy;
    rod(640,360,X,Y,3,ivory);
    disk(640,360,5,ivory);
    rod(X,Y,X-16*dx-8*dy,Y+16*dy-8*dx,3,ivory);
    rod(X,Y,X-16*dx+8*dy,Y+16*dy+8*dx,3,ivory);
    words([NSString stringWithFormat:@"%.0f°",360*turns],640,497,31,ivory,show);
    words(@"Inverse FFT",640,82,36,ivory,windowed(t,0,6,1.1f));
    words(@"Spinor",640,82,36,ivory,ramp(t,5,6.5f));
    words(@"360°    ·    −ψ",640,633,34,ivory,windowed(t,13.6f,17.4f,.65f));
    words(@"720°    ·    ψ",640,633,34,ivory,ramp(t,24.6f,25.4f));
    paintOverlay();
    for(int k=0;k<2;k++){
        if(k && !split)continue;
        bead((Vertex){{px[k],py[k],1},{0},110-41*split-40*show},
             mix3(honey,k?sea:honey,split),1,1.25f);
    }
}
