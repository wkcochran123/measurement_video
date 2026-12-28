#import <AVFoundation/AVFoundation.h>
int main(int argc,char **argv){@autoreleasepool{
 AVURLAsset *asset=[AVURLAsset URLAssetWithURL:[NSURL fileURLWithPath:@(argv[1])] options:nil];
 AVAssetTrack *track=[asset tracksWithMediaType:AVMediaTypeVideo].firstObject;
 int n=atoi(argv[2]);
 if(!track || track.naturalSize.width!=1280 || track.naturalSize.height!=720 || CMTimeCompare(asset.duration,CMTimeMake(n,30)))return 1;
 NSError *error=nil;
 AVAssetReader *reader=[[AVAssetReader alloc]initWithAsset:asset error:&error];
 AVAssetReaderTrackOutput *out=[[AVAssetReaderTrackOutput alloc]initWithTrack:track outputSettings:@{(id)kCVPixelBufferPixelFormatTypeKey:@(kCVPixelFormatType_420YpCbCr8BiPlanarVideoRange)}];
 out.alwaysCopiesSampleData=NO;
 [reader addOutput:out];
 if(![reader startReading]){NSLog(@"%@",reader.error);return 2;}
 int i=0;
 while(1)@autoreleasepool{
 CMSampleBufferRef s=[out copyNextSampleBuffer];
 if(!s)break;
 if(!CMSampleBufferGetImageBuffer(s)||CMTimeCompare(CMSampleBufferGetPresentationTimeStamp(s),CMTimeMake(i,30))){NSLog(@"Bad frame %d",i);return 3;}
 CFRelease(s);i++;
 }
 NSLog(@"%s decoded %d of %d at 30fps, 1280x720, error %@",argv[1],i,n,reader.error);
 return i!=n || reader.status!=AVAssetReaderStatusCompleted;
}}
