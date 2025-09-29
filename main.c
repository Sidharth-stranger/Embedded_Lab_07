#include <stdint.h>
#include "tm4c123gh6pm.h"

void GPIOF_Init(void);
void SysTick_Init(void);
void SysTick_Handler(void);
void GPIOPortF_Handler(void);

volatile uint32_t systick_count = 0;

int main(void)
{
    GPIOF_Init();
    SysTick_Init();

    while(1)
    {

    }
}


void SysTick_Init(void)
{
    NVIC_ST_RELOAD_R = 16000 - 1;   // 16MHz / 16k = 1ms
    NVIC_ST_CURRENT_R = 0;          // Clear current value
    NVIC_ST_CTRL_R = 0x7;           // Enable SysTick with interrupt and system clock
}


void SysTick_Handler(void)
{
    systick_count++;
    if(systick_count >= 1000)  // 1000 ms = 1 second
    {
        systick_count = 0;
        GPIO_PORTF_DATA_R ^= 0x02;  // Toggle PF1 (RED LED)
    }
}

void GPIOF_Init(void)
{
    SYSCTL_RCGC2_R |= SYSCTL_RCGC2_GPIOF;   // Enable clock for Port F
    __asm("NOP");                            // Small delay for clock to stabilize

    GPIO_PORTF_LOCK_R = 0x4C4F434B;          // Unlock PF0
    GPIO_PORTF_CR_R = 0x1F;                  // Allow changes to PF0-4

    GPIO_PORTF_DIR_R = 0x0E;                 // PF1-3 as output (LEDs)
    GPIO_PORTF_DEN_R = 0x1F;                 // PF0-4 digital enable
    GPIO_PORTF_PUR_R = 0x11;                 // Pull-up on PF0, PF4

    GPIO_PORTF_DATA_R = 0x0;                 // Turn off all LEDs initially

    GPIO_PORTF_IS_R &= ~0x01;                // Edge-sensitive
    GPIO_PORTF_IBE_R &= ~0x01;               // Not both edges
    GPIO_PORTF_IEV_R &= ~0x01;               // Falling edge triggers
    GPIO_PORTF_ICR_R = 0x01;                 // Clear any prior interrupt
    GPIO_PORTF_IM_R |= 0x01;                 // Unmask interrupt

    NVIC_EN0_R |= (1 << 30);                 // Enable Port F interrupt in NVIC
}


void GPIOPortF_Handler(void)
{
    if(GPIO_PORTF_MIS_R & 0x01)             // Check PF0 (SW2)
    {
        GPIO_PORTF_DATA_R ^= 0x04;          // Toggle PF2 (BLUE LED)
        GPIO_PORTF_ICR_R = 0x01;            // Clear interrupt
    }
}
