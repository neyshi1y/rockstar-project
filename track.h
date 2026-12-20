#ifndef TRACK_H
#define TRACK_H

#include "globals.h"

inline void loadTrack()
{
    trackSize = track1Size;
    track = new Pick[trackSize];
    for (int i = 0; i < trackSize; i++) {
        track[i] = track1[i];
    }
}

inline void unloadTrack()
{
    delete[] track;
}

inline bool isValidStroke(unsigned int key, long long ms)
{
    for (int i = 0; i < trackSize; i++) {
        if (track[i].key == key) {
            if (abs(ms - track[i].timestamp) < reactionEpsilon + forgivenessEpsilon) {
                track[i].key = KEY_NULL;
                return true;
            }
        }
    }
    return false;
}

inline void registerKeyPress(unsigned int key)
{
    if (isValidStroke(key, dtmsSince(startTime))) {
        switch (key) {
        // TODO
        }
        // TODO
    } else {
        // TODO
    }
}
#endif // TRACK_H
