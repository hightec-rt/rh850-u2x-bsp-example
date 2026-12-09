/**************************************************************************************************
 * SPDX-License-Identifier: BSL-1.0
 *
 * Copyright (C) 2015-2026 HighTec EDV-Systeme GmbH.
 * All rights reserved.
 *************************************************************************************************/

/**************************************************************************************************
 * @file
 *
 * @brief Application core specific main file.
 *
 *************************************************************************************************/

#include <stdint.h>
#include "main.h"
#include "bsp.h"


#if (UC_NB_CORES > 0U)

/* Global variables without a section definition are placed into Self RAM. */
static volatile       uint32_t self_bss_var;
static volatile       uint32_t self_data_var = 10000U;

/* Constants remain in FLASH */
static volatile const uint32_t rodata_var = 2U;

/* Global variables with section definitions like this placed into Cluster RAM */
TOOLCHAIN_SECTION_BSS_START(".pe0.bss")
static volatile uint32_t pe0_bss_var;
TOOLCHAIN_SECTION_BSS_END()

TOOLCHAIN_SECTION_DATA_START(".pe0.data")
static volatile uint32_t pe0_data_var = 10000U;
TOOLCHAIN_SECTION_DATA_END()


/**
 * @brief OSTM0 Interrupt Handler
 *
 */
#if defined(STARTER_KIT_RH850_U2A)
__attribute__((interrupt_handler("eiint"))) void isr_eiint199(void)
#elif defined(TARGET_BOARD_RH850_U2B10)
__attribute__((interrupt_handler("eiint"))) void isr_eiint360(void)
#endif
{
    /* Toggle LED */
    bsp_board_led_Set(BOARD_LED_1, BOARD_LED_SET_TOGGLE);
}


void main_pe0(void)
{
    /* Enable interrupts */
    TOOLCHAIN_ENABLE_INTERRUPTS();

    /* Initialize LEDs */
    bsp_board_led_InitAll(BOARD_LED_SET_OFF);

    /* Start all PEs */
    bsp_board_reset_controller_StartAllPE();

    /* Initialize OS Timers */
    bsp_board_ostm_InitAll();

    for (;;)
    {
        uint32_t i;

        /* Wait some time */
        for (i = 0U; i < RANDOM_WAIT_TIME_VALUE; i++) {__builtin_v850_snooze();}

        /* Update global variables */
        self_bss_var += rodata_var;
        self_data_var += rodata_var;
        pe0_bss_var += rodata_var;
        pe0_data_var += rodata_var;
    }
}

#endif /* CORE 0 */
