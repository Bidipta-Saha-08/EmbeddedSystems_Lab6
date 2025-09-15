#include <stdint.h>
#include "tm4c123gh6pm.h"

#define ENABLE 0x01
#define CLK_SRC (1U << 2)
#define INTERRUPT (1U << 1)

#define RED_LED (1U << 1)
#define BLUE_LED (1U <<2)
#define GREEN_LED (1U <<3)

#define STCTRL (*((volatile uint32_t *)0xE000E010))
#define STRELOAD (*((volatile uint32_t *)0xE000E014))
#define STRCURRENT (*((volatile uint32_t *)0xE000E018))

#define SW1 (1U << 4) // PF4
#define SW2 (1U << 0) // PF0
#define MASK_BIT 0x11

void portf_init(void)
{
    SYSCTL_RCGC2_R |= 0x00000020;        // ENABLE CLOCK TO GPIOF
    GPIO_PORTF_LOCK_R = 0x4C4F434B;      // UNLOCK COMMIT REGISTER
    GPIO_PORTF_CR_R   = 0x1F;            // MAKE PORTF0 CONFIGURABLE
    GPIO_PORTF_DEN_R  = 0x1F;            // SET PORTF PINS 4 PIN
    GPIO_PORTF_DIR_R  = 0x0E;            // SET PORTF4 PIN AS INPUT USER SWITCH PIN
    GPIO_PORTF_PUR_R  = 0x11;            // PORTF4 IS PULLED UP
    GPIO_PORTF_DATA_R = 0x0;

    GPIO_PORTF_IM_R &= ~MASK_BIT;
    GPIO_PORTF_IS_R &= ~MASK_BIT;
    GPIO_PORTF_IBE_R &= ~MASK_BIT;
    GPIO_PORTF_IEV_R &= ~MASK_BIT;

    GPIO_PORTF_ICR_R |= MASK_BIT;
    GPIO_PORTF_IM_R |= MASK_BIT;

    NVIC_EN0_R  |= (1U << 30);
    NVIC_PRI7_R = 0xFF0FFFFF;

}

int main()
{
    portf_init();
    STCTRL |= ENABLE |CLK_SRC | INTERRUPT;
    STRELOAD = 16000000;


    while(1)
    {
    }

    return 0;

}

void systick_handler(void)
{
    GPIO_PORTF_DATA_R ^= GREEN_LED;
}

void portf_handler(void)
{
    if (GPIO_PORTF_MIS_R & SW2)
    {
        GPIO_PORTF_DATA_R ^= BLUE_LED;
        GPIO_PORTF_ICR_R |= SW2;
    }
    if (GPIO_PORTF_MIS_R & SW1)
    {
            GPIO_PORTF_DATA_R ^= RED_LED;
            GPIO_PORTF_ICR_R |= SW1;
        }
}


