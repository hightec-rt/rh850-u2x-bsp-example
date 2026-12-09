/**************************************************************************************************
 * SPDX-License-Identifier: BSL-1.0
 *
 * Copyright (C) 2015-2026 HighTec EDV-Systeme GmbH.
 * All rights reserved.
 *************************************************************************************************/

/**************************************************************************************************
 * DESCRIPTION:
 *
 *    Main interface file.
 *
 *************************************************************************************************/

#ifndef MAIN_H
#define MAIN_H


#if defined(STARTER_KIT_RH850_U2A)
#define RANDOM_WAIT_TIME_VALUE    (100000U)
#elif defined(TARGET_BOARD_RH850_U2B10)
#define RANDOM_WAIT_TIME_VALUE    (1000000U)
#endif


#endif
