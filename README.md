<a target="_blank" href="https://www.microchip.com/" id="top-of-page">
   <picture>
      <source media="(prefers-color-scheme: light)" srcset="images/mchp_logo_light.png" width="350">
      <source media="(prefers-color-scheme: dark)" srcset="images/mchp_logo_dark.png" width="350">
      <img alt="Microchip Technologies Inc." src="https://www.microchip.com/content/experience-fragments/mchp/en_us/site/header/master/_jcr_content/root/responsivegrid/header/logo.coreimg.100.300.png/1605828081463/microchip.png">
   </picture>
</a>

# Using the Physically Unclonable Function (PUF) Peripheral for Cryptography Operations

This example project uses the PIC32CM SG Curiosity Pro development kit to demonstrate various cryptography operations using the Physically Unclonable Function (PUF) peripheral on the PIC32CM SG devices — based on the Arm® Cortex®-M23 processor. This application also uses Arm® TrustZone® technology to secure interactions between sensitive data and non-secure interfaces. The demo shows the initialization process of the PUF and showcases three use cases: key generation, secure key storage, and random number generation. 

## Related Documentation
- [PIC32CM SG00 Product Page](https://www.microchip.com/en-us/products/microcontrollers/32-bit-mcus/pic32-sam/pic32cm-sg?utm_source=GitHub&utm_medium=TextLink&utm_campaign=MCU8_PIC32CM-SG00&utm_content=pic32cmsg-curiosity-pro-puf-demo-mplabx-harmony-github&utm_bu=MCU08)
- [PUF Driver API Reference Documentation](https://onlinedocs.microchip.com/g/GUID-A9E95541-F271-4250-8F08-1D617011D318)
- [PUF Driver User Guide](https://onlinedocs.microchip.com/g/GUID-E852DC14-0216-4491-859D-73E6B7FE6C7C)
- [PIC32CM SG00/GC00 Family Data Sheet](https://ww1.microchip.com/downloads/aemDocuments/documents/MCU32/ProductDocuments/DataSheets/PIC32CM-SG00-Family-Data-Sheet-DS60001921.pdf)
- [TrustZone for Cortex-M Documentation](https://developer.arm.com/documentation/100690/latest/)
  
## Software Used
- [MPLAB® X IDE v6.30](https://www.microchip.com/en-us/tools-resources/develop/mplab-x-ide?utm_source=GitHub&utm_medium=TextLink&utm_campaign=MCU8_PIC32CM-SG00&utm_content=pic32cmsg-curiosity-pro-puf-demo-mplabx-harmony-github&utm_bu=MCU08) 
- [MPLAB® XC32 v5.00](https://www.microchip.com/en-us/tools-resources/develop/mplab-xc-compilers/xc32?utm_source=GitHub&utm_medium=TextLink&utm_campaign=MCU8_PIC32CM-SG00&utm_content=pic32cmsg-curiosity-pro-puf-demo-mplabx-harmony-github&utm_bu=MCU08)
- [MCC® Harmony v3](https://www.microchip.com/en-us/tools-resources/configure/mplab-harmony?utm_source=GitHub&utm_medium=TextLink&utm_campaign=MCU8_PIC32CM-SG00&utm_content=pic32cmsg-curiosity-pro-puf-demo-mplabx-harmony-github&utm_bu=MCU08)
- [MPLAB® Data Visualizer](https://www.microchip.com/en-us/tools-resources/debug/mplab-data-visualizer?utm_source=GitHub&utm_medium=TextLink&utm_campaign=MCU8_PIC32CM-SG00&utm_content=pic32cmsg-curiosity-pro-puf-demo-mplabx-harmony-github&utm_bu=MCU08)


## Hardware Used
- [PIC32CM SG Curiosity Pro Development Kit](https://www.microchip.com/en-us/development-tool/ev53v42a?utm_source=GitHub&utm_medium=TextLink&utm_campaign=MCU8_PIC32CM-SG00&utm_content=pic32cmsg-curiosity-pro-puf-demo-mplabx-harmony-github&utm_bu=MCU08)  
![PIC32CM SG Curiosity Pro Development Kit](images/pic32cmsg-cpro.png)

## Operation
### What Is the Physically Unclonabe Function peripheral?
The Physically Unclonable Function (PUF) is a peripheral that uses the intrinsic, random physical variations from manufacturing to create a unique digital "fingerprint" or "root key" for a chip. This intrinsic key is essential for generating helper data known as the Activation Code (AC), which can be used to reconstruct the intrinsic PUF key for other key operations.

### What Is Arm® TrustZone?
TrustZone is a security feature available to some Arm Cortex-M products that enables users to protect not just sensitive data but also the code running inside the device. Critical security firmware, assets, and information can be isolated from the rest of the application. TrustZone enables the division of an application into a Secure zone and Non-Secure zone, with a secure gateway serving as an interface between the two zones. In this application, the code to run the HSM-lite accelerators is in the Secure Zone, with the rest of the application in the Non-Secure zone, as shown in Figure 3.

 **Figure 2.** TrustZone® Setup  
![figure3](images/trustzone.png)

### Demo Overview

#### **Demo 0: Initialize and Enroll SRAM PUF**
Initializes and enrolls the Physical Unclonable Function (PUF), creating the foundation needed for running subsequent demos. During enrollment, the PUF derives the device's intrinsic key from its unique physical characteristics. This intrinsic key is essential for generating helper data known as the Activation Code (AC), which can be used to reconstruct the intrinsic PUF key for other key operations.

*PUF Score: The enrollment process produces a quality metric called the PUF score, which indicates the reliability and uniqueness of the PUF response. A score of 0 represents perfect quality, meaning the PUF has optimal randomness and stability with no detected errors or weaknesses.*

 **Figure 3.** Initialization Output   
  ![Demo 0 - Initialization](images/demo_0.png)

#### **Demo 1: Key Generation and Regeneration**
Creates a cryptographic key three times throughout simulated power cycles using a PUF. Validates reproducibility by ensuring the keys are identical after each cycle.

**Figure 4.** Key Generation Output    
  ![Demo 1 - Key Generation](images/demo_1.png)

#### **Demo 2: Secure Storage (Wrap/Unwrap)**
- Data Wrap (Encrypts): Sensitive data, like passwords, is encrypted using a Physically Unclonable Function (PUF)-generated key. This prevents unauthorized access and protects the data from being disclosed.
- Data Unwrap (Decrypts): By decrypting the data after a power cycle, the system demonstrates that the sensitive information remains secured even when the device is powered off.

> **NOTE:** This demo simulates a power cycle by stopping/starting the PUF while keeping the Activation code (AC) and Key Code (KC) in RAM. For true persistent storage across power-off, the AC and KC must be stored in the Non-Volatile Memory (NVM)*.

**Figure 5.** Secure Key Storage Output  
  ![Demo 2 - Secure Storage](images/demo_2.png)

#### **Demo 3: Random Number Generation**
Produces cryptographically secure random bytes using PUF hardware, confirming that each generation yields unique data. These random values can be used for various cryptographic purposes such as Initialization Vectors (IVs), session keys, nonces, and other security parameters.

**Figure 6.** Random Number Generation Output  
  ![Demo 3 - Random Generation](images/demo_3.png)

## Opening Projects in MPLAB® X IDE
1. Clone or download this project from GitHub® to the local machine.
2. If downloaded as a `.zip` file, extract the files to a location preferably as close as possible to the root directory (e.g., C:/) before going to the next step.
3. In MPLAB X IDE, go to _File>Open Project_. Navigate to the location where the project was extracted and select the `puf-demo.X` project under the `msec-driver-puf-demo` folder. Click the **Open Project** button to open the project.
    
**Figure 5.** Opening the Project in MPLAB® X IDE  
![figure6](images/fig5.png)

## Running the Example Project in MPLAB® X IDE
1. Connect the Debug USB port of the PIC32CM SG00 Curiosity Pro evaluation kit to the PC using the Micro-USB to USB 2.0 cable.
2. Under the Projects window, right-click the `puf-demo` project name. 
3. Select Make and Program Device from the menu.
4. Under the **Output** tab, wait for the programming to complete.
5. Launch the MPLAB Data Visualizer by clicking the icon on the toolbar to view the output. 
6. In MPLAB Data Visualizer, find the Serial COM port  for the PIC32CM SG Curiosity Pro kit PICkit™ 4 on board. Click the **Display as text in the terminal** button to view the terminal output. 
   
**Figure 6.** Location of Display as Text Button  
![Display as text button](images/DisplayTerminal.png)

7. Press the **Reset** button on the PIC32CM SG00 Curiosity Pro board for the output to be visible in the MPLAB Data Visualizer terminal. 

**Figure 7.** Demo Output  
![output](images/output.png)

## Importing and Running the Project in Visual Studio Code® (VS Code®)
1. In VS Code, go to *File>Open Folder*. Navigate to the location where the project was extracted and open the `msec-driver-puf-demo` folder. Click the **Select Folder** button to open the project. The MPLAB Extension will automatically detect it as an MPLAB project. A pop-up window will appear to ask if you want to import the `puf-demo.X` project. Click **Yes** to import the project.  
>**Note:** VS Code will try to open the other folders in the workspace. It is safe to ignore these prompts.
2. Build the project by pressing **CTRL + Shift + P** and typing `MPLAB CMake: Clean and Build` in the VS Code Command Palette. Select the default configuration for `puf-demo.X`.
3. Run the project by pressing **CTRL + Shift + P** and typing `MPLAB: Program Device` in the VS Code Command Palette. Select the default configuration for `puf-demo.X`.
4. Verify that the programming has completed.

**Figure 8.** Program Complete  
![Program Complete](images/ProgramRunning.png)

5. To view the output, launch MPLAB Data Visualizer by pressing **CTRL + Shift + P** and typing `MPLAB: Data Visualizer` in the VS Code Command Palette.
6. In MPLAB Data Visualizer, find the Serial COM port for the PIC32CM SG Curiosity Pro kit PICkit™ 4 on board. Click the **Display as text in the terminal** button to view the terminal output. 
7. Press the **Reset** button on the PIC32CM SG00 Curiosity Pro board for the output to be visible in the MPLAB Data Visualizer terminal. 

**Figure 9.** Demo Output on VS Code®  
![output](images/outputvscode.png)

## Conclusion
The project effectively demonstrates secure cryptography operations utilizing the PUF peripheral and TrustZone technology on the PIC32CM SG family devices. Users are guided through practical examples of key management, secure storage, and cryptographically secure random number generation, emphasizing the importance of hardware-backed security and robust development tools. Overall, this project provides a comprehensive foundation for implementing advanced embedded security solutions with Microchip devices.

## Related Projects
For other security peripherals, check out the following example projects using the Hardware Security Module-Lite (HSM-Lite):
- [Single- and Multi-step Symmetric Encryption using the HSM-Lite AES Accelerator](https://github.com/microchip-pic-avr-examples/pic32cmsg-curiosity-pro-hsmlite-aes-mplabx-harmony.git) 
- [Single- and Multi-step Digest Computation using the HSM-Lite Hash Accelerator](https://github.com/microchip-pic-avr-examples/pic32cmsg-curiosity-pro-hsmlite-hash-mplabx-harmony.git) 
- [Digital Signature Generation and Verification using the HSM-Lite PKE Accelerator](https://github.com/microchip-pic-avr-examples/pic32cmsg-curiosity-pro-hsmlite-pke-mplabx-harmony.git)
- [Random Key Generation using the HSM-Lite's True Random Number Generator (TRNG)](https://github.com/microchip-pic-avr-examples/pic32cmsg-curiosity-pro-hsmlite-trng-mplabx-harmony.git)
- [Secure Message Transmission using HSM-Lite](https://github.com/microchip-pic-avr-examples/pic32cmsg-curiosity-pro-hsmlite-securemsg-mplabx-harmony.git)