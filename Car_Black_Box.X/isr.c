#include <xc.h>
#include "main.h"


extern unsigned char sec,return_time=7;
void __interrupt() isr(void)
{
    static unsigned int count1 = 0;
    
    if (TMR2IF == 1)
    {
        if (++count1 == 1250)
        {
            if(sec > 0)
                sec--;
           
            else if(return_time > 0)
                return_time--;
            
            count1 = 0;
        }
        TMR2IF = 0;
    }
    
}