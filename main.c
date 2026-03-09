/**************************************************************************//**
 * @file     main.c
 * @version  V0.10
 * @brief    A project template for M253 MCU.
 *
 * SPDX-License-Identifier: Apache-2.0
 * @copyright (C) 2020 Nuvoton Technology Corp. All rights reserved.
 ****************************************************************************/

#include <stdio.h>
#include "NuMicro.h"
#include "M253.h"

volatile int msCounter = 0;  // ms counter
volatile int secCounter = 0; // sec counter(0-9999)

const uint8_t segmentTable[36] =
{
0x3F,0x06,0x5B,0x4F,0x66,
0x6D,0x7D,0x07,0x7F,0x6F,

0x77,0x7C,0x39,0x5E,0x79,
0x71,0x3D,0x76,0x06,0x1E,
0x76,0x38,0x37,0x54,0x3F,
0x73,0x67,0x50,0x6D,0x78,
0x3E,0x3E,0x2A,0x76,0x6E,
0x5B
};

void displaySegments(uint8_t seg)
{
    PC0 = (seg >> 0) & 1;
    PC1 = (seg >> 1) & 1;
    PC2 = (seg >> 2) & 1;
    PC3 = (seg >> 3) & 1;

    PA6 = (seg >> 4) & 1;
    PA7 = (seg >> 5) & 1;
    PA5 = (seg >> 6) & 1;
}

void displayChar(char c)
{
    if(c >= '0' && c <= '9')
        displaySegments(segmentTable[c-'0']);

    else if(c >= 'A' && c <= 'Z')
        displaySegments(segmentTable[c-'A'+10]);

    else
        displaySegments(0);
}

void selectDigit(int digit)
{
    PB3 = 1;
    PB2 = 1;
    PB4 = 1;
    PB5 = 1;

    if(digit == 0) PB3 = 0;
    if(digit == 1) PB2 = 0;
    if(digit == 2) PB4 = 0;
    if(digit == 3) PB5 = 0;
}
void display4(char d1,char d2,char d3,char d4)
{
    selectDigit(0);
    displayChar(d1);
    CLK_SysTickDelay(2000);

    selectDigit(1);
    displayChar(d2);
    CLK_SysTickDelay(2000);

    selectDigit(2);
    displayChar(d3);
    CLK_SysTickDelay(2000);

    selectDigit(3);
    displayChar(d4);
    CLK_SysTickDelay(2000);
}

void SysTick_Handler(void)
{
    msCounter++;
    if(msCounter >= 1000)
    {
        msCounter = 0;
        secCounter++;
        if(secCounter > 59*60 + 59)
            secCounter = 0;
    }
}

void displayTime(int minutes, int seconds)
{
    int d1 = minutes / 10;
    int d2 = minutes % 10;
    int d3 = seconds / 10;
    int d4 = seconds % 10;

    // Digit 1
    selectDigit(0);
    displayChar(d1 + '0');
    PA0 = 0; // dot off
    CLK_SysTickDelay(500);

    // Digit 2
    selectDigit(1);
    displayChar(d2 + '0');
    PA0 = 1; // dot
    CLK_SysTickDelay(500);

    // Digit 3
    selectDigit(2);
    displayChar(d3 + '0');
    PA0 = 0;
    CLK_SysTickDelay(500);

    // Digit 4
    selectDigit(3);
    displayChar(d4 + '0');
    PA0 = 0;
    CLK_SysTickDelay(500);
}
void SYS_Init(void)
{
    /* Unlock protected registers */
    SYS_UnlockReg();

    /* If the macros do not exist in your project, please refer to the related clk.h in Header folder of the tool package */
    /* Enable clock source */
    CLK_EnableXtalRC(CLK_PWRCTL_LIRCEN_Msk|CLK_PWRCTL_HIRCEN_Msk|CLK_PWRCTL_LXTEN_Msk|CLK_PWRCTL_HXTEN_Msk|CLK_PWRCTL_MIRCEN_Msk);

    /* Waiting for clock source ready */
    CLK_WaitClockReady(CLK_STATUS_LIRCSTB_Msk|CLK_STATUS_HIRCSTB_Msk|CLK_STATUS_LXTSTB_Msk|CLK_STATUS_HXTSTB_Msk|CLK_STATUS_MIRCSTB_Msk);

    /* Set HCLK clock */
    CLK_SetHCLK(CLK_CLKSEL0_HCLKSEL_HIRC, CLK_CLKDIV0_HCLK(1));

    /* Set PCLK-related clock */
    CLK->PCLKDIV = (CLK_PCLKDIV_APB0DIV_DIV1 | CLK_PCLKDIV_APB1DIV_DIV1);

    /* Enable IP clock */
    CLK_EnableModuleClock(FMCIDLE_MODULE);
    CLK_EnableModuleClock(GPA_MODULE);
    CLK_EnableModuleClock(GPB_MODULE);
    CLK_EnableModuleClock(GPC_MODULE);
    CLK_EnableModuleClock(ISP_MODULE);
    CLK_EnableModuleClock(WDT_MODULE);
    CLK_EnableModuleClock(WWDT_MODULE);

    /* Set IP clock */
    CLK_SetModuleClock(WDT_MODULE, CLK_CLKSEL1_WDTSEL_LIRC, MODULE_NoMsk);
    CLK_SetModuleClock(WWDT_MODULE, CLK_CLKSEL1_WWDTSEL_HCLK_DIV2048, MODULE_NoMsk);

    /* Update System Core Clock */
    /* User can use SystemCoreClockUpdate() to calculate SystemCoreClock. */
    SystemCoreClockUpdate();
		
		SYS->GPA_MFPH = 0x00000000;
    SYS->GPA_MFPL = 0x00000000;
    SYS->GPB_MFPH = 0x00000000;
    SYS->GPB_MFPL = SYS_GPB_MFPL_PB0MFP_GPIO;
    SYS->GPC_MFPH = 0x00000000;
    SYS->GPC_MFPL = 0x00000000;
    SYS->GPF_MFPH = 0x00000000;
    SYS->GPF_MFPL = SYS_GPF_MFPL_PF1MFP_ICE_CLK | SYS_GPF_MFPL_PF0MFP_ICE_DAT;

    SysTick_Config(SystemCoreClock / 1000); // 1 ms interrupt

    /* Lock protected registers */
    SYS_LockReg();


}


int main(void)
{
    SYS_Init();
		GPIO_SetMode(PB, BIT3, GPIO_MODE_OUTPUT);
		GPIO_SetMode(PB, BIT2, GPIO_MODE_OUTPUT);
		GPIO_SetMode(PB, BIT4, GPIO_MODE_OUTPUT);
		GPIO_SetMode(PB, BIT5, GPIO_MODE_OUTPUT);
    GPIO_SetMode(PA, BIT5, GPIO_MODE_OUTPUT);
		GPIO_SetMode(PA, BIT7, GPIO_MODE_OUTPUT);
		GPIO_SetMode(PA, BIT6, GPIO_MODE_OUTPUT);
	  GPIO_SetMode(PA, BIT4, GPIO_MODE_OUTPUT);
		GPIO_SetMode(PA, BIT0, GPIO_MODE_OUTPUT);
		GPIO_SetMode(PC, BIT0, GPIO_MODE_OUTPUT);
		GPIO_SetMode(PC, BIT1, GPIO_MODE_OUTPUT);
		GPIO_SetMode(PC, BIT2, GPIO_MODE_OUTPUT);
		GPIO_SetMode(PC, BIT3, GPIO_MODE_OUTPUT);
		GPIO_SetMode(PC, BIT4, GPIO_MODE_OUTPUT);

   
    // SysTick 1ms
    SysTick_Config(SystemCoreClock / 1000);

while(1)
{
        int minutes = secCounter / 60;
        int seconds = secCounter % 60;
        displayTime(minutes, seconds);
}
}