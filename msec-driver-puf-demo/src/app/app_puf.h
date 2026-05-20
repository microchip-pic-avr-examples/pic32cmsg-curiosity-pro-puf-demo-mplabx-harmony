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
 * @file        app_puf.h
 * @ingroup     puf_demo
 * @brief       Header file for PUF demonstration application.
 * @details
 * This header file provides function prototypes and definitions for the
 * PUF demonstration application including key generation, secure storage,
 * and random number generation demos.
 *
 */

#ifndef APP_PUF_H
#define APP_PUF_H

#define RESET_COLOR "\033""[0m"
#define RED "\033""[1;31m"
#define GREEN "\033""[1;32m"
#define BLUE "\033""[1;34m"
#define MAG "\033""[1;35m"

/**
 * @brief Demo 0: Initialize and Enroll PUF
 *
 * Initializes the Physical Unclonable Function (PUF) and performs enrollment.
 */
void APP_PUF_InitializeDemo(void);

/**
 * @brief Demo 1: Key Generation and Regeneration using PUF
 *
 * Generates a cryptographic key three times across simulated power cycles
 * using the PUF and verifies that all generated keys are identical,
 * demonstrating PUF key reproducibility.
 */
void APP_PUF_KeyGenerationAndRegeneration(void);

/**
 * @brief Demo 2: Secure Storage using Wrap/Unwrap
 *
 * Demonstrates secure storage of sensitive data by encrypting and decrypting
 * (wrap/unwrap) using a key generated from the PUF.
 * Shows how PUF-based encryption protects sensitive information in memory or flash.
 */
void APP_PUF_SecureStorageWithPUF(void);

/**
 * @brief Demo 3: Random Number Generation
 *
 * Demonstrates generating cryptographically secure random numbers using PUF hardware
 * and verifies that each generation is unique.
 */
void APP_PUF_RandomNumberGeneration(void);

#endif /* APP_PUF_H */