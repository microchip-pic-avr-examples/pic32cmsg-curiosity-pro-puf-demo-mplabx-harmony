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
 * @file        app_puf.c
 * @ingroup     puf_demo
 * @brief       Implementation of PUF demonstration application.
 * @details
 * This file contains the implementation of PUF (Physical Unclonable Function)
 * demonstration functions, including key generation, secure storage, and
 * random number generation.
 *
 * MISRA C:2025 Deviations:
 *
 *   Rule 21.6 - Required
 *     Description: The standard library input/output functions shall not be used.
 *     Justification: printf() is required for UART-based demo output.
 *     Scope: All printf() call sites in this file.
 */

#include "definitions.h"
#include "app_puf.h"
#include <string.h>
#include "trustZone/nonsecure_entry.h"

extern void SYSTICK_DelayMs(uint32_t delay_ms);

/**
 * @brief Reports an error message and code, then halts execution.
 */
static void reportErrorAndHold(const char *errorMsg, drv_puf_result_t errorCode)
{
    (void)printf(RED"\r\n*** ERROR: %s (0x%02X) ***\r\n"RESET_COLOR, errorMsg, errorCode);
    while (true)
    {
        SYSTICK_DelayMs(1000U);
        LED_RED_Toggle();
    }
}

/**
 * @brief Prints a buffer as a hexadecimal string with a label.
 */
static void printHexBuffer(const char *label, const uint8_t *buffer, size_t size)
{
    (void)printf("%s: ", label);
    for (size_t i = 0U; i < size; i++)
    {
        (void)printf("%02X", buffer[i]);
    }
    (void)printf("\r\n");
}

void APP_PUF_InitializeDemo(void)
{
    drv_puf_result_t result;
    uint8_t pufScore;

    (void)printf("\r\n--------------------------------------------------------\r\n");
    (void)printf(BLUE"  DEMO 0: Initialize and Enroll PUF\r\n"RESET_COLOR);
    (void)printf("---------------------------------------------------------\r\n");

    (void)printf("\r\n=== STEP 1: PUF Initialization ===\r\n");
    (void)printf("Initializing PUF...\r\n");
    result = secure_PUF_Initialize();
    if (result != DRV_PUF_RES_OK)
    {
        reportErrorAndHold("PUF Initialization failed", result);
    }

    result = secure_PUF_Start();
    if (result != DRV_PUF_RES_OK)
    {
        reportErrorAndHold("PUF start failed", result);
    }
    (void)printf("PUF initialized successfully!\r\n");

    (void)printf("\r\n=== STEP 2: PUF Enrollment ===\r\n");
    (void)printf("Enrolling PUF...\r\n");
    result = secure_PUF_Enroll(&pufScore);
    if (result != DRV_PUF_RES_OK)
    {
        reportErrorAndHold("PUF enroll failed", result);
    }
    (void)printf("PUF enrolled successfully! (Score: %d)\r\n", pufScore);
}

void APP_PUF_KeyGenerationAndRegeneration(void)
{
    drv_puf_result_t result;
    uint8_t key1[32];
    uint8_t key2[32];
    uint8_t key3[32];
    uint8_t pufScore;

    (void)printf("\r\n--------------------------------------------------------\r\n");
    (void)printf(BLUE"  DEMO 1: Key Generation and Regeneration\r\n"RESET_COLOR);
    (void)printf("---------------------------------------------------------\r\n");
    (void)printf("This demo generates cryptographic keys 3 times with power cycles\r\n");
    (void)printf("and verifies they are all identical.\r\n");
    (void)printf("--------------------------------------------------------\r\n");

    (void)printf("\r\n=== STEP 1: Generate Key #1 ===\r\n");
    result = secure_PUF_GenerateKey(key1);
    if (result != DRV_PUF_RES_OK)
    {
        reportErrorAndHold("Key gen #1 failed", result);
    }
    printHexBuffer("Key #1", key1, 32U);

    (void)printf("\r\n=== STEP 2: Power Cycle #1 ===\r\n");
    (void)printf("Simulating power cycle...\r\n");
    result = secure_PUF_Stop();
    if (result != DRV_PUF_RES_OK)
    {
        reportErrorAndHold("PUF stop failed", result);
    }
    result = secure_PUF_Start();
    if (result != DRV_PUF_RES_OK)
    {
        reportErrorAndHold("PUF start failed", result);
    }
    result = secure_PUF_Reconstruct(&pufScore);
    if (result != DRV_PUF_RES_OK)
    {
        reportErrorAndHold("PUF reconstruct failed", result);
    }
    (void)printf("PUF reconstructed! (Score: %d)\r\n", pufScore);

    (void)printf("\r\n=== STEP 3: Generate Key #2 ===\r\n");
    result = secure_PUF_GenerateKey(key2);
    if (result != DRV_PUF_RES_OK)
    {
        reportErrorAndHold("Key gen #2 failed", result);
    }
    printHexBuffer("Key #2", key2, 32U);

    (void)printf("\r\n=== STEP 4: Power Cycle #2 ===\r\n");
    (void)printf("Simulating power cycle...\r\n");
    (void)secure_PUF_Stop();
    (void)secure_PUF_Start();
    (void)secure_PUF_Reconstruct(&pufScore);
    (void)printf("PUF reconstructed! (Score: %d)\r\n", pufScore);

    (void)printf("\r\n=== STEP 5: Generate Key #3 ===\r\n");
    result = secure_PUF_GenerateKey(key3);
    if (result != DRV_PUF_RES_OK)
    {
        reportErrorAndHold("Key gen #3 failed", result);
    }
    printHexBuffer("Key #3", key3, 32U);

    (void)printf("\r\n=== STEP 6: Verification ===\r\n");
    bool key1_eq_key2 = (memcmp(key1, key2, 32U) == 0);
    bool key2_eq_key3 = (memcmp(key2, key3, 32U) == 0);
    bool all_match    = key1_eq_key2 && key2_eq_key3;
    (void)printf("All keys identical? %s\r\n", all_match ? "YES" : "NO");

    if (all_match)
    {
        (void)printf(GREEN"\r\n*** DEMO 1 PASSED: Keys are reproducible! ***\r\n"RESET_COLOR);
    }
    else
    {
        (void)printf(RED"\r\n*** DEMO 1 FAILED: Keys do not match! ***\r\n"RESET_COLOR);
    }

    (void)printf("========================================================\r\n");
}

void APP_PUF_SecureStorageWithPUF(void)
{
    drv_puf_result_t result;
    const char *secretPassword = "secretData_or_passwords_or_keys";
    uint8_t plainData[32];
    uint8_t recoveredData[32];
    size_t recoveredSize;
    uint8_t pufScore;

    (void)printf("\r\n--------------------------------------------------------\r\n");
    (void)printf(BLUE"  DEMO 2: Secure Data Storage with PUF Wrap/Unwrap\r\n"RESET_COLOR);
    (void)printf("--------------------------------------------------------\r\n");
    (void)printf("This demo shows runtime secure storage using PUF encryption.\r\n");
    (void)printf("Data is protected in memory during execution.\r\n");
    (void)printf("NOTE: Demonstrates wrap/unwrap flow without NVM persistence.\r\n");

    (void)printf("\r\n=== STEP 1: Prepare Sensitive Data ===\r\n");
    (void)memset(plainData, 0, sizeof(plainData));
    (void)strcpy((char *)plainData, secretPassword);
    size_t dataSize = strlen(secretPassword) + 1U;

    (void)printf("Sensitive Data to Store: \"%s\"\r\n", secretPassword);
    printHexBuffer("Plaintext", plainData, dataSize);

    (void)printf("\r\n=== STEP 2: Wrap Data for Secure Storage ===\r\n");
    result = secure_PUF_WrapData(plainData, dataSize);
    if (result != DRV_PUF_RES_OK)
    {
        reportErrorAndHold("Wrap data failed", result);
    }
    (void)printf(" Data wrapped successfully!\r\n");

    (void)printf("\r\n=== STEP 3: Clear Plaintext from Memory ===\r\n");
    (void)memset(plainData, 0, sizeof(plainData));
    (void)printf(" Plaintext cleared from memory\r\n");
    printHexBuffer("Cleared Memory", plainData, 16U);

    (void)printf("\r\n=== STEP 4: Simulate Power Cycle ===\r\n");
    (void)printf("(Wrapped data persists in storage)\r\n");
    result = secure_PUF_Stop();
    if (result != DRV_PUF_RES_OK)
    {
        reportErrorAndHold("PUF stop failed", result);
    }
    result = secure_PUF_Start();
    if (result != DRV_PUF_RES_OK)
    {
        reportErrorAndHold("PUF start failed", result);
    }
    result = secure_PUF_Reconstruct(&pufScore);
    if (result != DRV_PUF_RES_OK)
    {
        reportErrorAndHold("PUF reconstruct failed", result);
    }
    (void)printf(" PUF reconstructed (Score: %d)\r\n", pufScore);

    (void)printf("\r\n=== STEP 5: Unwrap Data from Secure Storage ===\r\n");
    (void)memset(recoveredData, 0, sizeof(recoveredData));
    result = secure_PUF_UnwrapData(recoveredData, &recoveredSize);
    if (result != DRV_PUF_RES_OK)
    {
        reportErrorAndHold("Unwrap failed", result);
    }
    (void)printf(" Data unwrapped successfully!\r\n");
    printHexBuffer("Recovered", recoveredData, recoveredSize);
    (void)printf("Recovered Data: \"%s\"\r\n", (char *)recoveredData);

    (void)printf("\r\n=== STEP 6: Verification ===\r\n");
    bool match = (strcmp((char *)recoveredData, secretPassword) == 0);
    (void)printf("Original  : \"%s\"\r\n", secretPassword);
    (void)printf("Recovered : \"%s\"\r\n", (char *)recoveredData);
    (void)printf("Matched? %s\r\n", match ? "YES" : "NO");

    if (match)
    {
        (void)printf(GREEN"\r\n*** DEMO 2 PASSED: Secure storage works! ***\r\n"RESET_COLOR);
    }
    else
    {
        (void)printf(RED"\r\n*** DEMO 2 FAILED: Data mismatch! ***\r\n"RESET_COLOR);
    }

    (void)printf("========================================================\r\n");
}

void APP_PUF_RandomNumberGeneration(void)
{
    drv_puf_result_t result;
    uint8_t random1[16];
    uint8_t random2[16];
    uint8_t random3[8];

    (void)printf("\r\n--------------------------------------------------------\r\n");
    (void)printf(BLUE"  DEMO 3: Random Number Generation\r\n"RESET_COLOR);
    (void)printf("----------------------------------------------------------\r\n");
    (void)printf("This demo generates random data using PUF hardware\r\n");
    (void)printf("and verifies that each generation is unique.\r\n");
    (void)printf("------------------------------------------------------------\r\n");

    (void)printf("\r\n=== STEP 1: Generate Random #1 (16 bytes) ===\r\n");
    result = secure_PUF_GenerateRandom(random1, 16U);
    if (result != DRV_PUF_RES_OK)
    {
        reportErrorAndHold("Random gen #1 failed", result);
    }
    printHexBuffer("Random #1", random1, 16U);

    (void)printf("\r\n=== STEP 2: Generate Random #2 (16 bytes) ===\r\n");
    result = secure_PUF_GenerateRandom(random2, 16U);
    if (result != DRV_PUF_RES_OK)
    {
        reportErrorAndHold("Random gen #2 failed", result);
    }
    printHexBuffer("Random #2", random2, 16U);

    (void)printf("\r\n=== STEP 3: Generate Random #3 (8 bytes) ===\r\n");
    result = secure_PUF_GenerateRandom(random3, 8U);
    if (result != DRV_PUF_RES_OK)
    {
        reportErrorAndHold("Random gen #3 failed", result);
    }
    printHexBuffer("Random #3", random3, 8U);

    (void)printf("\r\n=== STEP 4: Verification ===\r\n");
    bool different = (memcmp(random1, random2, 16U) != 0);
    (void)printf("Random #1 == Random #2: %s\r\n", different ? "NO (Good!)" : "YES (Bad!)");

    if (different)
    {
        (void)printf(GREEN"\r\n*** DEMO 3 PASSED: Random numbers are unique! ***\r\n"RESET_COLOR);
    }
    else
    {
        (void)printf(RED"\r\n*** DEMO 3 FAILED: Random numbers are identical! ***\r\n"RESET_COLOR);
    }

    (void)printf("========================================================\r\n");
}

/* End of File */