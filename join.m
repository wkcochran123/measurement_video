#import <AVFoundation/AVFoundation.h>
int main(int argc,char **argv){ @autoreleasepool {
    AVMutableComposition *film=[AVMutableComposition composition];
    AVMutableCompositionTrack *video=[film addMutableTrackWithMediaType:AVMediaTypeVideo preferredTrackID:kCMPersistentTrackID_Invalid];
    NSArray *lengths=@[@782,@156,@60];
    NSArray *parts=@[@"renders/film-shell.mp4",@"renders/episode4.mp4",@"renders/gauss.mp4"];
    NSString *output=@"renders/combined.mp4";
    if(argc==3){
        NSData *data=[NSData dataWithContentsOfFile:@(argv[1])];
        if(!data)return 2;
        NSArray *clips=[NSJSONSerialization JSONObjectWithData:data options:0 error:NULL];
        if(!clips.count)return 2;
        parts=[clips valueForKey:@"file"];
        lengths=[clips valueForKey:@"seconds"];
        output=@(argv[2]);
    }else if(argc!=1)return 2;
    int index=0;
    NSError *error=nil;
    for(NSString *part in parts){
        NSURL *source=[NSURL fileURLWithPath:part];
        AVURLAsset *clip=[AVURLAsset URLAssetWithURL:source options:@{AVURLAssetPreferPreciseDurationAndTimingKey:@YES}];
        AVAssetTrack *track=[clip tracksWithMediaType:AVMediaTypeVideo].firstObject;
        CMTime length=CMTimeMake([lengths[index++] intValue],1);
        if(!track || CMTimeCompare(clip.duration,length) || ![video insertTimeRange:CMTimeRangeMake(kCMTimeZero,length) ofTrack:track atTime:film.duration error:&error]){
            NSLog(@"Invalid clip %@ %@",part,error); return 1;
        }
    }
    AVAssetExportSession *session=[[AVAssetExportSession alloc] initWithAsset:film presetName:AVAssetExportPresetPassthrough];
    NSURL *url=[NSURL fileURLWithPath:output];
    [[NSFileManager defaultManager] removeItemAtURL:url error:NULL];
    session.outputURL=url;
    session.outputFileType=AVFileTypeMPEG4;
    dispatch_semaphore_t done=dispatch_semaphore_create(0);
    [session exportAsynchronouslyWithCompletionHandler:^{dispatch_semaphore_signal(done);}];
    dispatch_semaphore_wait(done,DISPATCH_TIME_FOREVER);
    if(session.status!=AVAssetExportSessionStatusCompleted){NSLog(@"%@",session.error);return 1;}
    return 0;
}}
