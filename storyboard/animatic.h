// Each incoming title holds the preceding class pose exactly.
static NSArray *board;
static NSArray *firstPearl;
static int boardDuration;
static BOOL loadBoard(void){
    NSData *data=[NSData dataWithContentsOfFile:@"renders/board.json"];
    if(!data)return NO;
    board=[NSJSONSerialization JSONObjectWithData:data options:0 error:NULL];
    if(!board.count)return NO;
    firstPearl=@[@[@0,@0,@83,@1]];
    boardDuration=[board.lastObject[@"start"] intValue]+12;
    return YES;
}
static void boardPose(NSArray *a,NSArray *b,float u){
    memset(depth,0,sizeof depth);
    clearOverlay();
    for(NSUInteger i=0;i<MAX(a.count,b.count);i++){
        NSArray *p=a[i%a.count],*q=b[i%b.count];
        float x=640+lerpPos([p[0] floatValue],[q[0] floatValue],u);
        float y=316+lerpPos([p[1] floatValue],[q[1] floatValue],u);
        float r=lerpPos(i<a.count?[p[2] floatValue]:0,i<b.count?[q[2] floatValue]:0,u);
        float warm=lerpPos([p[3] floatValue],[q[3] floatValue],u);
        if(r>0.3)bead((Vertex){{x,y,1},{0},r},mix3(sea,honey,warm),1,1.35);
        if(r<-.3){
            opacity(ramp(-r,0,8));
            ring(x,y,-r,2.3,warm>.5?amber:ice);
        }
    }
    paintOverlay();
}
static void boardFrame(float t){
    float light=ramp(t,.5,2);
    for(int j=0;j<H;j++)for(int i=0;i<W;i++){
        float x=(i-640)/740.f,y=(j-305)/510.f;
        pixels[j][i]=times((Vec){10,34,51},light*(1-.9f*ramp(x*x+y*y,0,1)));
    }
    if(t<4){
        boardPose(@[@[@0,@0,@0,@1]],firstPearl,ramp(t,.7,2.2));
        clearOverlay();
        words(@"FACT",640,630,32,amber,windowed(t,1.2,4,.75));
        paintOverlay();
        return;
    }
    int k=(int)(t-4)/12;
    NSDictionary *s=board[k];
    float f=t-[s[@"start"] floatValue];
    NSArray *prior=k?board[k-1][@"result"]:firstPearl;
    if(f<8)boardPose(prior,s[@"motion"],ramp(f,3,6.6));
    else boardPose(s[@"motion"],s[@"result"],ramp(f,8,10.4));
    clearOverlay();
    float cue=f<8?windowed(f,3,8,.42):windowed(f,8,12,.42);
    float title=windowed(f,0,3,.68);
    words([NSString stringWithFormat:@"EPISODE %02d     /     %02d",[s[@"episode"] intValue],k+1],640,564,17,quiet,title);
    words(s[@"title"],640,622,40,ivory,title);
    words(f<8?s[@"process"]:s[@"click"],640,565,23,f<8?ice:amber,cue);
    words(f<8?s[@"action"]:s[@"payoff"],640,624,26,ivory,cue);
    paintOverlay();
}
