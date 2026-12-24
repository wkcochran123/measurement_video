// Orthographic camera. +y is up, +z points toward the opening view.
// From above, the blue radial axis turns clockwise from +x to +z.
typedef struct {Vec right,up,nearAxis;} OrbitView;
static Vec orbitScreen(OrbitView view,Vec p){
    return (Vec){640+dot3(view.right,p),360-dot3(view.up,p),dot3(view.nearAxis,p)};
}
static Vec orbitPoint(OrbitView view,Vec origin,Vec axis,float x,float y){
    return orbitScreen(view,plus(plus(origin,times(axis,x)),(Vec){0,y,0}));
}
static OrbitView orbitView(float t){
    float lift=ramp(t,0,4),oblique=ramp(t,10,16);
    float tilt=M_PI_2*lift-(M_PI_2-.36f)*oblique;
    float yaw=-M_PI_4*oblique+.34f*ramp(t,34,40);
    OrbitView view={{cosf(yaw),0,-sinf(yaw)},
        {-sinf(yaw)*sinf(tilt),cosf(tilt),-cosf(yaw)*sinf(tilt)},
        {sinf(yaw)*cosf(tilt),sinf(tilt),cosf(yaw)*cosf(tilt)}};
    return view;
}
static Vec inclinedOrbit(float t,int sign,float radius,Vec mode){
    OrbitView view=orbitView(t);
    float oblique=ramp(t,10,16),lift=ramp(t,0,4);
    float turn=sign>0?0:M_PI_2*ramp(t,4,9);
    Vec axis={cosf(turn),0,sinf(turn)};
    Vec origin={-sign*(420+104*oblique)*(1-ramp(t,34,39)),0,0};
    Vec c=orbitScreen(view,origin);
    Vec p=orbitPoint(view,origin,axis,radius*mode.x,radius*mode.y);
    unsigned color=sign>0?amber:ice;
    // Translucent disks and diameters expose the planes during the tilt.
    opacity(.115f*lift*(1-.65f*ramp(t,34,39)));
    ink(color);
    CGContextBeginPath(dial);
    for(int k=0;k<=120;k++){
        float a=k*M_PI/60;
        Vec q=orbitPoint(view,origin,axis,radius*cosf(a),radius*sinf(a));
        if(k==0)CGContextMoveToPoint(dial,q.x,q.y);
        else CGContextAddLineToPoint(dial,q.x,q.y);
    }
    CGContextClosePath(dial);
    CGContextDrawPath(dial,kCGPathFill);
    for(int k=0;k<120;k++){
        float a=k*M_PI/60,b=(k+1)*M_PI/60;
        Vec q=orbitPoint(view,origin,axis,radius*cosf(a),radius*sinf(a));
        Vec r=orbitPoint(view,origin,axis,radius*cosf(b),radius*sinf(b));
        opacity(.64f+.28f*(q.z-c.z)/radius);
        rod(q.x,q.y,r.x,r.y,2+lift,color);
    }
    opacity(.64f*(1-ramp(t,34,38)));
    rod(c.x,c.y,p.x,p.y,2,color);
    disk(c.x,c.y,4,color);
    float phase=atan2f(mode.y,mode.x);
    for(int k=0;k<48;k++){
        float a=phase-sign*k*.03f,b=a-sign*.03f;
        Vec q=orbitPoint(view,origin,axis,radius*cosf(a),radius*sinf(a));
        Vec r=orbitPoint(view,origin,axis,radius*cosf(b),radius*sinf(b));
        opacity(1-k/48.f);
        rod(q.x,q.y,r.x,r.y,5,color);
    }
    Vec mark=orbitPoint(view,origin,axis,radius,0);
    opacity(ramp(t,14,16)*.8f*(1-ramp(t,32,34)));
    ring(mark.x,mark.y,29,1.6f,color);
    return (Vec){p.x,p.y,1+.14f*(p.z-c.z)/radius};
}
static void phasePointer(float t,Vec gold,Vec blue){
    float alpha=ramp(t,14,16);
    if(alpha<=0)return;
    // gold * conjugate(blue), derived directly from the two Fourier modes.
    float u=dot3(gold,blue),v=cross3(blue,gold).z;
    float x=640+55*u,y=571-55*v;
    opacity(.52f*alpha);
    ring(640,571,55,1.5f,ivory);
    opacity(alpha);
    disk(640,571,4,ivory);
    rod(640,571,x,y,3,ivory);
    rod(x,y,x-13*u-6*v,y+13*v-6*u,3,ivory);
    rod(x,y,x-13*u+6*v,y+13*v+6*u,3,ivory);
    words(@"Relative phase",640,666,24,ivory,alpha);
    words(@"1 turn",768,571,22,ivory,windowed(t,20.6f,23.4f,.5f));
    words(@"2 turns",768,571,22,ivory,ramp(t,27.6f,28.2f));
}
