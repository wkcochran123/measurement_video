// Material coordinates are columns along the axis and rows around the rim.
// The front row stays fixed when the top and bottom meet at the back.
static Vec tubeSite(float row,float column,float roll,float yaw,float expansion){
    float angle=row*M_PI/12*roll;
    float length=lerpPos(26,57,expansion)*12/M_PI;
    float y=roll>.0001f?length*sinf(angle)/roll:row*lerpPos(26,57,expansion);
    float z=roll>.0001f?length*((cosf(angle)-1)/roll+roll):0;
    float x=column*82;
    return (Vec){640+x*cosf(yaw)-z*sinf(yaw),360-y,1+(x*sinf(yaw)+z*cosf(yaw))/1600};
}
static void tubeBuild(float t){
    memset(depth,0,sizeof depth);
    float roll=ramp(t,7,16),yaw=.54f*ramp(t,6,10)-.13f*ramp(t,14,18);
    float lift=ramp(t,9,17);
    float move=ramp(t,0,3);
    float step=532/4.74f;
    Vec points2[25][13];
    float seen[25][13];
    for(int i=0;i<=24;i++)for(int j=0;j<=12;j++){
        Vec p=tubeSite(i-12,j-6,roll,yaw,lift);
        points2[i][j]=mix3((Vec){129+step*j,360+(12-i)*26,1},p,move);
        float start=2+.11f*abs(i-12)+.32f*fmaxf(0,j-9);
        seen[i][j]=(i==12&&j<10)?1:ramp(t,start,start+1.6f);
    }
    float edges=windowed(t,5,17,1.7f);
    for(int i=0;i<=24;i++)for(int j=0;j<=12;j++){
        Vec p=points2[i][j];
        if(i<24)thread3(p,points2[i+1][j],times(honey,.36f*seen[i][j]*seen[i+1][j]),.64f);
        if(j<12)thread3(p,points2[i][j+1],times(i==0||i==24?mix3(sea,honey,edges):sea,.52f*seen[i][j]*seen[i][j+1]),.75f+edges*(i==0||i==24));
    }
    for(int side=0;side<2;side++)for(int i=0;i<=24;i++)for(int j=0;j<=12;j++){
        Vec p=points2[i][j];
        float facing=cosf((i-12)*M_PI/12*roll);
        if((facing>=0)!=side||seen[i][j]<=0||(i==24&&roll>=1))continue;
        float r=lerpPos(158/4.74f,10,move)+4*lift;
        float light=.14f+.86f*ramp(facing,-.35f,.75f);
        bead((Vertex){p,{0},seen[i][j]*r},honey,light,(i==0||i==24)?edges:0);
    }
}
