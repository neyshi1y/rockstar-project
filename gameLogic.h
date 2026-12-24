#include "globals.h"
#include "raylib.h"

inline void appendCircles()
{
    int dx = (screenSize.x / 2 - 100) / 120;
    long long elapsedMilliseconds = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - startTime).count();
    while (elapsedMilliseconds >= track[trackIndex].timestamp) {
        switch (track[trackIndex].circleType){
            case left: {
                
                Circle a = { 100, screenSize.y - 200, track[trackIndex].key, dx, track[trackIndex].circleType };
                circles.push_back(a);
                break;
            }
            case right: {
                Circle a1 = { screenSize.x - 100, screenSize.y - 200, track[trackIndex].key, -dx, track[trackIndex].circleType };
                circles.push_back(a1);
                break;
            }
            case parabolicalLeft: {
                Circle a = { 100, screenSize.y - 200, track[trackIndex].key, dx, track[trackIndex].circleType };
                circles.push_back(a);
                break;
            }
            case parabolicalRight: {
                Circle a1 = { screenSize.x - 100, screenSize.y - 200, track[trackIndex].key, -dx, track[trackIndex].circleType };
                circles.push_back(a1);
                break;
            }

        }

        trackIndex++;
    }
}

inline void circleProcessing()
{
    for (auto& circle : circles) {
        if (mainCircle.Intersect(circle)){
            circle.intersectedWithMainCircle = true;
        }
        circle.Move();
    }
    while (circles.size() > 0 && circles[0].intersectedWithMainCircle && !mainCircle.Intersect(circles[0])){
        circles.erase(circles.begin());
    }
}

inline void trackKeyPress()
{
    int key = GetKeyPressed();
    if (key != 0) {
        bool IsIntercected = false;
        // TODO: optimize for to while as in circleProcessing
        for (auto& circle : circles) {
            if (mainCircle.Intersect(circle) && circle.symbol == key) {
                score++;
                combo++;
                IsIntercected = true;
                circles.erase(circles.begin());
            }
        }
        if (!IsIntercected) {
            maxCombo = std::max(maxCombo, combo);
            combo = 0;
            misses++;
        }
    }
}

inline void checkForEnd(){
    //TODO if circles.size == 0 and trackIndex == track.size --> playing state == end state
}