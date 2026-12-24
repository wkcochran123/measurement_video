#import <AVFoundation/AVFoundation.h>
int main(void){ @autoreleasepool {
    AVMutableComposition *film=[AVMutableComposition composition];
    AVMutableCompositionTrack *video=[film addMutableTrackWithMediaType:AVMediaTypeVideo preferredTrackID:kCMPersistentTrackID_Invalid];
    NSArray *lengths=@[@782,@156,@60];
    int index=0;
    NSError *error=nil;
    for(NSString *part in @[@"film-shell",@"episode4",@"gauss"]){
        NSURL *source=[NSURL fileURLWithPath:[NSString stringWithFormat:@"renders/%@.mp4",part]];
        AVURLAsset *clip=[AVURLAsset URLAssetWithURL:source options:@{AVURLAssetPreferPreciseDurationAndTimingKey:@YES}];
        AVAssetTrack *track=[clip tracksWithMediaType:AVMediaTypeVideo].firstObject;
        CMTime length=CMTimeMake([lengths[index++] intValue],1);
        if(!track || CMTimeCompare(clip.duration,length) || ![video insertTimeRange:CMTimeRangeMake(kCMTimeZero,length) ofTrack:track atTime:film.duration error:&error]){
            NSLog(@"Invalid clip %@ %@",part,error); return 1;
        }
    }
    AVAssetExportSession *session=[[AVAssetExportSession alloc] initWithAsset:film presetName:AVAssetExportPresetPassthrough];
    NSURL *url=[NSURL fileURLWithPath:@"renders/combined.mp4"];
    [[NSFileManager defaultManager] removeItemAtURL:url error:NULL];
    session.outputURL=url;
    session.outputFileType=AVFileTypeMPEG4;
    dispatch_semaphore_t done=dispatch_semaphore_create(0);
    [session exportAsynchronouslyWithCompletionHandler:^{dispatch_semaphore_signal(done);}];
    dispatch_semaphore_wait(done,DISPATCH_TIME_FOREVER);
    if(session.status!=AVAssetExportSessionStatusCompleted){NSLog(@"%@",session.error);return 1;}
    return 0;
}}
