#pragma once
#include "pair-count.h"
static void fasterBlue(float t){
    // Accelerate only the two active intervals, retaining the pauses between them.
    const float span=70.4f-50.25f;
    t+=.5f*fminf(fmaxf(t-82.5f,0),span/(1.65f*1.5f));
    t+=.5f*fminf(fmaxf(t-96.5f,0),span/(1.1f*1.5f));
    pairCount(t);
}
