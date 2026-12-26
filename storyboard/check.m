// Decode the three beats of every chapter, including the final frame.
#import <AVFoundation/AVFoundation.h>
#import <AppKit/AppKit.h>

int main(void){ @autoreleasepool {
    NSArray *plan=[NSJSONSerialization JSONObjectWithData:[NSData dataWithContentsOfFile:@"renders/board.json"] options:0 error:NULL];
    NSURL *url=[NSURL fileURLWithPath:@"renders/Storyboard.mp4"];
    AVURLAsset *asset=[AVURLAsset URLAssetWithURL:url options:nil];
    AVAssetImageGenerator *frames=[AVAssetImageGenerator assetImageGeneratorWithAsset:asset];
    frames.maximumSize=CGSizeMake(640,360);
    frames.requestedTimeToleranceBefore=frames.requestedTimeToleranceAfter=kCMTimeZero;
    int duration=[plan.lastObject[@"start"] intValue]+12;
    if(!plan.count||CMTimeCompare(asset.duration,CMTimeMake(duration,1)))return 1;
    NSMutableArray *samples=[NSMutableArray arrayWithObjects:@0,@90,@(duration*30-1),nil];
    for(NSDictionary *s in plan)for(NSNumber *offset in @[@1,@7,@11])
        [samples addObject:@(([s[@"start"] intValue]+offset.intValue)*30)];
    for(NSNumber *n in samples)@autoreleasepool {
        CGImageRef img=[frames copyCGImageAtTime:CMTimeMake(n.intValue,30) actualTime:NULL error:NULL];
        if(!img){NSLog(@"Could not decode frame %@",n);return 1;}
        NSData *png=[[[NSBitmapImageRep alloc]initWithCGImage:img] representationUsingType:NSBitmapImageFileTypePNG properties:@{}];
        CGImageRelease(img);
        if(![png writeToFile:[NSString stringWithFormat:@"renders/board-%@.png",n] atomically:YES])return 1;
    }
    NSLog(@"%lu frames decoded across %d seconds",(unsigned long)samples.count,duration);
    return 0;
}}
