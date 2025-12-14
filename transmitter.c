#include <stdio.h>
#include <stdint.h>
#include <unistd.h>
#include <math.h>
#include <stdlib.h>

void madgwick_update(float,float,float,float,float,float,float,float,float,float);
void get_euler(float*,float*,float*);
uint16_t crc16(const uint8_t*,uint16_t);

typedef struct __attribute__((packed)) {
    uint8_t  hdr;     // 0xAA
    uint32_t ts;      // ms
    float roll;
    float pitch;
    float yaw;
    uint16_t crc;
} frame_t;

static float noise(void)
{
    return ((float)rand()/RAND_MAX - 0.5f) * 0.02f;
}

int main()
{
    uint32_t ts = 0;
    float t = 0;

    while (1)
    {
        float ax = sinf(t) + noise();
        float ay = cosf(t) + noise();
        float az = 1.0f;

        float gx = 0.05f*sinf(t);
        float gy = 0.05f*cosf(t);
        float gz = 0.02f;

        float mx = cosf(t);
        float my = sinf(t);
        float mz = 0;

        madgwick_update(gx,gy,gz,ax,ay,az,mx,my,mz,0.1f);

        float r,p,y;
        get_euler(&r,&p,&y);

        frame_t f;
        f.hdr   = 0xAA;
        f.ts    = ts;
        f.roll  = r;
        f.pitch = p;
        f.yaw   = y;
        f.crc   = crc16((uint8_t*)&f, sizeof(f)-2);

        fwrite(&f,sizeof(f),1,stdout);
        fflush(stdout);

        ts += 100;
        t  += 0.1f;
        usleep(100000);   // ✅ 10 Hz
    }
}
