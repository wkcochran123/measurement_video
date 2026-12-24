// The rightmost bead of the ten-bead row is the origin of the forward track.
// Grid units here are identical to surfacePoint(u,v,0,0,0).
enum { column=53, startColumn=44 };
static float spacing(void){return 2*M_PI*minor/NY;}
static Vec pointOnSheet(int i,int j){
    return surfacePoint(M_PI*(2.f*i/NX-1),M_PI*(2.f*j/NY-1),0,0,0);
}
static void counter(int count){
    clearOverlay();
    CGContextSetRGBFillColor(dial,.018,.033,.056,.85);
    CGContextFillRect(dial,CGRectMake(36,605,168,73));
    rod(37,605,37,678,3,ice);
    words(@"Y",77,642,25,ice,1);
    words([NSString stringWithFormat:@"%02d",count],148,641,38,ivory,1);
    paintOverlay();
}

// The front of a bead has a circular window. Its near lip projects faster
// than its equator. Once the eye passes the lip there is no front cap.
static void solidPoint(float cx,float cy,float r){
    for(int j=fmaxf(0,cy-r-1);j<=cy+r+1&&j<H;j++)
    for(int i=fmaxf(0,cx-r-1);i<=cx+r+1&&i<W;i++){
        float x=(i-cx)/r,y=(j-cy)/r,q=x*x+y*y;
        float cover=fminf(1,.5f+r*(1-sqrtf(q)));
        if(cover>0)pixels[j][i]=mix3(pixels[j][i],pearl(x,y,sqrtf(fmaxf(0,1-q))),cover);
    }
}
static void throughBead(float cx,float cy,float r,float window){
    if(cx+r<0||cx-r>=W||cy+r<0||cy-r>=H||r<.2f)return;
    if(r<12||window<=0){solidPoint(cx,cy,r);return;}
    float near=1-r/focal;
    float aperture=near>0?window*r*.30f/near:1e6f;
    // The interior is a physical cross-section with a clear path down its middle.
    if(r<15000){
        float unit=r*.52f/296;
        for(int side=-1;side<=1;side+=2){
            float x=cx+side*280*unit;
            Vec tint=side>0?(Vec){83,185,255}:(Vec){250,169,71};
            for(int col=-1;col<=1;col+=2){
                float four=x+col*125*unit;
                for(int row=-1;row<=1;row+=2){
                    float y=cy+row*61*unit;
                    for(int m=-1;m<=1;m+=2)solidPoint(four+24.5f*m*unit,y,20*unit);
                    shell(four,y,51*unit,tint,1);
                }
                shell(four,cy,119*unit,tint,1);
            }
            shell(x,cy,257*unit,tint,1);
        }
    }
    if(near<=0)return;
    for(int j=fmaxf(0,cy-r-1);j<=cy+r+1&&j<H;j++)
    for(int i=fmaxf(0,cx-r-1);i<=cx+r+1&&i<W;i++){
        float x=(i-cx)/r,y=(j-cy)/r,rho=sqrtf(x*x+y*y);
        float edge=(1-rho)*r;
        if(edge<-.5f)continue;
        float lip=rho*r-aperture;
        float a=fminf(1,edge+.5f)*fminf(1,fmaxf(0,lip+.5f));
        Vec lit=pearl(x,y,sqrtf(fmaxf(0,1-rho*rho)));
        pixels[j][i]=mix3(pixels[j][i],lit,a);
    }
    if(aperture<r) shell(cx,cy,aperture,(Vec){144,206,255},1);
    shell(cx,cy,r,(Vec){155,184,215},fminf(1,r/focal));
}

static void passage(float t){
    float step=spacing(), start=532/4.74f, radius=step*R/532;
    float first=lerpPos(129+9*start,640,ramp(t,.7f,3.5f));
    float advance=fmaxf(0,t-7);
    // Ease in from the original end-of-row framing, then cross one center
    // every four seconds before coming to rest in the space between beads.
    float travel=advance<21?advance*.25f:5.25f+.25f*(advance-21)-.0625f*(advance-21)*(advance-21);
    if(advance>=23)travel=5.5f;
    float d=focal/start;
    float h=fmaxf(0,fminf(1,(t-3.5f)/3.5f));
    float pos=-d+(d-1)*h*h*(3-2*h)+.875f*h*h*(1-h)+travel;
    float rise=ramp(t,30,40);
    Vec base=pointOnSheet(column,0);
    Vec target=plus(base,(Vec){0,5*step,0});
    float pitch=M_PI_2*ramp(t,30,39.9f);
    float yaw=-.50f*sinf(M_PI*rise);
    float dist=step*(5-pos);
    if(t>=30){
        dist*=powf(12.6f/(.5f*step),rise);
        target=mix3(target,(Vec){0},ramp(t,36,40));
    }
    forward=(Vec){cosf(pitch)*sinf(yaw),cosf(pitch)*cosf(yaw),-sinf(pitch)};
    across=(Vec){cosf(yaw),-sinf(yaw),0};
    vertical=cross3(across,forward);
    eye=minus(target,times(forward,dist));
    eye.x+=(640-first)*step/start;
    memset(depth,0,sizeof depth);
    float spread=ramp(t,30,40);
    for(int i=0;i<=NX;i++)for(int j=0;j<=NY;j++){
        Vec p=pointOnSheet(i,j),v=minus(p,eye);
        float z=dot3(v,forward);
        Vec screen=z>.0001f?(Vec){640+focal*dot3(v,across)/z,360-focal*dot3(v,vertical)/z,1/z}:(Vec){0};
        bool track=(j==0&&i>=startColumn&&i<=column)||(i==column&&j<=5);
        float extent=fmaxf(abs(i-column)/54.f,abs(j-5)/36.f);
        float growth=track?1:ramp(spread,extent*.83f,extent*.83f+.15f);
        grid[i][j]=(Vertex){screen,{0},growth*radius*screen.z*focal};
    }
    if(t>30){
        for(int i=0;i<=NX;i++)for(int j=0;j<=NY;j++){
            Vertex a=grid[i][j];
            if(a.radius<.5f)continue;
            if(i<NX&&grid[i+1][j].radius>.5f){
                bool trace=j==0&&i>=startColumn&&i<column;
                thread3(a.screen,grid[i+1][j].screen,trace?honey:times(silver,.25f),trace?1.7f:.5f);
            }
            if(j<NY&&grid[i][j+1].radius>.5f){
                bool trace=i==column&&j<5;
                thread3(a.screen,grid[i][j+1].screen,trace?sea:times(sea,.45f),trace?1.7f:.5f);
            }
        }
    }
    for(int j=NY;j>=0;j--)for(int i=NX;i>=0;i--){
        Vertex a=grid[i][j];
        if(a.radius<=0)continue;
        if(t<3.5f && j>0)continue;
        if(i==column&&j<=5){
            throughBead(a.screen.x,a.screen.y,a.radius,ramp(t,3.6f,6));
        }else if(a.radius<800){
            solidPoint(a.screen.x,a.screen.y,a.radius);
        }
    }
    if(t>34.5f){
        clearOverlay();
        for(int k=0;k<=14;k++){
            int i=startColumn+(k<9?k:9),j=k>9?k-9:0;
            Vertex a=grid[i][j];
            if(a.screen.z>0)ring(a.screen.x,a.screen.y,a.radius+1.5,2,k<=9?amber:ice);
        }
        paintOverlay();
    }
    if(t>=3.5f)counter(fmaxf(0,1+floorf(pos+.00001f)));
}
