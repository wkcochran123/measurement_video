// INSTRUCTIONS, Card 1 §§2.1–2.3. K = P6 × P6. In the w=0 section
// the sightline (0,0,z,0) exits K through z=cos(pi/6). Keep this test
// in the original coordinates, independent of the projection below.
static const float apothem=.866025404f;
static float retreat(float t){
    return .36f+2*(apothem-.36f)*ramp(t,16,26)+3.9f*ramp(t,21,29);
}
static void sharedWall(float gap){
    // Looking back at the face just crossed. Trace a hexagonal gauge
    // on the wall in face coordinates, so its scale follows perspective.
    if(gap<0 || gap>2.6f)return;
    float pitch=gap/focal;
    float alpha=1-ramp(gap,1.1f,2.6f);
    for(int j=0;j<H;j++)for(int i=0;i<W;i++){
        float x=abs(i-640)*pitch,y=abs(j-360)*pitch;
        float h=fmaxf(x,.5f*x+apothem*y);
        if(h>apothem)continue;
        float g=h*12/apothem;
        float line=1-ramp(fabsf(g-roundf(g)),.006f,.016f+pitch*15);
        float mask=alpha*ramp(gap,.004f,.09f);
        add(&pixels[j][i],sea,mask*(.068f+.35f*line));
    }
}
static void enclosure(float t){
    skyMap();
    memset(depth,0,sizeof depth);
    float z=retreat(t),gap=z-apothem;
    float unfold=ramp(t,27,32),square=ramp(t,34,38);
    float orbit=windowed(t,25,37,4);
    float yaw=.63f*orbit,pitch=.34f*orbit;
    float dist=lerpPos(.6f*z,4.6036f,square);
    Vec dir={sinf(yaw)*cosf(pitch),sinf(pitch),cosf(yaw)*cosf(pitch)};
    camera(times(dir,dist),(Vec){0});
    // A fixed galaxy at the center. The eye starts between it and
    // the outward face. The field of stars recedes with the same eye.
    float scale=.36f/z;
    float stars=1-ramp(t,32,37);
    float flash=1-ramp(fabsf(gap),0,.105f);
    for(int j=0;j<H;j++)for(int i=0;i<W;i++){
        float x=(i-640)/scale,y=(j-360)/scale;
        int X=640+x,Y=360+y;
        Vec col={0};
        if(X>=0&&X<W&&Y>=0&&Y<H){
            float d=hypotf(x,y);
            col=times(cosmos[Y][X],stars*(1-.72f*ramp(d,240,365))*(1-ramp(d,320,390)*ramp(t,16,18)));
        }
        pixels[j][i]=col;
    }
    Vec q[6][6];
    // Start with the hexagonal prism of the central slice. Reveal the
    // fourth coordinate of each vertex, then recover the square product.
    productPoints(68-6*ramp(t,34,38),0);
    for(int i=0;i<6;i++)for(int j=0;j<6;j++){
        float a=(i-2.5f)*M_PI/3,b=(j-2.5f)*M_PI/3;
        float w=unfold*sinf(b);
        Vec p=times((Vec){cosf(a),sinf(a),cosf(b)},1.5f/(2.5f-w));
        q[i][j]=project(square>0?coords[i][j]:p);
    }
    float visible=ramp(t,16,18.5f);
    if(t<27)sharedWall(gap);
    for(int i=0;i<6;i++)for(int j=0;j<6;j++){
        Vec p=q[i][j],next=q[(i+1)%6][j],along=q[i][(j+1)%6];
        bool mid=j==1||j==4;
        float bright=(j==2||j==3)?1:.55f;
        if(!mid || unfold>0)
            thread3(p,next,times(sea,visible*bright*(mid?unfold:1)),1.4f);
        thread3(p,along,times(honey,visible*(j==2||j==5?unfold:.85f)),1.35f);
        // Clip the longitudinal ribs when the eye is still inside.
        if(t<27 && p.z && !along.z){
            Vec d=minus(p,(Vec){640,360,p.z});
            thread3(p,plus(p,times(d,4)),times(honey,.85f*visible),1.35f);
        }
        if(t<27 && !p.z && along.z){
            Vec d=minus(along,(Vec){640,360,along.z});
            thread3(along,plus(along,times(d,4)),times(honey,.85f*visible),1.35f);
        }
    }
    for(int i=0;i<6;i++)for(int j=0;j<6;j++){
        bool mid=j==1||j==4;
        float r=(mid?unfold:1)*visible*5;
        if(r>.3f)bead((Vertex){q[i][j],{0},r},silver,1.2f,.5f);
    }
    if(flash>0)for(int j=0;j<H;j++)for(int i=0;i<W;i++){
        float glow=ramp(hypotf(i-640,j-360),60,710);
        add(&pixels[j][i],mix3(honey,sea,ramp(gap,-.07f,.07f)),flash*(.1f+.39f*glow));
    }
    block(1,ramp(t,36.3f,38),(Vec){112,164,213},0);
    // Quiet the frame edge under the time and projection captions.
    float caption=windowed(t,16,34.5f,1)*(1-flash);
    for(int j=568;j<H;j++)for(int i=0;i<340;i++){
        float a=caption*(1-ramp(hypotf(i-130,(j-638)*2.5f),75,174));
        pixels[j][i]=times(pixels[j][i],1-.92f*a);
    }
    clearOverlay();
    float inside=1-ramp(gap,-.095f,0);
    float outside=ramp(gap,0,.095f);
    words(@"Now",126,638,38,amber,inside*ramp(t,16,17.5f));
    words(@"Later",126,638,38,ice,outside*(1-ramp(t,24,25)));
    words(@"3D section",152,638,27,ivory,windowed(t,24.8f,27.8f,.65f));
    words(@"4D projection",152,638,27,ivory,windowed(t,28,34.5f,.9f));
    paintOverlay();
}
