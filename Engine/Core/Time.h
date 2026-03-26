#pragma once

class  Time {

    public:
        static inline const float GetDeltaTime() { return static_cast<float> (s_deltaTime);}
        static inline const float GetUnscaledDeltaTime() {return static_cast<float> (s_unscaledDeltaTime);}

        static inline const float GetFixedDeltaTime() { return static_cast<float>( s_fixedDeltaTime);}
        static inline void SetFixedDeltaTime(const double & t) { s_fixedDeltaTime = t; if(t < 0) s_fixedDeltaTime = 1/30;}

        static inline const float GetScale(){return static_cast<float>( s_timeScale);}
        static inline void SetScale(const double & t) { s_timeScale = t; if(t < 0) s_timeScale = 0; }
        
        static inline const int GetFrameCount() {return s_frameCount;} 
        static inline const float GetFPS() {return 1 / (static_cast<float>(s_deltaTime) + 1);}
        static inline const float GetTotalTime() { return static_cast<float>(s_totalTime);}
        static void Update();
       
    private:
        static bool s_initialized;
        static double s_lastTime;
        static double s_currTime;

        static double s_deltaTime;
        static double s_unscaledDeltaTime;
        static double s_fixedDeltaTime;
        static double s_timeScale;
         static constexpr double s_maxDeltaTime = 0.1f ;     
        
        static int s_frameCount;
        static double s_totalTime;

        static double Now();
};