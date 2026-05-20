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
 * @file        nonsecure_entry.h
 * @defgroup    puf_demo
 * @brief       Function prototype declarations for Non-secure callable functions.
 * @details
 * This header file declares all secure callable functions that can be invoked
 * from the non-secure world in a TrustZone-enabled project. These include
 * operations related to the Physically Unclonable Function (PUF) driver and
 * controlled access to secure peripherals. Only explicitly declared functions
 * in this file are accessible from the non-secure application, ensuring
 * isolation and integrity of the secure world.
 */

#ifndef NONSECURE_ENTRY_H_
#define NONSECURE_ENTRY_H_

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @typedef drv_puf_result_t
 * @brief Enumeration for Result codes for PUF operations and register management.
 */
typedef enum
{
    DRV_PUF_RES_OK                        = 0x00U, /**< Last operation was successful or operation is in progress */
    DRV_PUF_RES_REGISTER_ERR              = 0x01U, /**< Error in register management */
    DRV_PUF_RES_GENERIC_ERR               = 0xD0U, /**< A generic error occurred */
    DRV_PUF_RES_PARAM_ERR                 = 0xD1U, /**< Parameter to function is not correct, e.g. null pointer */
    DRV_PUF_RES_CMD_NOT_ALLOWED_ERR       = 0xD2U, /**< Command is not allowed */
    DRV_PUF_RES_CMD_REJECTED_ERR          = 0xD3U, /**< Command was rejected */
    DRV_PUF_RES_BIST_ERR                  = 0xD4U, /**< BIST failed */
    DRV_PUF_RES_TRANSFER_ABORTED_ERR      = 0xD5U, /**< QuiddiKey aborted transfer of data input or output */
    DRV_PUF_RES_WRONG_AC_ERR              = 0xF0U, /**< The provided AC is not for the current product/version */
    DRV_PUF_RES_WRONG_AC_PH2_ERR          = 0xF1U, /**< The AC in the second phase is not for the current product/version */
    DRV_PUF_RES_AC_CORRUPTED_ERR          = 0xF2U, /**< The provided AC is corrupted */
    DRV_PUF_RES_AC_CORRUPTED_PH2_ERR      = 0xF3U, /**< The AC in the second phase is corrupted */
    DRV_PUF_RES_AC_AUTH_FAILED_ERR        = 0xF4U, /**< Authentication of the provided AC failed */
    DRV_PUF_RES_AC_AUTH_FAILED_PH2_ERR    = 0xF5U, /**< Authentication of the provided AC failed in the second phase */
    DRV_PUF_RES_QUALITY_ERR               = 0xF6U, /**< PUF quality verification fails */
    DRV_PUF_RES_CONTEXT_ERR               = 0xF7U, /**< An incorrect or unsupported context is provided */
    DRV_PUF_RES_DESTINATION_ERR           = 0xF8U, /**< A data destination was set that is not allowed */
    DRV_PUF_RES_FAILURE_SRAM_ERR          = 0xFFU, /**< PUF SRAM access has failed */
} drv_puf_result_t;

// Section: PUF Initialization and Control Veneer Functions
/**
 * @brief Initialize PUF hardware
 * @return Result code (0x00 = success)
 */
extern drv_puf_result_t secure_PUF_Initialize(void);

/**
 * @brief Start PUF hardware
 * @return Result code (0x00 = success)
 */
extern drv_puf_result_t secure_PUF_Start(void);

/**
 * @brief Stop PUF hardware
 * @return Result code (0x00 = success)
 */
extern drv_puf_result_t secure_PUF_Stop(void);

// Section: PUF Enrollment and Reconstruction Veneer Functions
/**
 * @brief Enroll PUF (first-time setup)
 * @param pufScore Pointer to store PUF quality score
 * @return Result code (0x00 = success)
 */
extern drv_puf_result_t secure_PUF_Enroll(uint8_t *pufScore);

/**
 * @brief Reconstruct PUF after power cycle
 * @param pufScore Pointer to store PUF quality score
 * @return Result code (0x00 = success)
 */
extern drv_puf_result_t secure_PUF_Reconstruct(uint8_t *pufScore);

// Section: PUF Key Generation Veneer Functions
/**
 * @brief Generate a 256-bit key using PUF
 * @param key Pointer to buffer for 32-byte key (must be in non-secure memory)
 * @return Result code (0x00 = success)
 */
extern drv_puf_result_t secure_PUF_GenerateKey(uint8_t *key);

// Section: PUF Data Wrap/Unwrap Veneer Functions
/**
 * @brief Wrap (encrypt) data using PUF
 * @param data Pointer to plaintext data (must be in non-secure memory)
 * @param dataSize Size of data in bytes (max 32 bytes)
 * @return Result code (0x00 = success)
 */
extern drv_puf_result_t secure_PUF_WrapData(const uint8_t *data, size_t dataSize);

/**
 * @brief Unwrap (decrypt) data using PUF
 * @param data Pointer to buffer for recovered data (must be in non-secure memory)
 * @param dataSize Pointer to store size of recovered data
 * @return Result code (0x00 = success)
 */
extern drv_puf_result_t secure_PUF_UnwrapData(uint8_t *data, size_t *dataSize);

// Section: PUF Random Number Generation Veneer Functions
/**
 * @brief Generate random data using PUF
 * @param buffer Pointer to buffer for random data (must be in non-secure memory)
 * @param size Size of random data to generate in bytes
 * @return Result code (0x00 = success)
 */
extern drv_puf_result_t secure_PUF_GenerateRandom(uint8_t *buffer, size_t size);

#ifdef __cplusplus
}
#endif

#endif /* NONSECURE_ENTRY_H_ */