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
 * @file        nonsecure_entry.c
 * @defgroup    puf_demo
 * @brief       Implements hooks for Non-secure application.
 * @details     This file implements Non-secure callable functions in the Secure
 *              project. Compiled with -mcmse as part of the Secure project only.
 *
 * MISRA C:2025 Deviations:
 *
 *   Rule 8.4 - Required
 *     Description: A compatible declaration shall be visible when an object or
 *                  function with external linkage is defined.
 *     Justification: Inherent characteristic of the Microchip MPLAB X TrustZone
 *                    dual-project architecture. The secure_PUF_* functions have
 *                    the cmse_nonsecure_entry attribute, which makes them
 *                    Non-secure Callable (NSC) entry points exposed to the
 *                    Non-secure project at link time. The Secure project
 *                    headers cannot be included directly in the Non-secure
 *                    project without causing redefinition errors with drv_puf.h.
 *     Scope: All secure_PUF_* entry point definitions.
 *
 *   Rule 11.8 - Required
 *     Description: A conversion shall not remove any const, volatile or _Atomic
 *                  qualification from the type pointed to by a pointer.
 *     Justification: cmse_check_address_range() accepts a (void *) parameter.
 *                    The const qualifier on the input pointer must be cast away
 *                    to call this CMSE intrinsic. The function performs a
 *                    read-only address range check; no writes occur through the
 *                    cast pointer.
 *     Scope: The (void *) cast in isNonSecureMemory.
 */

#include "definitions.h"
#include <string.h>
#include <stddef.h>
#include <arm_cmse.h>
#include "puf04891_pic32cmsg/drv_puf.h"

// *****************************************************************************
// Section: Private Variables - All sensitive data stays in SECURE memory
// *****************************************************************************

static uint8_t s_activationCode[DRV_PUF_ACTIVATION_CODE_SIZE];

static uint8_t s_wrappedKeyCode[DRV_PUF_KEY_CODE_SIZE(256)];
static size_t  s_wrappedDataSize = 0U;

static bool s_pufInitialized = false;
static bool s_pufEnrolled    = false;

// *****************************************************************************
// Section: Private Helper Functions
// *****************************************************************************

/**
 * @brief Verify that a pointer range is in non-secure memory.
 * @param ptr  Pointer to the start of the region
 * @param size Size of the memory region in bytes
 * @return true if the entire range is valid non-secure memory
 */
static bool isNonSecureMemory(const void *ptr, size_t size)
{
    bool valid = false;

    if (ptr != NULL)
    {
        /* MISRA Rule 11.8: see file header. */
        valid = (cmse_check_address_range((void *)ptr, size, CMSE_NONSECURE) != NULL);
    }

    return valid;
}

// *****************************************************************************
// Section: PUF Initialization and Control Veneer Functions
// *****************************************************************************

/**
 * @brief Initialize PUF hardware.
 * @return drv_puf_result_t status code
 */
/* MISRA Rule 8.4: see file header. */
drv_puf_result_t __attribute__((cmse_nonsecure_entry)) secure_PUF_Initialize(void)
{
    drv_puf_result_t result;
    drv_puf_init_t   pufInitConfig;

    pufInitConfig.pufRegs = PUF_REGS;
    pufInitConfig.qkRegs  = (uint32_t *)(PUF_BASE_ADDRESS + 0x200U);

    result = DRV_PUF_Initialize(&pufInitConfig);

    if (result == DRV_PUF_RES_OK)
    {
        result = DRV_PUF_SoftReset();
    }

    if (result == DRV_PUF_RES_OK)
    {
        result = DRV_PUF_SramPwrSwitchDisable(960000U);
    }

    if (result == DRV_PUF_RES_OK)
    {
        s_pufInitialized = true;
    }

    return result;
}

/**
 * @brief Start PUF hardware.
 * @return drv_puf_result_t status code
 */
/* MISRA Rule 8.4: see file header. */
drv_puf_result_t __attribute__((cmse_nonsecure_entry)) secure_PUF_Start(void)
{
    drv_puf_result_t result = DRV_PUF_RES_CMD_NOT_ALLOWED_ERR;
    drv_puf_start_t  pufStartConfig;

    if (s_pufInitialized)
    {
        pufStartConfig.initSramPwrSwEnable = true;
        pufStartConfig.initSramPwrUpTime   = 24000U;
        pufStartConfig.initCmdDisableMask  = 0U;
        pufStartConfig.initPrivAccess      = false;

        result = DRV_PUF_Start(&pufStartConfig);
    }

    return result;
}

/**
 * @brief Stop PUF hardware.
 * @return drv_puf_result_t status code
 */
/* MISRA Rule 8.4: see file header. */
drv_puf_result_t __attribute__((cmse_nonsecure_entry)) secure_PUF_Stop(void)
{
    drv_puf_result_t stopResult    = DRV_PUF_StopCmd();
    drv_puf_result_t disableResult = DRV_PUF_Disable();

    return (stopResult != DRV_PUF_RES_OK) ? stopResult : disableResult;
}

// *****************************************************************************
// Section: PUF Enrollment and Reconstruction Veneer Functions
// *****************************************************************************

/**
 * @brief Enroll PUF (first-time setup).
 * @param pufScore Pointer to non-secure buffer that receives the quality score
 * @return drv_puf_result_t status code
 */
/* MISRA Rule 8.4: see file header. */
drv_puf_result_t __attribute__((cmse_nonsecure_entry)) secure_PUF_Enroll(uint8_t *pufScore)
{
    drv_puf_result_t result = DRV_PUF_RES_PARAM_ERR;

    if (isNonSecureMemory(pufScore, sizeof(uint8_t)))
    {
        result = DRV_PUF_EnrollCmd(s_activationCode, pufScore);
        if (result == DRV_PUF_RES_OK)
        {
            s_pufEnrolled = true;
        }
    }

    return result;
}

/**
 * @brief Reconstruct PUF after power cycle.
 * @param pufScore Pointer to non-secure buffer that receives the quality score
 * @return drv_puf_result_t status code
 */
/* MISRA Rule 8.4: see file header. */
drv_puf_result_t __attribute__((cmse_nonsecure_entry)) secure_PUF_Reconstruct(uint8_t *pufScore)
{
    drv_puf_result_t result = DRV_PUF_RES_PARAM_ERR;

    if (isNonSecureMemory(pufScore, sizeof(uint8_t)))
    {
        if (s_pufEnrolled)
        {
            result = DRV_PUF_ReconstructCmd(s_activationCode, pufScore);
        }
        else
        {
            result = DRV_PUF_RES_CMD_NOT_ALLOWED_ERR;
        }
    }

    return result;
}

// *****************************************************************************
// Section: PUF Key Generation Veneer Functions
// *****************************************************************************

/**
 * @brief Generate a 256-bit key using PUF.
 * @param key Pointer to non-secure 32-byte output buffer
 * @return drv_puf_result_t status code
 */
/* MISRA Rule 8.4: see file header. */
drv_puf_result_t __attribute__((cmse_nonsecure_entry)) secure_PUF_GenerateKey(uint8_t *key)
{
    drv_puf_result_t result = DRV_PUF_RES_PARAM_ERR;

    if (isNonSecureMemory(key, 32U))
    {
        result = DRV_PUF_GetKeyCmd(
            256U,
            DRV_PUF_KEY_SCOPE_REG,
            DRV_PUF_KEY_SCOPE_REG,
            0x12345678U,
            0xABCDEF00U,
            DRV_PUF_DATA_DEST_REG,
            key
        );
    }

    return result;
}

// *****************************************************************************
// Section: PUF Data Wrap/Unwrap Veneer Functions
// *****************************************************************************

/**
 * @brief Wrap (encrypt) data using PUF.
 * @param data     Pointer to non-secure source data
 * @param dataSize Number of bytes to wrap (max 32)
 * @return drv_puf_result_t status code
 */
/* MISRA Rule 8.4: see file header. */
drv_puf_result_t __attribute__((cmse_nonsecure_entry))
secure_PUF_WrapData(const uint8_t *data, size_t dataSize)
{
    drv_puf_result_t result = DRV_PUF_RES_PARAM_ERR;
    uint8_t tempKey[32];

    if (isNonSecureMemory(data, dataSize) && (dataSize <= 32U))
    {
        (void)memset(tempKey, 0, sizeof(tempKey));
        (void)memcpy(tempKey, data, dataSize);

        result = DRV_PUF_WrapCmd(
            256U,
            DRV_PUF_KEY_SCOPE_REG,
            DRV_PUF_KEY_SCOPE_REG,
            0x12345678U,
            0xABCDEF00U,
            tempKey,
            s_wrappedKeyCode
        );

        if (result == DRV_PUF_RES_OK)
        {
            s_wrappedDataSize = dataSize;
        }

        (void)memset(tempKey, 0, sizeof(tempKey));
    }

    return result;
}

/**
 * @brief Unwrap (decrypt) data using PUF.
 * @param data     Pointer to non-secure 32-byte output buffer
 * @param dataSize Pointer to non-secure size_t that receives recovered byte count
 * @return drv_puf_result_t status code
 */
/* MISRA Rule 8.4: see file header. */
drv_puf_result_t __attribute__((cmse_nonsecure_entry))
secure_PUF_UnwrapData(uint8_t *data, size_t *dataSize)
{
    drv_puf_result_t result = DRV_PUF_RES_PARAM_ERR;
    uint8_t tempKey[32];

    if (isNonSecureMemory(data, 32U) && isNonSecureMemory(dataSize, sizeof(size_t)))
    {
        if (s_wrappedDataSize == 0U)
        {
            result = DRV_PUF_RES_CMD_NOT_ALLOWED_ERR;
        }
        else
        {
            result = DRV_PUF_UnwrapCmd(
                s_wrappedKeyCode,
                DRV_PUF_DATA_DEST_REG,
                tempKey
            );

            if (result == DRV_PUF_RES_OK)
            {
                (void)memcpy(data, tempKey, s_wrappedDataSize);
                *dataSize = s_wrappedDataSize;
                (void)memset(tempKey, 0, sizeof(tempKey));
            }
        }
    }

    return result;
}

// *****************************************************************************
// Section: PUF Random Number Generation Veneer Functions
// *****************************************************************************

/**
 * @brief Generate random data using PUF.
 * @param buffer Pointer to non-secure output buffer
 * @param size   Number of random bytes to generate
 * @return drv_puf_result_t status code
 */
/* MISRA Rule 8.4: see file header. */
drv_puf_result_t __attribute__((cmse_nonsecure_entry))
secure_PUF_GenerateRandom(uint8_t *buffer, size_t size)
{
    drv_puf_result_t result = DRV_PUF_RES_PARAM_ERR;

    if (isNonSecureMemory(buffer, size))
    {
        uint16_t sizeBits = (uint16_t)(size * 8U);

        result = DRV_PUF_GenerateRandomCmd(
            sizeBits,
            DRV_PUF_DATA_DEST_REG,
            buffer
        );
    }

    return result;
}

/* End of File */