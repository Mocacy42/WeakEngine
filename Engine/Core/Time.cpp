#include <chrono>
#include "Time.h"

bool Time::s_initialized = false;
double Time::s_lastTime = 0;
double Time::s_currTime = 0;

double Time::s_deltaTime = 0;
double Time::s_fixedDeltaTime = 1.f/30;
double Time::s_timeScale = 1;
double Time::s_unscaledDeltaTime = 0;
        
        
int Time::s_frameCount = 0;
double Time::s_totalTime = 0;

double Time::Now()
{
    auto now = std::chrono::steady_clock::now();
    return std::chrono::duration<double>(now.time_since_epoch()).count();
}


void Time::Update()
{
    // Initialize 
    if(s_initialized == false )
    {
        s_lastTime = Now();
        s_initialized = true;
        s_totalTime = 0.0;      
        s_frameCount = 0;       
        return;
    }

    s_currTime = Now();
    s_unscaledDeltaTime = s_currTime - s_lastTime;
    
    if(s_unscaledDeltaTime > 0.1f)
        s_unscaledDeltaTime = s_maxDeltaTime;
    s_deltaTime = s_unscaledDeltaTime * s_timeScale;
    
    ++s_frameCount;
    
    s_totalTime += s_deltaTime;
    s_lastTime = s_currTime;
}