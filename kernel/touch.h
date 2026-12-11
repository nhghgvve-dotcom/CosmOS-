#ifndef COSMOS_TOUCH_H
#define COSMOS_TOUCH_H
#include <stdint.h>

/* Shared touch input contract for future USB HID / I2C-HID drivers.
   Coordinates are normalized to 0..65535 by the device driver.
   No hardware controller is initialized by this header alone. */

#define COSMOS_TOUCH_QUEUE_CAPACITY 32
#define COSMOS_TOUCH_DOWN 1u
#define COSMOS_TOUCH_MOVE 2u
#define COSMOS_TOUCH_UP 3u
#define COSMOS_TOUCH_CANCEL 4u

typedef struct {
    uint16_t x,y;
    uint8_t contact_id;
    uint8_t phase;
} cosmos_touch_event;

static cosmos_touch_event cosmos_touch_queue[COSMOS_TOUCH_QUEUE_CAPACITY];
static volatile uint32_t cosmos_touch_read_index=0;
static volatile uint32_t cosmos_touch_write_index=0;
static volatile uint32_t cosmos_touch_dropped=0;

static int cosmos_touch_submit(uint16_t x,uint16_t y,uint8_t contact_id,uint8_t phase) {
    uint32_t w=cosmos_touch_write_index;
    uint32_t next=(w+1u)%COSMOS_TOUCH_QUEUE_CAPACITY;
    if(next==cosmos_touch_read_index){cosmos_touch_dropped++;return 0;}
    cosmos_touch_queue[w].x=x;
    cosmos_touch_queue[w].y=y;
    cosmos_touch_queue[w].contact_id=contact_id;
    cosmos_touch_queue[w].phase=phase;
    __asm__ volatile("" ::: "memory");
    cosmos_touch_write_index=next;
    return 1;
}
static int cosmos_touch_read(cosmos_touch_event *out) {
    uint32_t r=cosmos_touch_read_index;
    if(r==cosmos_touch_write_index||!out)return 0;
    __asm__ volatile("" ::: "memory");
    *out=cosmos_touch_queue[r];
    cosmos_touch_read_index=(r+1u)%COSMOS_TOUCH_QUEUE_CAPACITY;
    return 1;
}
static int cosmos_touch_to_screen(uint16_t nx,uint16_t ny,int *x,int *y,
                                  uint64_t width,uint64_t height) {
    if(!x||!y||!width||!height)return 0;
    *x=(int)(((uint64_t)nx*(width-1u))/65535u);
    *y=(int)(((uint64_t)ny*(height-1u))/65535u);
    return 1;
}
#endif
