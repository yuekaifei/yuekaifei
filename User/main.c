/*!
    \file    main.c
    \brief   TPM 测油仪主程序入口
*/

#include "gd32f30x.h"
#include "systick.h"
#include "bsp_init.h"
#include "app_tpm.h"

int main(void)
{
    SystemCoreClockUpdate();
    systick_config();
    bsp_init();
    app_tpm_init();

    while(1) {
        app_tpm_process();
    }
}
