// Use the storyboard's own drawing functions without encoding a movie.
#import <AppKit/AppKit.h>
#define main movieMain
#include "../opening.m"
#undef main

int main(void){ @autoreleasepool {
    if(!loadBoard(nil))return 1;
    NSData *data=[NSData dataWithContentsOfFile:@"renders/keyframes.json"];
    if(!data)return 1;
    NSArray *frames=[NSJSONSerialization JSONObjectWithData:data options:0 error:NULL];
    if(!frames.count)return 1;
    for(NSDictionary *frame in frames)@autoreleasepool {
        boardFrame([frame[@"time"] floatValue]);
        NSBitmapImageRep *bitmap=[[NSBitmapImageRep alloc]
            initWithBitmapDataPlanes:NULL pixelsWide:W pixelsHigh:H bitsPerSample:8
            samplesPerPixel:3 hasAlpha:NO isPlanar:NO colorSpaceName:NSDeviceRGBColorSpace
            bytesPerRow:W*3 bitsPerPixel:24];
        for(int y=0;y<H;y++){
            unsigned char *row=bitmap.bitmapData+y*bitmap.bytesPerRow;
            for(int x=0;x<W;x++){
                Vec p=pixels[y][x];
                row[3*x]=channel(p.x);
                row[3*x+1]=channel(p.y);
                row[3*x+2]=channel(p.z);
            }
        }
        NSData *png=[bitmap representationUsingType:NSBitmapImageFileTypePNG properties:@{}];
        if(![png writeToFile:frame[@"path"] atomically:YES]){
            NSLog(@"Could not write %@",frame[@"path"]);return 1;
        }
    }
    return 0;
}}
