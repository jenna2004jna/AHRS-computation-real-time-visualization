#include <math.h>

#define RAD2DEG 57.2957795f

static float q0=1, q1=0, q2=0, q3=0;

void madgwick_update(float gx,float gy,float gz,
                     float ax,float ay,float az,
                     float mx,float my,float mz,
                     float dt)
{
    float qDot0 = 0.5f*(-q1*gx - q2*gy - q3*gz);
    float qDot1 = 0.5f*( q0*gx + q2*gz - q3*gy);
    float qDot2 = 0.5f*( q0*gy - q1*gz + q3*gx);
    float qDot3 = 0.5f*( q0*gz + q1*gy - q2*gx);

    q0 += qDot0*dt;
    q1 += qDot1*dt;
    q2 += qDot2*dt;
    q3 += qDot3*dt;

    float n = sqrtf(q0*q0 + q1*q1 + q2*q2 + q3*q3);
    q0/=n; q1/=n; q2/=n; q3/=n;
}

void get_euler(float *roll,float *pitch,float *yaw)
{
    *roll  = atan2f(2*(q0*q1+q2*q3),1-2*(q1*q1+q2*q2))*RAD2DEG;
    *pitch = asinf (2*(q0*q2-q3*q1))*RAD2DEG;
    *yaw   = atan2f(2*(q0*q3+q1*q2),1-2*(q2*q2+q3*q3))*RAD2DEG;
}
