/**
 * Copyright (C) 2026 Microchip Technology Inc. and its subsidiaries.
 *
 * Subject to your compliance with these terms, you may use Microchip
 * software and any derivatives exclusively with Microchip products.
 * It is your responsibility to comply with third party license terms
 * applicable to your use of third party software (including open
 * source software) that may accompany Microchip software.
 *
 * THIS SOFTWARE IS SUPPLIED BY MICROCHIP "AS IS". NO WARRANTIES,
 * WHETHER EXPRESS, IMPLIED OR STATUTORY, APPLY TO THIS SOFTWARE,
 * INCLUDING ANY IMPLIED WARRANTIES OF NON-INFRINGEMENT,
 * MERCHANTABILITY, AND FITNESS FOR A PARTICULAR PURPOSE.
 *
 * IN NO EVENT WILL MICROCHIP BE LIABLE FOR ANY INDIRECT, SPECIAL,
 * PUNITIVE, INCIDENTAL OR CONSEQUENTIAL LOSS, DAMAGE, COST OR EXPENSE
 * OF ANY KIND WHATSOEVER RELATED TO THE SOFTWARE, HOWEVER CAUSED,
 * EVEN IF MICROCHIP HAS BEEN ADVISED OF THE POSSIBILITY OR THE
 * DAMAGES ARE FORESEEABLE. TO THE FULLEST EXTENT ALLOWED BY LAW,
 * MICROCHIP'S TOTAL LIABILITY ON ALL CLAIMS IN ANY WAY RELATED TO
 * THIS SOFTWARE WILL NOT EXCEED THE AMOUNT OF FEES, IF ANY, THAT YOU
 * HAVE PAID DIRECTLY TO MICROCHIP FOR THIS SOFTWARE.
 *
 * @file        main.c
 * @defgroup    puf_demo
 * @brief       This file contains the "main" function for a project.
 *
 * MISRA C:2025 Deviations:
 *
 *   Rule 21.6 - Required
 *     Description: The standard library input/output functions shall not be used.
 *     Justification: printf() is required for UART-based demo output.
 *     Scope: All printf() call sites in this file.
 */

#include <stdlib.h>
#include "definitions.h"
#include "app_puf.h"

int main(void)
{
    SYS_Initialize(NULL);
    SYSTICK_TimerStart();

    (void)printf("\r\n");
    (void)printf(MAG"\r\n ***************************** PUF TrustZone Demo Application ********************************\r\n"RESET_COLOR);
    (void)printf(MAG"\r\n ********************* Non-Secure World <-> Secure World Communication ***********************\r\n"RESET_COLOR);
    (void)printf("\r\n");
    SYSTICK_DelayMs(1000);

    APP_PUF_InitializeDemo();
    SYSTICK_DelayMs(2000);

    APP_PUF_KeyGenerationAndRegeneration();
    SYSTICK_DelayMs(2000);

    APP_PUF_SecureStorageWithPUF();
    SYSTICK_DelayMs(2000);

    APP_PUF_RandomNumberGeneration();
    SYSTICK_DelayMs(2000);

    (void)printf(MAG"\r\n ********************************** All PUF Demos Complete ************************************"RESET_COLOR);

    while (true)
    {
        SYSTICK_DelayMs(1000);
        SYS_Tasks();
    }

    return (EXIT_FAILURE);
}