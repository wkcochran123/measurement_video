// Each incoming title holds the preceding class pose exactly.
static NSArray *board;
static NSArray *firstPearl;
static int boardDuration, boardLead;
static BOOL boardPilot,boardLater;
static BOOL loadBoard(NSString *clip){
    NSData *data=[NSData dataWithContentsOfFile:clip ?: @"renders/board.json"];
    if(!data)return NO;
    board=[NSJSONSerialization JSONObjectWithData:data options:0 error:NULL];
    if(![board isKindOfClass:NSArray.class] || !board.count)return NO;
    firstPearl=@[@[@0,@0,@83,@1]];
    if(clip){
        if(board.count!=1)return NO;
        boardLead=[board[0][@"number"] intValue]==0 ? 4 : 0;
        boardDuration=boardLead ?: 12;
        return YES;
    }
    if(boardLater){
        NSMutableArray *selected=[NSMutableArray array];
        for(NSDictionary *shot in board)
            if([shot[@"episode"] intValue]>=7)[selected addObject:shot];
        if(!selected.count)return NO;
        board=selected;
    }
    if(boardPilot){
        NSMutableArray *selected=[NSMutableArray array];
        for(NSDictionary *shot in board)
            if([@[@"Natural",@"Cult",@"Closure"] containsObject:shot[@"title"]])
                [selected addObject:shot];
        if(selected.count!=3)return NO;
        board=selected;
    }
    boardLead=(boardPilot||boardLater)?0:4;
    boardDuration=boardLead+12*(int)board.count;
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
    float light=boardLead?ramp(t,.5,2):1;
    for(int j=0;j<H;j++)for(int i=0;i<W;i++){
        float x=(i-640)/740.f,y=(j-305)/510.f;
        pixels[j][i]=times((Vec){10,34,51},light*(1-.9f*ramp(x*x+y*y,0,1)));
    }
    if(t<boardLead){
        boardPose(@[@[@0,@0,@0,@1]],firstPearl,ramp(t,.7,2.2));
        clearOverlay();
        words(@"FACT",640,630,32,amber,windowed(t,1.2,4,.75));
        paintOverlay();
        return;
    }
    float time=t-boardLead;
    int k=(int)time/12;
    NSDictionary *s=board[k];
    float f=time-12*k;
    NSArray *keys=s[@"keys"];
    NSUInteger next=1;
    while(next+1<keys.count && [keys[next][0] floatValue]<f)next++;
    NSArray *a=keys[next-1],*b=keys[next];
    float u=ramp(f,[a[0] floatValue],[b[0] floatValue]);
    boardPose(a[1],b[1],u);
    clearOverlay();
    float cue=boardPilot?0:f<8?windowed(f,3,8,.42):windowed(f,8,12,.42);
    float title=windowed(f,0,3,.68);
    words([NSString stringWithFormat:@"EPISODE %02d     /     %02d",[s[@"episode"] intValue],[s[@"number"] intValue]],640,564,17,quiet,title);
    words(s[@"title"],640,622,40,ivory,title);
    NSString *heading=f<8?s[@"process"]:s[@"click"];
    if(s[@"refs"]){
        NSNumber *line=s[@"refs"][f<8?1:2];
        heading=[NSString stringWithFormat:@"%@    ·    L%@",s[@"process"],line];
    }
    words(heading,640,565,23,f<8?ice:amber,cue);
    words(f<8?s[@"action"]:s[@"payoff"],640,624,26,ivory,cue);
    paintOverlay();
}
