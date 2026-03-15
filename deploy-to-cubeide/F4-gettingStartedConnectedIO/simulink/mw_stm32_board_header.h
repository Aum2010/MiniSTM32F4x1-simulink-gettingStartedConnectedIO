/* Copyright 2024 The MathWorks, Inc. */
#ifndef __MW_STM32_BOARD_HEADER_H__
#define __MW_STM32_BOARD_HEADER_H__

/* Include main.h generated from STM32CubeMX */
#include "main.h"
/* SD Card Logging header */
#if defined(MAT_FILE) && (MAT_FILE == 1)
#include "mw_stm32_sd_card_init.h"
#include "fatfs.h"
#endif

/* Conditionally include declarations for defaultTask_attributes and StartDefaultTask */
#ifdef LWIP_ENABLED
    #include "lwip.h"
    #ifdef MW_FREERTOS
        #include "cmsis_os.h"
        #include "mw_thread.h"
        #include "semphr.h"

        extern const osThreadAttr_t defaultTask_attributes;
        extern void StartDefaultTask(void *argument);
    #endif
#endif

/* Define prototype of global functions which are not declared by STM32CubeMX */
extern void SystemClock_Config(void);
extern void PeriphCommonClock_Config(void);

#endif
