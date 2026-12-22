#line 2 "include/source/timing.h"
#ifndef SOURCE_TIMING_H
#define SOURCE_TIMING_H

// Keep the retail evaluation order. Frame counts truncate to whole frames.
#ifdef VERSION_PAL
#define GAME_FRAMES(count) ((count) * 5 / 6)
#define FRAME_STEP(amount) ((amount) * 1.2f)
#define CONDITION_TIME(seconds) ((seconds) * 60 / 1.2f)
#else
#define GAME_FRAMES(count) (count)
#define FRAME_STEP(amount) (amount)
#define CONDITION_TIME(seconds) ((seconds) * 60)
#endif

#endif
