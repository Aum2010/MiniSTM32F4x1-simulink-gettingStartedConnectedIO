/* Copyright 2021-2025 The MathWorks, Inc. */
/******************************************************************************
* Includes
*******************************************************************************/
#include "MW_target_hardware_resources.h"
#include "main.h"
#include "stm_adc_ll.h"
#include "string.h"

#if defined(STM32WB) && defined(ADC_SUPPORT_2_5_MSPS)  || defined(STM32G0)
#define MW_ADC_INJ_SUPPORTED 0
#else
#define MW_ADC_INJ_SUPPORTED 1
#endif


/**************************MW_ADC1_DMA_STREAM****************************************************
* Global Variable Definitions
*******************************************************************************/
#if defined(ADC1) && defined(MW_ADC1_ENABLED)
    ADC_Type_T mw_adc1;
    #if defined(MW_ADC1_DMA_ENABLED)
        #ifdef STM32H7
            #if defined(MW_DCACHE_ENABLED)
            uint32_T ADC1DMABuffer[DMA_BUFFER_SIZE_BYTE_ALLIGNED(MW_ADC1_DMA_BUFFER_SIZE,32)]  __attribute__((aligned (32))) __attribute__((section(".dma_buffer"))) ;
            #else
            uint32_T ADC1DMABuffer[MW_ADC1_DMA_BUFFER_SIZE] __attribute__((section(".dma_buffer")));
            #endif
        #elif defined(STM32F7) && defined(MW_DCACHE_ENABLED)
            uint16_T ADC1DMABuffer[DMA_BUFFER_SIZE_BYTE_ALLIGNED(MW_ADC1_DMA_BUFFER_SIZE,32)]  __attribute__((aligned (32)));
        #elif defined(STM32H5)
            uint16_T ADC1DMABuffer[DMA_BUFFER_SIZE_BYTE_ALLIGNED(MW_ADC1_DMA_BUFFER_SIZE,32)]  __attribute__((aligned (32)));
        #elif defined(STM32U5)
            uint32_T ADC1DMABuffer[MW_ADC1_DMA_BUFFER_SIZE] __attribute__((aligned (32))); 
	    #endif
    #endif
#endif

#if defined(ADC2) && defined(MW_ADC2_ENABLED)
    ADC_Type_T mw_adc2;
    #if defined(MW_ADC2_DMA_ENABLED)
        #ifdef STM32H7
            #if defined(MW_DCACHE_ENABLED)
            uint32_T ADC2DMABuffer[DMA_BUFFER_SIZE_BYTE_ALLIGNED(MW_ADC2_DMA_BUFFER_SIZE,32)]  __attribute__((aligned (32))) __attribute__((section(".dma_buffer"))) ;
            #else
            uint32_T ADC2DMABuffer[MW_ADC2_DMA_BUFFER_SIZE] __attribute__((section(".dma_buffer"))) ;
            #endif
        #elif defined(STM32F7) && defined(MW_DCACHE_ENABLED)
            uint16_T ADC2DMABuffer[DMA_BUFFER_SIZE_BYTE_ALLIGNED(MW_ADC2_DMA_BUFFER_SIZE,32)]  __attribute__((aligned (32)));
	    #endif
    #endif
#endif

#if defined(ADC3) && defined(MW_ADC3_ENABLED)
    ADC_Type_T mw_adc3;
    #if defined(MW_ADC3_DMA_ENABLED)
        #ifdef STM32H7
            #if defined(MW_DCACHE_ENABLED)
            uint32_T ADC3DMABuffer[DMA_BUFFER_SIZE_BYTE_ALLIGNED(MW_ADC3_DMA_BUFFER_SIZE,32)]  __attribute__((aligned (32))) __attribute__((section(".dma_buffer"))) ;
            #else
            uint32_T ADC3DMABuffer[MW_ADC3_DMA_BUFFER_SIZE] __attribute__((section(".dma_buffer"))) ;
            #endif
        #elif defined(STM32F7) && defined(MW_DCACHE_ENABLED)
            uint16_T ADC3DMABuffer[DMA_BUFFER_SIZE_BYTE_ALLIGNED(MW_ADC3_DMA_BUFFER_SIZE,32)]  __attribute__((aligned (32)));
	    #endif
    #endif
#endif

#if defined(ADC4) && defined(MW_ADC4_ENABLED)
    ADC_Type_T mw_adc4;
    #if defined(STM32U5) && defined(MW_ADC4_DMA_ENABLED)
        uint16_T ADC4DMABuffer[MW_ADC4_DMA_BUFFER_SIZE]; 
    #endif
#endif
#if defined(ADC5) && defined(MW_ADC5_ENABLED)
    ADC_Type_T mw_adc5;
#endif

#if (defined(GPDMA1) || defined(GPDMA2)) && !defined(GPDMA)
    #define GPDMA 1
#endif

/******************************************************************************
* Local Function Definitions
*******************************************************************************/
/*!
* @brief Software Trigger regular channel ADC
*
* @param[in] ptradc  Pointer to MW ADC module - mw_adcx
*
* @return The status for software start of conversion
*/

static uint16_T regularADCTrigger(ADC_Type_T * ptradc)
{
    /* Set default status as error - 1 */
    uint16_T status = 1;
    /* Check if trigger source is software start of conversion */
    if(LL_ADC_REG_IsTriggerSourceSWStart(ptradc->peripheralPtr))
    {
        if(((ADC_INT_TRIGGERED == ptradc->RegStatus) || (ADC_DMA_TRANSFER_FULL_TRIGGERED == ptradc->RegStatus) || (ADC_DATA_READ == ptradc->RegStatus)
            #if defined(STM32G4) || defined(STM32H7) || defined(STM32WB) || defined(STM32L5)|| defined(STM32L4) || defined(STM32U5) || defined(STM32F3) || defined(STM32H5) || defined(STM32F1) || defined(STM32G0)
            || (1 == LL_ADC_IsActiveFlag_EOS(ptradc->peripheralPtr)))&& (0 == ADC_IsActiveFlagOVR(ptradc)))
            #else
            || (1 == LL_ADC_IsActiveFlag_EOCS(ptradc->peripheralPtr)))&& (0 == ADC_IsActiveFlagOVR(ptradc)))
            #endif
        {
            /* Set the ADC module regular channel status as Busy */
            if(ADC_DATA_READ == ptradc->RegStatus)
            {
                ptradc->RegStatus = ADC_BUSY;
            }
            else
            {
                ptradc->RegStatus = ADC_BUSY_BUT_DATA_AVAILABLE;

            }
            /* Start software start of conversion */
            #if defined(STM32G4) || defined(STM32H7) || defined(STM32WB) || defined(STM32L5)|| defined(STM32L4)|| defined(STM32U5) || defined(STM32F3) || defined(STM32H5) || defined(STM32G0)
            LL_ADC_REG_StartConversion(ptradc->peripheralPtr);
            #else //F1
            LL_ADC_REG_StartConversionSWStart(ptradc->peripheralPtr); 
            #endif
            status = 0;
        }
    }
    return status;
}
#if MW_ADC_INJ_SUPPORTED == 1
/*!
* @brief Software Trigger Injected channel ADC
*
* @param[in] ptradc  Pointer to MW ADC module - mw_adcx
*
* @return The status for software start of conversion
*/
static uint16_T injectedADCTrigger(ADC_Type_T * ptradc)
{
    /* Set default status as error - 1 */
    uint16_T status = 1;
    /* Check if trigger source is software start of conversion */
    if(LL_ADC_INJ_IsTriggerSourceSWStart(ptradc->peripheralPtr))
    {
        if((ADC_INT_TRIGGERED == ptradc->InjStatus) || (ADC_DATA_READ == ptradc->InjStatus) || (1 == LL_ADC_IsActiveFlag_JEOS(ptradc->peripheralPtr)))
        {
            /* Set the ADC module injected channel status as Busy */
            if(ADC_DATA_READ == ptradc->InjStatus)
            {
                ptradc->InjStatus = ADC_BUSY;
            }
            else
            {
                ptradc->InjStatus = ADC_BUSY_BUT_DATA_AVAILABLE;
            }
            /* Start software start of conversion */

            #if defined(STM32G4) || defined(STM32H7) || defined(STM32WB)  || defined(STM32L5)|| defined(STM32L4) || defined(STM32U5) || defined(STM32F3) || defined(STM32H5)
            LL_ADC_INJ_StartConversion(ptradc->peripheralPtr);
            #else //F1
            LL_ADC_INJ_StartConversionSWStart(ptradc->peripheralPtr);
            #endif
            status = 0;
        }
    }
    return status;
}
/*!
* @brief Read Injected channel ADC values
*
* @param[in] peripheralPtr   Pointer to ADC module - ADCx
* @param[in] noOfConversion  Number of injected channel to be read
* @param[out] data            Output ADC read data value
*
* @return void
*/
static inline void injectedOnlyReadADC(ADC_TypeDef * peripheralPtr, uint16_T noOfConversion, ADC_Buffer_DataType_T * data)
{
    uint32_t *src = (uint32_t *)&(peripheralPtr->JDR1);
    for(int i=0;i<noOfConversion;i++)
    {
        data[i] = (ADC_Buffer_DataType_T)src[i];
    }
}
#endif
/*!
* @brief Configure DMA for ADC peripheral
*
* @param[in] ADCx         Pointer to ADC module - ADCx
* @param[in] DMAx         Pointer to DMA module - DMAx
* @param[in] stream       DMA stream used
* @param[in] dstAddress   Pointer to buffer for storing the ADC results
* @param[in] bufferSize   DMA buffer size
*
* @return void
*/
static inline void configure_ADCs_DMA(ADC_TypeDef *ADCx, DMA_TypeDef* DMAx, uint32_t stream, ADC_Buffer_DataType_T * dstAddress, uint32_t bufferSize)
{
    #if defined(MW_ADC1_DMA_ENABLED) || defined(MW_ADC2_DMA_ENABLED) || defined(MW_ADC3_DMA_ENABLED) || defined(MW_ADC4_DMA_ENABLED) || defined(MW_ADC5_DMA_ENABLED)
    /* Set DMA transfer addresses of source */
    #if defined(GPDMA)
        LL_DMA_SetSrcAddress(DMAx, stream, LL_ADC_DMA_GetRegAddr(ADCx, LL_ADC_DMA_REG_REGULAR_DATA));
    #else
        LL_DMA_SetPeriphAddress(DMAx, stream, LL_ADC_DMA_GetRegAddr(ADCx, LL_ADC_DMA_REG_REGULAR_DATA));

    #endif
    /* Set DMA transfer addresses of destination */
    #if defined(STM32G4) || defined(STM32WB) || defined(STM32L5)|| defined(STM32L4) || defined (STM32U5) || defined(STM32F3) || defined(STM32H5) || defined(STM32F1) || defined(STM32G0)
    /* Use double buffer implementation of DMA. Destination buffer format is as below */
        #if defined (GPDMA)
        LL_DMA_ConfigAddresses(DMAx, stream,
                           LL_ADC_DMA_GetRegAddr(ADCx, LL_ADC_DMA_REG_REGULAR_DATA),
                           (uint32_t)dstAddress);
        #else
        LL_DMA_ConfigAddresses(DMAx, stream,
                               LL_ADC_DMA_GetRegAddr(ADCx, LL_ADC_DMA_REG_REGULAR_DATA),
                               (uint32_t)dstAddress,
                               LL_DMA_DIRECTION_PERIPH_TO_MEMORY);
        #endif
    #else
    /* Use double buffer implementation of DMA. Destination buffer format is as below */
    #ifdef STM32H7
    LL_DMA_SetPeriphSize(DMAx, stream, LL_DMA_PDATAALIGN_WORD);
    LL_DMA_SetMemorySize(DMAx, stream, LL_DMA_PDATAALIGN_WORD);
    #endif
    LL_DMA_SetMemoryAddress(DMAx, stream, (uint32_t)dstAddress);
    LL_DMA_SetMemory1Address(DMAx, stream, (uint32_t)(&dstAddress[bufferSize]));
    /* Enable double buffer implementation of DMA */
    LL_DMA_EnableDoubleBufferMode(DMAx, stream);
    #endif
    #if defined(GPDMA)
        /* Set block data length in bytes to transfer */
        #if defined(STM32U5)
        if (ADCx == ADC4)
	        LL_DMA_SetBlkDataLength(DMAx,stream,bufferSize*sizeof(ADC_Buffer_DataType_T)/2);
        else
            LL_DMA_SetBlkDataLength(DMAx,stream,bufferSize*sizeof(ADC_Buffer_DataType_T));
        #else
        LL_DMA_SetBlkDataLength(DMAx,stream,bufferSize*sizeof(ADC_Buffer_DataType_T));
        #endif
        
        /* Enable DMA transfer interruption: transfer complete */
        LL_DMA_EnableIT_TC(DMAx,stream);
        /* Enable DMA transfer interruption: transfer error */
        LL_DMA_EnableIT_DTE(DMAx,stream);

    #else
	    /* Set DMA transfer size */
	    LL_DMA_SetDataLength(DMAx,stream,bufferSize);
        /* Enable DMA transfer interruption: transfer complete */
        LL_DMA_EnableIT_TC(DMAx,stream);
        /* Enable DMA transfer interruption: transfer error */
        LL_DMA_EnableIT_TE(DMAx,stream);
    #endif
    #if defined(STM32G4) || defined(STM32WB) || defined(STM32L5)|| defined(STM32L4) || defined(STM32U5) || defined(STM32F3) || defined(STM32H5) || defined(STM32F1) || defined(STM32G0)
    /* Enable the DMA transfer */
    LL_DMA_EnableChannel(DMAx,stream);
    #else
    /* Enable the DMA transfer */
    LL_DMA_EnableStream(DMAx,stream);
    #endif

    #endif
}
/*!
* @brief De-configure DMA for ADC peripheral
*
* @param[in] ADCx         Pointer to ADC module - ADCx
* @param[in] DMAx         Pointer to DMA module - DMAx
* @param[in] stream       DMA stream used
*
* @return void
*/
static inline void deconfigure_ADCs_DMA(ADC_TypeDef *ADCx, DMA_TypeDef* DMAx, uint32_t stream)
{
    #if defined(MW_ADC1_DMA_ENABLED) || defined(MW_ADC2_DMA_ENABLED) || defined(MW_ADC3_DMA_ENABLED) || defined(MW_ADC4_DMA_ENABLED) || defined(MW_ADC5_DMA_ENABLED)

    #if defined(STM32G4) || defined(STM32WB) || defined(STM32L5)|| defined(STM32L4) || defined(STM32U5) || defined(STM32F3) || defined(STM32H5) || defined(STM32F1) || defined(STM32G0)
    /* Disable the DMA transfer */
    LL_DMA_DisableChannel(DMAx,stream);
    /* Disable DMA transfer interruption: half transfer */
    LL_DMA_DisableIT_HT(DMAx, stream);
    #else
    /* Disable the DMA transfer */
    LL_DMA_DisableStream(DMAx,stream);
    #endif
    #if defined(GPDMA)
        /* Disable DMA transfer interruption: transfer error */
        LL_DMA_DisableIT_DTE(DMAx,stream);
        /* Disable DMA transfer interruption: transfer complete */
        LL_DMA_DisableIT_TC(DMAx,stream);
        /* Set block data length in bytes to transfer to zero*/
        LL_DMA_SetBlkDataLength(DMAx,stream,0);
    #else
        /* Disable DMA transfer interruption: transfer error */
        LL_DMA_DisableIT_TE(DMAx,stream);
        /* Disable DMA transfer interruption: transfer complete */
        LL_DMA_DisableIT_TC(DMAx,stream);
        /* Set DMA transfer size */
        LL_DMA_SetDataLength(DMAx,stream,0);
    #endif
#endif
}

/*!
* @brief Read regular channel ADC in DMA mode
*
* @param[in] ptradc         Pointer to MW ADC module - mw_adcx
* @param[out] result        Output ADC read data value
*
* @return void
*
*/
__STATIC_INLINE void copyADCChannelsFromDMABuffer(ADC_Type_T * ptradc, ADC_Buffer_DataType_T* result)
{
    #if defined(MW_DCACHE_ENABLED) //Invalidate cache if enabled before reading from DMA buffer
    SCB_InvalidateDCache_by_Addr((uint32_t *)ptradc->InternalBufferPtr,  DMA_BUFFER_SIZE_BYTE_ALLIGNED(ptradc->InternalBufferSize * 2, 32) * DMA_BUFFER_WIDTH);
    #endif
    /*Update bytes to copy - 
    ADC1 and ADC4 DR register for STM32U5 is 32-bit and 16-bit. 
    ADC_Buffer_DataType_T is defined uint32 to match 32-bit DR register of ADC1 
    bytesToCopy is divided by 2 to copy 16-bit data.
    For other processor series size of ADC_Buffer_DataType_T is used
    */
    uint8_t bytesToCopy;
    #if defined(STM32U5)
        if (ptradc->peripheralPtr == ADC1)
            bytesToCopy = sizeof(ADC_Buffer_DataType_T);
        else if (ptradc->peripheralPtr == ADC4)
            bytesToCopy = sizeof(ADC_Buffer_DataType_T)/2;
    #else
        bytesToCopy = sizeof(ADC_Buffer_DataType_T);
    #endif
        #if defined(STM32G4) || defined(STM32WB) || defined(STM32L5)|| defined(STM32L4) || defined(STM32F3) || defined(STM32H5) || defined(STM32F1) || defined(STM32G0)
        if(MW_ADC_DATA_IN_DMA_SECOND_HALF_BUFFER == ptradc->DataReadyBufferID)
        {
            /* Data available in Second half of buffer */
            memcpy(result,&ptradc->InternalBufferPtr[ptradc->InternalBufferSize],bytesToCopy*ptradc->InternalBufferSize);
        }
        else
        {
            /* Data available in First half of buffer */
            memcpy(result,ptradc->InternalBufferPtr,bytesToCopy*ptradc->InternalBufferSize);
        }
        #elif defined(STM32U5)
        /* Check if DMA buffer is half filled for ADC-4*/
        uint16_T *bufferPtrUint16 = (uint16_t *)ptradc->InternalBufferPtr +ptradc->InternalBufferSize;

        if ((ptradc->peripheralPtr == ADC4) && (MW_ADC_DATA_IN_DMA_SECOND_HALF_BUFFER == ptradc->DataReadyBufferID))
        {
                /* Data available in Second half of buffer */
                memcpy(result,bufferPtrUint16,bytesToCopy*ptradc->InternalBufferSize);
        }
             
        /* Data filled in first half of DMA buffer. DAR points to second half(DINC Enabled). */
        else if ((ptradc->peripheralPtr == ADC1) && (MW_ADC_DATA_IN_DMA_SECOND_HALF_BUFFER == ptradc->DataReadyBufferID))
        {
                /* Data available in Second half of buffer */
                memcpy(result,&ptradc->InternalBufferPtr[ptradc->InternalBufferSize],bytesToCopy*ptradc->InternalBufferSize);
        }
        else
        {
            /* Data available in First half of buffer */
            memcpy(result,ptradc->InternalBufferPtr,bytesToCopy*ptradc->InternalBufferSize);
        } 
        
        #else
        if(LL_DMA_CURRENTTARGETMEM0 == LL_DMA_GetCurrentTargetMem(ptradc->dmaPeripheralPtr, ptradc->dmastream))
        {
            /* Data available in M1 buffer */
            memcpy(result,&ptradc->InternalBufferPtr[ptradc->InternalBufferSize],bytesToCopy*ptradc->InternalBufferSize);
        }
        else
        {
            memcpy(result,ptradc->InternalBufferPtr,bytesToCopy*ptradc->InternalBufferSize);
        }
        #endif
}

/******************************************************************************
* Global Function Definitions
*******************************************************************************/
#if defined(MW_ADC1_DMA_ENABLED) || defined(MW_ADC2_DMA_ENABLED) || defined(MW_ADC3_DMA_ENABLED) || defined(MW_ADC4_DMA_ENABLED) || defined(MW_ADC5_DMA_ENABLED)

/*!
* @brief Housekeeping for ADC peripheral if DMA is enabled with transfer complete IT
*
* @param[in] ptradc   Pointer to MW ADC module - mw_adcx
*
* @return uint8_T     Is ADC DMA Transfer complete interrupt enabled
*/

#if defined(STM32G4) || defined(STM32WB) || defined(STM32L5) || defined(STM32F3) || defined(STM32F1) 
uint8_T ADC_IsEnabledDMAITTransferComplete(ADC_Type_T * ptradc, uint32_t (*checkActiveFlag)(DMA_TypeDef *DMAx),  void (*clearActiveFlag)(DMA_TypeDef *DMAx))
{
    /* Check transfer-complete interrupt */
    uint8_T ret = (uint8_T)LL_DMA_IsEnabledIT_TC(ptradc->dmaPeripheralPtr, ptradc->dmastream);
    if ( (1 == (uint8_T)LL_DMA_IsEnabledIT_TC(ptradc->dmaPeripheralPtr, ptradc->dmastream))  && (1 == checkActiveFlag(ptradc->dmaPeripheralPtr)) )
    {
        ptradc->RegStatus = ADC_DMA_TRANSFER_FULL_TRIGGERED;
        /* Clear half transfer complete interrupt flag */
        clearActiveFlag(ptradc->dmaPeripheralPtr);
        /* Disable DMA stream */
        LL_DMA_DisableChannel(ptradc->dmaPeripheralPtr, ptradc->dmastream);
        /* Set memory address to second half, if data in first half*/
        if(LL_DMA_GetMemoryAddress (ptradc->dmaPeripheralPtr, ptradc->dmastream) == (uint32_t)ptradc->InternalBufferPtr)
        {
            ptradc->DataReadyBufferID = MW_ADC_DATA_IN_DMA_FIRST_HALF_BUFFER;
            LL_DMA_SetMemoryAddress(ptradc->dmaPeripheralPtr, ptradc->dmastream,(uint32_t)(&ptradc->InternalBufferPtr[ptradc->InternalBufferSize]));
        }
        else /* Set memory address to first half, if data in second half*/
        {
            ptradc->DataReadyBufferID = MW_ADC_DATA_IN_DMA_SECOND_HALF_BUFFER;
            LL_DMA_SetMemoryAddress(ptradc->dmaPeripheralPtr, ptradc->dmastream,(uint32_t)ptradc->InternalBufferPtr);
        }
        /* Set length to receive */
        LL_DMA_SetDataLength(ptradc->dmaPeripheralPtr, ptradc->dmastream, ptradc->InternalBufferSize);
        /* Start DMA again */
        LL_DMA_EnableChannel(ptradc->dmaPeripheralPtr, ptradc->dmastream);
        ret = 1;
    }
    else
    {
        ret = 0;
    }
    return ret;
}
/* For HW using GPDMA1 such as STM32U5*/
#elif defined(GPDMA)
uint8_T ADC_IsEnabledDMAITTransferComplete(ADC_Type_T * ptradc, uint32_t (*checkActiveFlag)(DMA_TypeDef *DMAx, uint32_t dmastream),  void (*clearActiveFlag)(DMA_TypeDef *DMAx, uint32_t dmastream))
{
    /* Check transfer-complete interrupt */
    uint8_T ret = (uint8_T)LL_DMA_IsEnabledIT_TC(ptradc->dmaPeripheralPtr, ptradc->dmastream);
    /*Update bytes to copy - ADC4 for STM32U5 is 16-bit. 
    ADC_Buffer_DataType_T is defined uint32 to match 32-bit ADC1 
    bytesToCopy is divided by 2 to copy 16-bit data.
    */
    uint8_t bytesToCopy;
    #if defined(STM32U5)
        if (ptradc->peripheralPtr == ADC1)
            bytesToCopy = sizeof(ADC_Buffer_DataType_T);
        else if (ptradc->peripheralPtr == ADC4)
            bytesToCopy = sizeof(ADC_Buffer_DataType_T)/2;
    #else
        bytesToCopy = sizeof(ADC_Buffer_DataType_T);
    #endif
    if ( (1 == (uint8_T)LL_DMA_IsEnabledIT_TC(ptradc->dmaPeripheralPtr, ptradc->dmastream))  && (1 == checkActiveFlag(ptradc->dmaPeripheralPtr, ptradc->dmastream)) )
    {
        ptradc->RegStatus = ADC_DMA_TRANSFER_FULL_TRIGGERED;
        /* Clear half transfer complete interrupt flag */
        clearActiveFlag(ptradc->dmaPeripheralPtr, ptradc->dmastream);
        /* Disable DMA stream */
        LL_DMA_DisableChannel(ptradc->dmaPeripheralPtr, ptradc->dmastream);

        uint32_T currentAddress = LL_DMA_GetDestAddress(ptradc->dmaPeripheralPtr, ptradc->dmastream);
        
        /* Check if DMA buffer is half filled for ADC-4*/
        uint16_T *bufferPtrUint16 = (uint16_t *)ptradc->InternalBufferPtr +ptradc->InternalBufferSize;
        #if defined(ADC4) && defined(STM32U5)
        if ((ptradc->peripheralPtr == ADC4) && (currentAddress == (uint32_T)bufferPtrUint16))
        {
            ptradc->DataReadyBufferID = MW_ADC_DATA_IN_DMA_FIRST_HALF_BUFFER;
        }
        /* Data filled in first half of DMA buffer. DAR points to second half(DINC Enabled). */
        else if ((ptradc->peripheralPtr == ADC1) && (currentAddress == (uint32_t)(&ptradc->InternalBufferPtr[ptradc->InternalBufferSize])))
        #else
        if ((ptradc->peripheralPtr == ADC1) && (currentAddress == (uint32_t)(&ptradc->InternalBufferPtr[ptradc->InternalBufferSize])))
        #endif
        {
            ptradc->DataReadyBufferID = MW_ADC_DATA_IN_DMA_FIRST_HALF_BUFFER;
        }
        /* Data is filled in second half. Reset DAR to start of DMA buffer */
        else 
        {
            ptradc->DataReadyBufferID = MW_ADC_DATA_IN_DMA_SECOND_HALF_BUFFER;
            LL_DMA_SetDestAddress(ptradc->dmaPeripheralPtr, ptradc->dmastream,(uint32_t)ptradc->InternalBufferPtr);
        }

        /* Set block data length in bytes to transfer */
        LL_DMA_SetBlkDataLength(ptradc->dmaPeripheralPtr, ptradc->dmastream, ptradc->InternalBufferSize*bytesToCopy);
        /* Start DMA again */
        LL_DMA_EnableChannel(ptradc->dmaPeripheralPtr, ptradc->dmastream);
        ret = 1;
    }
    else
    {
        ret = 0;
    }
    return ret;
} 
#else //F4/F7(double buffering)
uint8_T ADC_IsEnabledDMAITTransferComplete(ADC_Type_T * ptradc, uint32_t (*checkActiveFlag)(DMA_TypeDef *DMAx),  void (*clearActiveFlag)(DMA_TypeDef *DMAx))
{
    /* Check transfer-complete interrupt */
    uint8_T ret;// = (uint8_T)LL_DMA_IsEnabledIT_TC(ptradc->dmaPeripheralPtr, ptradc->dmastream);
    if ( (1 == (uint8_T)LL_DMA_IsEnabledIT_TC(ptradc->dmaPeripheralPtr, ptradc->dmastream)) && (1 == checkActiveFlag(ptradc->dmaPeripheralPtr)) )
    {
        ptradc->RegStatus = ADC_DMA_TRANSFER_FULL_TRIGGERED;
        /* Clear transfer complete interrupt flag */
        clearActiveFlag(ptradc->dmaPeripheralPtr); 
        /* Start DMA again when DMA mode is Normal */
        if (LL_DMA_MODE_NORMAL == LL_DMA_GetMode(ptradc->dmaPeripheralPtr, ptradc->dmastream))
        {
            /* Disable DMA stream */
            #if defined(STM32L4)
               LL_DMA_DisableChannel(ptradc->dmaPeripheralPtr, ptradc->dmastream);
            #else            
                LL_DMA_DisableStream(ptradc->dmaPeripheralPtr, ptradc->dmastream);
            #endif
            /* Set length to receive */
            LL_DMA_SetDataLength(ptradc->dmaPeripheralPtr, ptradc->dmastream, ptradc->InternalBufferSize);
            /* Start DMA again */
            #if defined(STM32L4)
               LL_DMA_EnableChannel(ptradc->dmaPeripheralPtr, ptradc->dmastream);
            #else  
            LL_DMA_EnableStream(ptradc->dmaPeripheralPtr, ptradc->dmastream);
            #endif
        }
        ret = 1;
    }
    else
    {
        ret = 0;
    }
    return ret;
}
#endif

//#ifndef HWI_ADC_DMA_CONV_CMP_CALLBACK
#if defined(MW_ADC1_DMA_ENABLED) && (!MW_GET_IRQ_HANDLER_DEFINE(MW_ADC1_DMA_ENABLED))
/**
* @brief This function handles DMAx y stream global interrupt for ADC1
*/
GETIRQ_NAME(MW_ADC1_DMA_ENABLED)
{
    /* DMA IRQ for ADC1 */
    ADC_IsEnabledDMAITTransferComplete(&MW_ADC1_VAR, GETFCN_LL_GET_STREAM_ACTIVEFLAG(MW_ADC1_DMA_STREAM), GETFCN_LL_CLEAR_STREAM_ACTIVEFLAG(MW_ADC1_DMA_STREAM));
}
#endif
#if defined(MW_ADC2_DMA_ENABLED) && (!MW_GET_IRQ_HANDLER_DEFINE(MW_ADC2_DMA_ENABLED))
/**
* @brief This function handles DMAx y stream global interrupt for ADC2
*/
GETIRQ_NAME(MW_ADC2_DMA_ENABLED)
{
    /* DMA IRQ for ADC2 */
    ADC_IsEnabledDMAITTransferComplete(&MW_ADC2_VAR, GETFCN_LL_GET_STREAM_ACTIVEFLAG(MW_ADC2_DMA_STREAM), GETFCN_LL_CLEAR_STREAM_ACTIVEFLAG(MW_ADC2_DMA_STREAM));
}
#endif
#if defined(MW_ADC3_DMA_ENABLED) && (!MW_GET_IRQ_HANDLER_DEFINE(MW_ADC3_DMA_ENABLED))
/**
* @brief This function handles DMAx y stream global interrupt for ADC3
*/
GETIRQ_NAME(MW_ADC3_DMA_ENABLED)
{
    /* DMA IRQ for ADC3 */
    ADC_IsEnabledDMAITTransferComplete(&MW_ADC3_VAR, GETFCN_LL_GET_STREAM_ACTIVEFLAG(MW_ADC3_DMA_STREAM), GETFCN_LL_CLEAR_STREAM_ACTIVEFLAG(MW_ADC3_DMA_STREAM));
}
#endif
#if defined(MW_ADC4_DMA_ENABLED) && (!MW_GET_IRQ_HANDLER_DEFINE(MW_ADC4_DMA_ENABLED))
/**
* @brief This function handles DMAx y stream global interrupt for ADC4
*/
GETIRQ_NAME(MW_ADC4_DMA_ENABLED)
{
    /* DMA IRQ for ADC4 */
    ADC_IsEnabledDMAITTransferComplete(&MW_ADC4_VAR, GETFCN_LL_GET_STREAM_ACTIVEFLAG(MW_ADC4_DMA_STREAM), GETFCN_LL_CLEAR_STREAM_ACTIVEFLAG(MW_ADC4_DMA_STREAM));
}
#endif
#if defined(MW_ADC5_DMA_ENABLED) && (!MW_GET_IRQ_HANDLER_DEFINE(MW_ADC5_DMA_ENABLED))
/**
* @brief This function handles DMAx y stream global interrupt for ADC4
*/
GETIRQ_NAME(MW_ADC5_DMA_ENABLED)
{
    /* DMA IRQ for ADC5 */
    ADC_IsEnabledDMAITTransferComplete(&MW_ADC5_VAR, GETFCN_LL_GET_STREAM_ACTIVEFLAG(MW_ADC5_DMA_STREAM), GETFCN_LL_CLEAR_STREAM_ACTIVEFLAG(MW_ADC5_DMA_STREAM));
}
#endif
#endif

//#endif

/*!
* @brief Housekeeping for ADC peripheral if OVR Interrupt is enabled
*
* @param[in] ptradc   Pointer to MW ADC module - mw_adcx
*
* @return uint8_T
*/
uint8_T ADC_IsActiveFlagOVR(ADC_Type_T * ptradc)
{
    #ifndef STM32F1
    if(1 == (uint8_T)LL_ADC_IsActiveFlag_OVR(ptradc->peripheralPtr))
    {
        LL_ADC_ClearFlag_OVR(ptradc->peripheralPtr);
        ptradc->RegStatus = ADC_OVR ;
    }
    return (ptradc->RegStatus == ADC_OVR );
    #else
    return 0;
    #endif
}
#if MW_ADC_INJ_SUPPORTED == 1
/*!
* @brief Housekeeping for ADC peripheral if JEOS Interrupt is enabled
*
* @param[in] ptradc   Pointer to MW ADC module - mw_adcx
*
* @return uint8_T
*/
uint8_T ADC_IsActiveFlagJEOS(ADC_Type_T * ptradc)
{
    uint8_T ret = (uint8_T)LL_ADC_IsActiveFlag_JEOS(ptradc->peripheralPtr);
    if(1 == ret)
    {
        /* Clear flag ADC group injected end of sequence conversions */
        LL_ADC_ClearFlag_JEOS(ptradc->peripheralPtr);
        /* Set the injected channel status as ADC ISR is triggered */
        ptradc->InjStatus = ADC_INT_TRIGGERED;
    }
    return ret;
}
#endif
/*!
* @brief Housekeeping for ADC peripheral if EOCS Interrupt is enabled
*
* @param[in] ptradc   Pointer to MW ADC module - mw_adcx
*
* @return uint8_T
*/
uint8_T ADC_IsActiveFlagEOCS(ADC_Type_T * ptradc)
{
    uint8_T ret;
    #if defined(STM32G4) || defined(STM32H7) || defined(STM32WB) || defined(STM32L5)|| defined(STM32L4) || defined(STM32U5) || defined(STM32F3) || defined(STM32H5) || defined(STM32F1) || defined(STM32G0)
    ret = (uint8_T)LL_ADC_IsActiveFlag_EOS(ptradc->peripheralPtr);
    #else
    ret = (uint8_T)LL_ADC_IsActiveFlag_EOCS(ptradc->peripheralPtr);
    #endif

    if(1 == ret)
    {
        /* Clear flag ADC group regular end of sequence conversions */
        #if defined(STM32G4) || defined(STM32H7) || defined(STM32WB) || defined(STM32L5) || defined(STM32L4) || defined(STM32U5) || defined(STM32F3) || defined(STM32H5) || defined(STM32F1) || defined(STM32G0)
        LL_ADC_ClearFlag_EOS(ptradc->peripheralPtr);
        #else
        LL_ADC_ClearFlag_EOCS(ptradc->peripheralPtr);
        #endif
        /* Set the regular channel status as ADC ISR is triggered */
        ptradc->RegStatus = ADC_INT_TRIGGERED;
    }
    return ret;
}


#if defined(STM32F4) || defined(STM32F7) || defined(STM32WB) || defined(STM32U5) || defined(STM32H5)  
/**
* @brief This function handles ADC1, ADC2 and ADC3 interrupts of STM32F4 and STM32F7 based hardware boards.
*/
#ifndef HWI_ADC_IRQ
#if defined(STM32WB) || defined(STM32U5) || defined(STM32H5)
void ADC1_IRQHandler(void)
#else
void ADC_IRQHandler(void)
#endif
{
    #if defined(ADC1) && defined(MW_ADC1_ENABLED)
    /* ADC IRQ for module ADC1 */
    #if defined(MW_ADC1_INJ_IRQ_ENABLED)
    ADC_IsActiveFlagJEOS(&mw_adc1);
    #endif
    #if defined(MW_ADC1_REG_IRQ_ENABLED)
    ADC_IsActiveFlagEOCS(&mw_adc1);
    #endif
    #endif
	
	#if !defined(STM32WB) && !defined(STM32U5) &&  !defined(STM32H5)
		#if defined(ADC2) && defined(MW_ADC2_ENABLED)
		/* ADC IRQ for module ADC2 */
		#if defined(MW_ADC2_INJ_IRQ_ENABLED)
		ADC_IsActiveFlagJEOS(&mw_adc2);
		#endif
		#if defined(MW_ADC2_REG_IRQ_ENABLED)
		ADC_IsActiveFlagEOCS(&mw_adc2);
		#endif
		#endif
		#if defined(ADC3) && defined(MW_ADC3_ENABLED)
		/* ADC IRQ for module ADC3 */
		#if defined(MW_ADC3_INJ_IRQ_ENABLED)
		ADC_IsActiveFlagJEOS(&mw_adc3);
		#endif
		#if defined(MW_ADC3_REG_IRQ_ENABLED)
		ADC_IsActiveFlagEOCS(&mw_adc3);
		#endif
		#endif
	#endif
}
#endif

#endif

#if defined(STM32G4) || defined(STM32H7) || defined(STM32L5) || defined(STM32F3) || defined(STM32F1) || defined(STM32L4)
#if ((defined(ADC1) && defined(MW_ADC1_ENABLED)) || (defined(ADC2) && defined(MW_ADC2_ENABLED)))
#if (defined(STM32G4) || defined(STM32L5) || defined(STM32F3) || defined(STM32F1)) && !MW_GET_IRQ_HANDLER_DEFINE(ADC1_2_IRQHandler)
void ADC1_2_IRQHandler(void)
    #define MW_DEFINE_ADC1_2_IRQ_BODY 1
    #elif defined(STM32H7) && !MW_GET_IRQ_HANDLER_DEFINE(ADC_IRQHandler)
    void ADC_IRQHandler(void)
    #define MW_DEFINE_ADC1_2_IRQ_BODY 1
    #endif
    #ifdef MW_DEFINE_ADC1_2_IRQ_BODY
{
    /* ADC IRQ for module ADC1 */
    #if defined(MW_ADC1_INJ_IRQ_ENABLED)
    ADC_IsActiveFlagJEOS(&mw_adc1);
    #endif
    #if defined(MW_ADC1_REG_IRQ_ENABLED)
    ADC_IsActiveFlagEOCS(&mw_adc1);
    #endif

    /* ADC IRQ for module ADC2 */
    #if defined(MW_ADC2_INJ_IRQ_ENABLED)
    ADC_IsActiveFlagJEOS(&mw_adc2);
    #endif
    #if defined(MW_ADC2_REG_IRQ_ENABLED)
    ADC_IsActiveFlagEOCS(&mw_adc2);
    #endif
}
#endif
#endif



#if defined(ADC3) && defined(MW_ADC3_ENABLED) && !MW_GET_IRQ_HANDLER_DEFINE(ADC3_IRQHandler)
void ADC3_IRQHandler(void)
{
    /* ADC IRQ for module ADC3 */
    #if defined(MW_ADC3_INJ_IRQ_ENABLED)
    ADC_IsActiveFlagJEOS(&mw_adc3);
    #endif
    #if defined(MW_ADC3_REG_IRQ_ENABLED)
    ADC_IsActiveFlagEOCS(&mw_adc3);
    #endif
}
#endif

#if defined(ADC4) && defined(MW_ADC4_ENABLED) && !MW_GET_IRQ_HANDLER_DEFINE(ADC4_IRQHandler)
void ADC4_IRQHandler(void)
{
    /* ADC IRQ for module ADC4 */
    #if defined(MW_ADC4_INJ_IRQ_ENABLED)
    ADC_IsActiveFlagJEOS(&mw_adc4);
    #endif
    #if defined(MW_ADC4_REG_IRQ_ENABLED)
    ADC_IsActiveFlagEOCS(&mw_adc4);
    #endif
}
#endif

#if defined(ADC5) && defined(MW_ADC5_ENABLED) && !MW_GET_IRQ_HANDLER_DEFINE(ADC5_IRQHandler)
void ADC5_IRQHandler(void)
{
    /* ADC IRQ for module ADC5 */
    #if defined(MW_ADC5_INJ_IRQ_ENABLED)
    ADC_IsActiveFlagJEOS(&mw_adc5);
    #endif
    #if defined(MW_ADC5_REG_IRQ_ENABLED)
    ADC_IsActiveFlagEOCS(&mw_adc5);
    #endif
}
#endif
#endif

#if defined(STM32H5)
#if defined(ADC2) && defined(MW_ADC2_ENABLED) && !MW_GET_IRQ_HANDLER_DEFINE(ADC2_IRQHandler)
void ADC2_IRQHandler(void)
{
    #if defined(ADC2) && defined(MW_ADC2_ENABLED)
        /* ADC IRQ for module ADC1 */
        #if defined(MW_ADC2_INJ_IRQ_ENABLED)
            ADC_IsActiveFlagJEOS(&mw_adc2);
        #endif
        #if defined(MW_ADC2_REG_IRQ_ENABLED)
            ADC_IsActiveFlagEOCS(&mw_adc2);
        #endif
    #endif
}
#endif
#endif

/* Configure PreChannel selection register for H7 */
#ifdef STM32H7
void configureADCChannelPreselectionRegister(ADC_TypeDef * ADCx, uint8_T noOfRegularConversions, uint8_T noOfInjectedConversions)
{
    if(noOfRegularConversions >= 1)
    {
        LL_ADC_SetChannelPreSelection(ADCx,LL_ADC_REG_GetSequencerRanks(ADCx, LL_ADC_REG_RANK_1));
        if(noOfRegularConversions >= 2)
        {
            LL_ADC_SetChannelPreSelection(ADCx,LL_ADC_REG_GetSequencerRanks(ADCx, LL_ADC_REG_RANK_2));
            if(noOfRegularConversions >= 3)
            {
                LL_ADC_SetChannelPreSelection(ADCx,LL_ADC_REG_GetSequencerRanks(ADCx, LL_ADC_REG_RANK_3));
                if(noOfRegularConversions >= 4)
                {
                    LL_ADC_SetChannelPreSelection(ADCx,LL_ADC_REG_GetSequencerRanks(ADCx, LL_ADC_REG_RANK_4));
                    if(noOfRegularConversions >= 5)
                    {
                        LL_ADC_SetChannelPreSelection(ADCx,LL_ADC_REG_GetSequencerRanks(ADCx, LL_ADC_REG_RANK_5));
                        if(noOfRegularConversions >= 6)
                        {
                            LL_ADC_SetChannelPreSelection(ADCx,LL_ADC_REG_GetSequencerRanks(ADCx, LL_ADC_REG_RANK_6));
                            if(noOfRegularConversions >= 7)
                            {
                                LL_ADC_SetChannelPreSelection(ADCx,LL_ADC_REG_GetSequencerRanks(ADCx, LL_ADC_REG_RANK_7));
                                if(noOfRegularConversions >= 8)
                                {
                                    LL_ADC_SetChannelPreSelection(ADCx,LL_ADC_REG_GetSequencerRanks(ADCx, LL_ADC_REG_RANK_8));
                                    if(noOfRegularConversions >= 9)
                                    {
                                        LL_ADC_SetChannelPreSelection(ADCx,LL_ADC_REG_GetSequencerRanks(ADCx, LL_ADC_REG_RANK_9));
                                        if(noOfRegularConversions >= 10)
                                        {
                                            LL_ADC_SetChannelPreSelection(ADCx,LL_ADC_REG_GetSequencerRanks(ADCx, LL_ADC_REG_RANK_10));
                                            if(noOfRegularConversions >= 11)
                                            {
                                                LL_ADC_SetChannelPreSelection(ADCx,LL_ADC_REG_GetSequencerRanks(ADCx, LL_ADC_REG_RANK_11));
                                                if(noOfRegularConversions >= 12)
                                                {
                                                    LL_ADC_SetChannelPreSelection(ADCx,LL_ADC_REG_GetSequencerRanks(ADCx, LL_ADC_REG_RANK_12));
                                                    if(noOfRegularConversions >= 13)
                                                    {
                                                        LL_ADC_SetChannelPreSelection(ADCx,LL_ADC_REG_GetSequencerRanks(ADCx, LL_ADC_REG_RANK_13));
                                                        if(noOfRegularConversions >= 14)
                                                        {
                                                            LL_ADC_SetChannelPreSelection(ADCx,LL_ADC_REG_GetSequencerRanks(ADCx, LL_ADC_REG_RANK_14));
                                                            if(noOfRegularConversions >= 15)
                                                            {
                                                                LL_ADC_SetChannelPreSelection(ADCx,LL_ADC_REG_GetSequencerRanks(ADCx, LL_ADC_REG_RANK_15));
                                                                if(noOfRegularConversions == 16)
                                                                {
                                                                    LL_ADC_SetChannelPreSelection(ADCx,LL_ADC_REG_GetSequencerRanks(ADCx, LL_ADC_REG_RANK_16));
                                                                }
                                                            }

                                                        }

                                                    }

                                                }

                                            }

                                        }

                                    }

                                }

                            }

                        }

                    }

                }

            }

        }

    }
	#if MW_ADC_INJ_SUPPORTED == 1
    if(noOfInjectedConversions >= 1)
    {
        LL_ADC_SetChannelPreSelection(ADCx,LL_ADC_INJ_GetSequencerRanks(ADCx, LL_ADC_INJ_RANK_1)) ;
        if(noOfInjectedConversions >= 2)
        {
            LL_ADC_SetChannelPreSelection(ADCx,LL_ADC_INJ_GetSequencerRanks(ADCx, LL_ADC_INJ_RANK_2)) ;
            if(noOfInjectedConversions >= 3)
            {
                LL_ADC_SetChannelPreSelection(ADCx,LL_ADC_INJ_GetSequencerRanks(ADCx, LL_ADC_INJ_RANK_3)) ;
                if(noOfInjectedConversions >= 4)
                {
                    LL_ADC_SetChannelPreSelection(ADCx,LL_ADC_INJ_GetSequencerRanks(ADCx, LL_ADC_INJ_RANK_4)) ;
                }
            }
        }
    }
	#endif

}
#endif

/* In case of STM32G4 and STM32H7, ADC should be started to make sure ADC is triggered from external peripherals. */
void startADCConversionForExternalTrigger(ADC_Type_T* ptradc, uint8_T isRegular )
{
    #if defined(STM32G4) || defined(STM32H7) || defined(STM32WB) || defined(STM32L5) || defined(STM32L4) || defined(STM32U5) || defined(STM32F3) || defined(STM32F1) 
    if (1 == isRegular)
    {
        if (1 != LL_ADC_REG_IsTriggerSourceSWStart(ptradc->peripheralPtr))
        {
            #if defined(STM32F1)
            LL_ADC_REG_StartConversionSWStart(ptradc->peripheralPtr);
            #else
            LL_ADC_REG_StartConversion(ptradc->peripheralPtr);
            #endif
        }
    }
    else
    {	
		#if MW_ADC_INJ_SUPPORTED == 1
        if (1 != LL_ADC_INJ_IsTriggerSourceSWStart(ptradc->peripheralPtr))
        {
             #if defined(STM32F1)
            LL_ADC_REG_StartConversionSWStart(ptradc->peripheralPtr);
            #else
            LL_ADC_INJ_StartConversion(ptradc->peripheralPtr);
            #endif
        }
		#endif
    }
    #endif
}

void MW_ADC_INJ_Init(ADC_TypeDef *ADCx, uint32_T noOfConversionEnable)
{
    #if defined(STM32H7) && (defined(CORE_CM4) || defined(CORE_CM7))
	LL_ADC_Disable(ADCx);
	while(LL_ADC_IsEnabled(ADCx)){}
	LL_ADC_INJ_InitTypeDef ADC_INJ_InitStruct = {0};

    #if defined(ADC1) && defined(MW_ADC1_EXT_TRIG_INJ_CONV_SOURCE)
    if(ADCx == ADC1)
	    ADC_INJ_InitStruct.TriggerSource =  MW_ADC1_EXT_TRIG_INJ_CONV_SOURCE;
    #endif

    #if defined(ADC2) && defined(MW_ADC2_EXT_TRIG_INJ_CONV_SOURCE)
    if(ADCx == ADC2)
	    ADC_INJ_InitStruct.TriggerSource =  MW_ADC2_EXT_TRIG_INJ_CONV_SOURCE;
    #endif

    #if defined(ADC3) && defined(MW_ADC3_EXT_TRIG_INJ_CONV_SOURCE)
    if(ADCx == ADC3)
	    ADC_INJ_InitStruct.TriggerSource =  MW_ADC3_EXT_TRIG_INJ_CONV_SOURCE;
    #endif

    ADC_INJ_InitStruct.SequencerLength = noOfConversionEnable;
	ADC_INJ_InitStruct.SequencerDiscont = LL_ADC_INJ_SEQ_DISCONT_DISABLE;
	ADC_INJ_InitStruct.TrigAuto = LL_ADC_INJ_TRIG_INDEPENDENT;
	LL_ADC_INJ_Init(ADCx, &ADC_INJ_InitStruct);
	LL_ADC_INJ_SetQueueMode(ADCx, LL_ADC_INJ_QUEUE_DISABLE);
	LL_ADC_SetOverSamplingScope(ADCx, LL_ADC_OVS_DISABLE);

    #if defined(ADC1) && defined(MW_ADC1_EXT_TRIG_INJ_CONV_EDGE)
    if(ADCx == ADC1)
        LL_ADC_INJ_SetTriggerEdge(ADCx, MW_ADC1_EXT_TRIG_INJ_CONV_EDGE);
    #endif
    
    #if defined(ADC2) && defined(MW_ADC2_EXT_TRIG_INJ_CONV_EDGE)
    if(ADCx == ADC2)
        LL_ADC_INJ_SetTriggerEdge(ADCx, MW_ADC2_EXT_TRIG_INJ_CONV_EDGE);
    #endif
    
    #if defined(ADC3) && defined(MW_ADC3_EXT_TRIG_INJ_CONV_EDGE)
    if(ADCx == ADC3)
        LL_ADC_INJ_SetTriggerEdge(ADCx, MW_ADC3_EXT_TRIG_INJ_CONV_EDGE);
    #endif
    
	LL_ADC_Enable(ADCx);
    #endif
}
/*!
* @brief Configure ADC peripheral
*
* @param[in] ptradc                 Pointer to ADC module used to configure ADC
* @param[in] mode                   ADC mode operated in
*                                       @arg @ref ADC_NORMAL_MODE
*                                       @arg @ref ADC_INTERRUPT_MODE
*                                       @arg @ref ADC_DMA_INTERRUPT_MODE
* @param[in] isRegular              Regular channel configuration
* @param[in] triggerType            ADC trigger type
*                                       @arg @ref ADC_TRIGGER
*                                       @arg @ref ADC_READ
*                                       @arg @ref ADC_TRIGGER_AND_READ
* @param[in] noOfConversionEnable   Number of Conversions configured on the block
*
* @return                           Pointer to MW ADC module - mw_adcx
*/
ADC_Type_T* ADC_Handle_Init(ADC_Type_T* ptradc, uint16_T mode, uint16_T isRegualar, uint16_T triggerType, uint32_T noOfConversionEnable)
{
    ADC_Type_T* tempptradc = NULL;

    #if defined(ADC1) && defined(MW_ADC1_ENABLED)
    if (ADC1 == (ADC_TypeDef *)ptradc->peripheralPtr)
    {
        tempptradc = &mw_adc1;
        #if defined(MW_ADC1_OVR_IRQ_ENABLED)
        LL_ADC_EnableIT_OVR(ADC1);
        #endif
    }
    else
        #endif

        #if defined(ADC2) && defined(MW_ADC2_ENABLED)
        if (ADC2 == (ADC_TypeDef *)ptradc->peripheralPtr)
        {
            tempptradc = &mw_adc2;
            #if defined(MW_ADC2_OVR_IRQ_ENABLED)
            LL_ADC_EnableIT_OVR(ADC2);
            #endif
        }
    else
        #endif

        #if defined(ADC3) && defined(MW_ADC3_ENABLED)
        if (ADC3 == (ADC_TypeDef *)ptradc->peripheralPtr)
        {
            tempptradc = &mw_adc3;
            #if defined(MW_ADC3_OVR_IRQ_ENABLED)
            LL_ADC_EnableIT_OVR(ADC3);
            #endif
        }
    else
        #endif

        #if defined(ADC4) && defined(MW_ADC4_ENABLED)
        if (ADC4 == (ADC_TypeDef *)ptradc->peripheralPtr)
        {
            tempptradc = &mw_adc4;
            #if defined(MW_ADC4_OVR_IRQ_ENABLED)
            LL_ADC_EnableIT_OVR(ADC4);
            #endif
        }
    else
        #endif

        #if defined(ADC5) && defined(MW_ADC5_ENABLED)
        if (ADC5 == (ADC_TypeDef *)ptradc->peripheralPtr)
        {
            tempptradc = &mw_adc5;
            #if defined(MW_ADC5_OVR_IRQ_ENABLED)
            LL_ADC_EnableIT_OVR(ADC5);
            #endif
        }
    else
        #endif

    {
    }

    if (NULL != tempptradc)
    {
        tempptradc->peripheralPtr = (ADC_TypeDef *)ptradc->peripheralPtr;
        tempptradc->DataReadyBufferID = MW_ADC_DATA_IN_DMA_FIRST_HALF_BUFFER;
        if(ADC_TRIGGER != triggerType)
        {
            if(isRegualar && (ADC_DATA_READ != tempptradc->RegStatus))
            {
                /* Regular channel */
                /* Set the buffer Pointer */
                tempptradc->InternalBufferPtr = ptradc->InternalBufferPtr;
                /* Set the buffer size */
                tempptradc->InternalBufferSize = ptradc->InternalBufferSize;
                /* Set the DMA peripheral pointer used by the regular channel */
                tempptradc->dmaPeripheralPtr = (DMA_TypeDef *)ptradc->dmaPeripheralPtr;
                /* Set the DMA stream used by the ADC module */
                tempptradc->dmastream = ptradc->dmastream;
                /* Set the number of regular channel */
                tempptradc->RegularNoOfConversion = ptradc->RegularNoOfConversion;
                 
                /* Set the number of regular channel depending the value set on the block */
                /* Provide a way to use less/equal to channels than configured in ioc project */
                LL_ADC_REG_SetSequencerLength(tempptradc->peripheralPtr,noOfConversionEnable);
                if(ADC_NORMAL_MODE == mode)
                {
                    /* Normal - Software trigger Polling */
                }
                else if(ADC_DMA_INTERRUPT_MODE == mode)
                {
                    /* DMA requests are issued as long as data are converted */
                    #if defined(STM32H7)
                        LL_ADC_REG_SetDataTransferMode(tempptradc->peripheralPtr, LL_ADC_REG_DMA_TRANSFER_UNLIMITED);
                    #elif !defined(STM32U5) || !defined(STM32H5)
                        LL_ADC_REG_SetDMATransfer(tempptradc->peripheralPtr, LL_ADC_REG_DMA_TRANSFER_UNLIMITED);
                    #endif
                    #if defined(STM32U5) && (defined(MW_ADC1_ENABLED) || defined(MW_ADC4_ENABLED))
                        if (tempptradc->peripheralPtr == ADC1)
                        {
                            LL_ADC_REG_SetDataTransferMode(tempptradc->peripheralPtr, ptradc->DataTransferMode);
                        }
                        else if (tempptradc->peripheralPtr == ADC4)
                        {
                            LL_ADC_REG_SetDMATransfer(tempptradc->peripheralPtr, ptradc->DmaTransferMode);
                        }
                    #endif
                    configure_ADCs_DMA(tempptradc->peripheralPtr,tempptradc->dmaPeripheralPtr,tempptradc->dmastream,tempptradc->InternalBufferPtr,tempptradc->InternalBufferSize);
                }
                else if(ADC_INTERRUPT_MODE == mode)
                {
                    /* Enable ADC EOC for ISR to get trigger */
                    #if defined(STM32G4) || defined(STM32H7) || defined(STM32WB) || defined(STM32L5)|| defined(STM32L4) || defined(STM32U5) || defined(STM32F3) || defined(STM32H5) || defined(STM32F1) || defined(STM32G0)
                    LL_ADC_EnableIT_EOS(tempptradc->peripheralPtr);
                    #else
                    LL_ADC_EnableIT_EOCS(tempptradc->peripheralPtr);
                    #endif
                }
                /* Set regular ADC status as adc read */
                tempptradc->RegStatus = ADC_DATA_READ;
            }
            else if((0 == isRegualar) && (ADC_DATA_READ != tempptradc->InjStatus))
            {
				#if MW_ADC_INJ_SUPPORTED == 1
                /* Injected channel */
                /* Get the injected number of conversion */
                tempptradc->InjectedNoOfConversion = ptradc->InjectedNoOfConversion;
				#if defined(STM32H7) && (defined(CORE_CM4) || defined(CORE_CM7))
				MW_ADC_INJ_Init(tempptradc->peripheralPtr, noOfConversionEnable);
				#endif
                //Don't over write the injected number of channel as its sequence of conversion is opposite
                //LL_ADC_INJ_SetSequencerLength(tempptradc->peripheralPtr,noOfConversionEnable);
                if(ADC_INTERRUPT_MODE == mode)
                {
                    /* Enable ADC EOC for ISR to get trigger */
                    LL_ADC_EnableIT_JEOS(tempptradc->peripheralPtr);
                }
                /* Set regular ADC status as adc read */
                tempptradc->InjStatus = ADC_DATA_READ;
				#endif
            }
        }
    }
    return tempptradc;
}

/*!
* @brief Enable ADC peripheral
*
* @param[in] ptradc                Pointer to ADC module

* @return                          void
*/

void enableADC( ADC_Type_T * ptradc)
{
    /* Enable ADC */
    if (LL_ADC_IsEnabled(ptradc->peripheralPtr) == 0)
    {
        /* On the ADC module */
        LL_ADC_Enable(ptradc->peripheralPtr);
    }
}
/*!
* @brief Read regular channel ADC in normal mode
*
* @param[in] ptradc         Pointer to MW ADC module - mw_adcx
* @param[in] triggerType    ADC trigger type
*                                @arg @ref ADC_TRIGGER
*                                @arg @ref ADC_READ
*                                @arg @ref ADC_TRIGGER_AND_READ
* @param[out] result        Output ADC read data value
*
* @return                   Status of the data field 0-Valid/1- Invalid
*/
uint16_T regularReadADCNormal(ADC_Type_T * ptradc, uint16_T triggerType, ADC_Buffer_DataType_T* result)
{
    uint16_T status = 1;
    /* if ADC is busy and request is not to read the data return status as 1 */
    if(NULL != ptradc->peripheralPtr)
    {
        if(ADC_TRIGGER == triggerType)
        {
            status = regularADCTrigger(ptradc);
        }
        else if(ADC_TRIGGER_AND_READ == triggerType)
        {
            if(LL_ADC_REG_IsTriggerSourceSWStart(ptradc->peripheralPtr))
            {
                ptradc->RegStatus = ADC_BUSY;
                #if defined(STM32G4) || defined(STM32H7) || defined(STM32WB) || defined(STM32L5)|| defined(STM32L4) || defined(STM32U5) || defined(STM32F3) || defined(STM32H5) || defined(STM32G0)
                LL_ADC_REG_StartConversion(ptradc->peripheralPtr);
                #else //F1
                LL_ADC_REG_StartConversionSWStart(ptradc->peripheralPtr);
                #endif

                #if defined(STM32G4) || defined(STM32H7) || defined(STM32WB) || defined(STM32L5)|| defined(STM32L4) || defined(STM32U5) || defined(STM32F3) || defined(STM32H5) || defined(STM32F1) || defined(STM32G0)
                while (LL_ADC_IsActiveFlag_EOS(ptradc->peripheralPtr) == 0);
                #if defined(STM32H7) || defined(STM32U5)
                result[ptradc->RegularNoOfConversion-1] = LL_ADC_REG_ReadConversionData32(ptradc->peripheralPtr);
                #else
                result[ptradc->RegularNoOfConversion-1] = LL_ADC_REG_ReadConversionData12(ptradc->peripheralPtr);
                #endif
                LL_ADC_ClearFlag_EOS(ptradc->peripheralPtr);

                #else
                while (LL_ADC_IsActiveFlag_EOCS(ptradc->peripheralPtr) == 0);
                result[ptradc->RegularNoOfConversion-1] = LL_ADC_REG_ReadConversionData12(ptradc->peripheralPtr);
                LL_ADC_ClearFlag_EOCS(ptradc->peripheralPtr);
                #endif

                // #if defined(STM32G4) || defined(STM32H7) || defined(STM32WB) || defined(STM32L5)|| defined(STM32L4) || defined(STM32U5) || defined(STM32F3) || defined(STM32H5)
                // LL_ADC_REG_StartConversion(ptradc->peripheralPtr);
                // while (LL_ADC_IsActiveFlag_EOS(ptradc->peripheralPtr) == 0);
                // #if defined(STM32H7) || defined(STM32U5)
                // result[ptradc->RegularNoOfConversion-1] = LL_ADC_REG_ReadConversionData32(ptradc->peripheralPtr);
                // #else
                // result[ptradc->RegularNoOfConversion-1] = LL_ADC_REG_ReadConversionData12(ptradc->peripheralPtr);
                // #endif
                // LL_ADC_ClearFlag_EOS(ptradc->peripheralPtr);
                // #else //F1
                // LL_ADC_REG_StartConversionSWStart(ptradc->peripheralPtr);
                // while (LL_ADC_IsActiveFlag_EOCS(ptradc->peripheralPtr) == 0);
                // result[ptradc->RegularNoOfConversion-1] = LL_ADC_REG_ReadConversionData12(ptradc->peripheralPtr);
                // LL_ADC_ClearFlag_EOCS(ptradc->peripheralPtr);
                // #endif

                ptradc->RegStatus = ADC_DATA_READ;
                status = 0;
            }
        }
        else if(ADC_READ == triggerType)
        {
            #if defined(STM32G4) || defined(STM32H7) || defined(STM32WB) || defined(STM32L5)|| defined(STM32L4) || defined(STM32U5) || defined(STM32F3) || defined(STM32H5) || defined(STM32F1) || defined(STM32G0)
            if( (ADC_BUSY_BUT_DATA_AVAILABLE == ptradc->RegStatus) || (1 == LL_ADC_IsActiveFlag_EOS(ptradc->peripheralPtr)) || (ADC_OVR == ptradc->RegStatus) )
            {
                LL_ADC_ClearFlag_EOS(ptradc->peripheralPtr);
			#else
			if( (ADC_BUSY_BUT_DATA_AVAILABLE == ptradc->RegStatus) || (1 == LL_ADC_IsActiveFlag_EOCS(ptradc->peripheralPtr)) || (ADC_OVR == ptradc->RegStatus) )
			{
				LL_ADC_ClearFlag_EOCS(ptradc->peripheralPtr);
			#endif
				if(0 == ADC_IsActiveFlagOVR(ptradc))
				{
					status = 0;
				}
				ptradc->RegStatus = ADC_DATA_READ;
				#if defined(STM32H7) || defined(STM32U5)
				result[ptradc->RegularNoOfConversion-1] = LL_ADC_REG_ReadConversionData32(ptradc->peripheralPtr);
				#else
				result[ptradc->RegularNoOfConversion-1] = LL_ADC_REG_ReadConversionData12(ptradc->peripheralPtr);
				#endif
			}
		}
	}
    return status;
}


/*!
* @brief Read regular channel ADC in DMA mode
*
* @param[in] ptradc         Pointer to MW ADC module - mw_adcx
* @param[in] triggerType    ADC trigger type
*                                @arg @ref ADC_TRIGGER
*                                @arg @ref ADC_READ
*                                @arg @ref ADC_TRIGGER_AND_READ
* @param[out] result        Output ADC read data value
*
* @return                   Status of the data field 0-Valid/1- Invalid
*/
uint16_T regularReadADCDMA(ADC_Type_T * ptradc, uint16_T triggerType, ADC_Buffer_DataType_T* result)
{
    uint16_T status = 1;
    /* if ADC is busy and request is not to read the data return status as 1 */
    if(NULL != ptradc->peripheralPtr)
    {
        #if defined(MW_ADC1_DMA_ENABLED) || defined(MW_ADC2_DMA_ENABLED) || defined(MW_ADC3_DMA_ENABLED) || defined(MW_ADC4_DMA_ENABLED) || defined(MW_ADC5_DMA_ENABLED)
        if(ADC_TRIGGER == triggerType)
        {
            status = regularADCTrigger(ptradc);
        }
        else if(ADC_TRIGGER_AND_READ == triggerType)
        {
            if(LL_ADC_REG_IsTriggerSourceSWStart(ptradc->peripheralPtr))
            {
                ptradc->RegStatus = ADC_BUSY;
                #if defined (STM32G4) || defined(STM32H7) || defined(STM32WB) || defined(STM32L5)|| defined(STM32L4) || defined(STM32U5) || defined(STM32F3) || defined(STM32H5) || defined(STM32G0)
                LL_ADC_REG_StartConversion(ptradc->peripheralPtr);
                #else //F1
                LL_ADC_REG_StartConversionSWStart(ptradc->peripheralPtr);
                #endif
                /* Wait until requested number of channels are converted and
                copied to memory buffer using DMA */
                while(ADC_DMA_TRANSFER_FULL_TRIGGERED != ptradc->RegStatus);
                /* Copy ADC data from DMA buffer */
                copyADCChannelsFromDMABuffer(ptradc, result);
                ptradc->RegStatus = ADC_DATA_READ;
                status = 0;
            }
        }
        else if(ADC_READ == triggerType)
        {
            if((ADC_BUSY_BUT_DATA_AVAILABLE == ptradc->RegStatus) || (ADC_DMA_TRANSFER_FULL_TRIGGERED == ptradc->RegStatus) || (ADC_OVR == ptradc->RegStatus))
            {
                ptradc->RegStatus = ADC_DATA_READ;
                /* Copy ADC data from DMA buffer */
                copyADCChannelsFromDMABuffer(ptradc, result);
                status = 0;
            }
        }

        #endif
    }
    return status;
}

/*!
* @brief Read regular channel ADC in Interrupt mode
*
* @param[in] ptradc         Pointer to MW ADC module - mw_adcx
* @param[in] triggerType    ADC trigger type
*                                @arg @ref ADC_TRIGGER
*                                @arg @ref ADC_READ
*                                @arg @ref ADC_TRIGGER_AND_READ
* @param[out] result        Output ADC read data value
*
* @return                   Status of the data field 0-Valid/1- Invalid
*/
uint16_T regularReadADCIntr(ADC_Type_T * ptradc, uint16_T triggerType, ADC_Buffer_DataType_T * result)
{
    uint16_T status = 1;
    /* if ADC is busy and request is not to read the data return status as 1 */
    if(NULL != ptradc->peripheralPtr)
    {
        if(ADC_TRIGGER == triggerType)
        {
            status = regularADCTrigger(ptradc);
        }
        else if(ADC_TRIGGER_AND_READ == triggerType)
        {
            if(LL_ADC_REG_IsTriggerSourceSWStart(ptradc->peripheralPtr))
            {
                ptradc->RegStatus = ADC_BUSY;
                #if defined(STM32G4) || defined(STM32H7) || defined(STM32WB) || defined(STM32L5)|| defined(STM32L4) || defined(STM32U5) || defined(STM32F3) || defined(STM32H5) || defined(STM32G0)
                LL_ADC_REG_StartConversion(ptradc->peripheralPtr);
                #else //F1
                LL_ADC_REG_StartConversionSWStart(ptradc->peripheralPtr);
                #endif
                while(ADC_INT_TRIGGERED != ptradc->RegStatus);
                #if defined(STM32H7) || defined(STM32U5)
                result[ptradc->RegularNoOfConversion-1] = LL_ADC_REG_ReadConversionData32(ptradc->peripheralPtr);
                #else
                result[ptradc->RegularNoOfConversion-1] = LL_ADC_REG_ReadConversionData12(ptradc->peripheralPtr);
                #endif
                ptradc->RegStatus = ADC_DATA_READ;
                status = 0;
            }
        }
        else if(ADC_READ == triggerType)
        {
            if((ADC_BUSY_BUT_DATA_AVAILABLE == ptradc->RegStatus) || (ADC_INT_TRIGGERED == ptradc->RegStatus) || (ADC_OVR == ptradc->RegStatus))
            {
                if(0 == ADC_IsActiveFlagOVR(ptradc))
                {
                    status = 0;
                }
                ptradc->RegStatus = ADC_DATA_READ;
                #if defined(STM32H7) || defined(STM32U5)
                result[ptradc->RegularNoOfConversion-1] = LL_ADC_REG_ReadConversionData32(ptradc->peripheralPtr);
                #else
                result[ptradc->RegularNoOfConversion-1] = LL_ADC_REG_ReadConversionData12(ptradc->peripheralPtr);
                #endif
            }
        }
    }
    return status;
}
#if MW_ADC_INJ_SUPPORTED == 1
/*!
* @brief Read injected channel ADC in normal mode
*
* @param[in] ptradc         Pointer to MW ADC module - mw_adcx
* @param[in] triggerType    ADC trigger type
*                                @arg @ref ADC_TRIGGER
*                                @arg @ref ADC_READ
*                                @arg @ref ADC_TRIGGER_AND_READ
* @param[out] result        Output ADC read data value
*
* @return                   Status of the data field 0-Valid/1- Invalid
*/
uint16_T injectedReadADCNormal(ADC_Type_T * ptradc, uint16_T triggerType, ADC_Buffer_DataType_T *data)
{
    uint16_T status = 1;
    if(NULL != ptradc->peripheralPtr)
    {
        if(ADC_TRIGGER == triggerType)
        {
            status = injectedADCTrigger(ptradc);
        }
        else if(ADC_TRIGGER_AND_READ == triggerType)
        {
            if(LL_ADC_INJ_IsTriggerSourceSWStart(ptradc->peripheralPtr))
            {
                ptradc->InjStatus = ADC_BUSY;
                #if defined(STM32G4) || defined(STM32H7) || defined(STM32WB) || defined(STM32L5)|| defined(STM32L4) || defined(STM32U5) || defined(STM32F3) || defined(STM32H5)
                LL_ADC_INJ_StartConversion(ptradc->peripheralPtr);
                #else //F1
                LL_ADC_INJ_StartConversionSWStart(ptradc->peripheralPtr);
                #endif
                while (LL_ADC_IsActiveFlag_JEOS(ptradc->peripheralPtr) == 0);
                injectedOnlyReadADC(ptradc->peripheralPtr,ptradc->InjectedNoOfConversion,data);
                LL_ADC_ClearFlag_JEOS(ptradc->peripheralPtr);
                ptradc->InjStatus = ADC_DATA_READ;
                status = 0;
            }
        }
        else if(ADC_READ == triggerType)
        {
            if((ADC_BUSY_BUT_DATA_AVAILABLE == ptradc->InjStatus) || (1 == LL_ADC_IsActiveFlag_JEOS(ptradc->peripheralPtr)))
            {
                LL_ADC_ClearFlag_JEOS(ptradc->peripheralPtr);
                ptradc->InjStatus = ADC_DATA_READ;
                injectedOnlyReadADC(ptradc->peripheralPtr,ptradc->InjectedNoOfConversion,data);
                status = 0;
            }
        }
    }
    return status;
}
/*!
* @brief Read injected channel ADC in interrupt mode
*
* @param[in] ptradc         Pointer to MW ADC module - mw_adcx
* @param[in] triggerType    ADC trigger type
*                                @arg @ref ADC_TRIGGER
*                                @arg @ref ADC_READ
*                                @arg @ref ADC_TRIGGER_AND_READ
* @param[out] result        Output ADC read data value
*
* @return                   Status of the data field 0-Valid/1- Invalid
*/
uint16_T injectedReadADCIntr(ADC_Type_T * ptradc, uint16_T triggerType, ADC_Buffer_DataType_T *data)
{
    uint16_T status = 1;
    if(NULL != ptradc->peripheralPtr)
    {
        if(ADC_TRIGGER == triggerType)
        {
            status = injectedADCTrigger(ptradc);
        }
        else if(ADC_TRIGGER_AND_READ == triggerType)
        {
            if(LL_ADC_INJ_IsTriggerSourceSWStart(ptradc->peripheralPtr))
            {
                ptradc->InjStatus = ADC_BUSY;
                #if defined(STM32G4) || defined(STM32H7) || defined(STM32WB) || defined(STM32L5)|| defined(STM32L4) || defined(STM32U5) || defined(STM32F3) || defined(STM32H5)
                LL_ADC_INJ_StartConversion(ptradc->peripheralPtr);
                #else //F1
                LL_ADC_INJ_StartConversionSWStart(ptradc->peripheralPtr);
                #endif
                while(ADC_INT_TRIGGERED != ptradc->InjStatus);
                injectedOnlyReadADC(ptradc->peripheralPtr,ptradc->InjectedNoOfConversion,data);
                ptradc->InjStatus = ADC_DATA_READ;
                status = 0;
            }
        }
        else if(ADC_READ == triggerType)
        {
            if((ADC_BUSY_BUT_DATA_AVAILABLE == ptradc->InjStatus) || ADC_INT_TRIGGERED == ptradc->InjStatus)
            {
                ptradc->InjStatus = ADC_DATA_READ;
                injectedOnlyReadADC(ptradc->peripheralPtr,ptradc->InjectedNoOfConversion,data);
                status = 0;
            }
        }
    }
    return status;
}
#endif

/*!
* @brief De-configure ADC peripheral
*
* @param[in] ptradc                Pointer to ADC module
* @param[in] mode                  ADC mode operated in
*                                       @arg @ref ADC_NORMAL_MODE
*                                       @arg @ref ADC_INTERRUPT_MODE
*                                       @arg @ref ADC_DMA_INTERRUPT_MODE
* @param[in] isRegular             Regular channel configuration
*
* @return                          void
*/
void ADC_Handle_Deinit(ADC_Type_T * ptradc, uint16_T mode, uint16_T isRegualar)
{
    if (ptradc != NULL) {
    /* Disable ADC */
    if (LL_ADC_IsEnabled(ptradc->peripheralPtr))
    {
        LL_ADC_Disable(ptradc->peripheralPtr);
    }
    if (LL_ADC_IsEnabledIT_AWD1(ptradc->peripheralPtr))
    {
        LL_ADC_DisableIT_AWD1(ptradc->peripheralPtr);
    }
    #ifndef STM32F1           
    if (LL_ADC_IsEnabledIT_OVR(ptradc->peripheralPtr))
    {
        LL_ADC_DisableIT_OVR(ptradc->peripheralPtr);
    }
    #endif
    if(isRegualar)
    {
        if(ADC_NORMAL_MODE == mode)
        {
            /* Normal - Software trigger Polling */
        }
        else if(ADC_INTERRUPT_MODE == mode)
        {
            /* Disable ADC EOC for ISR to get trigger */
            #if defined(STM32G4) || defined(STM32H7) || defined(STM32WB) || defined(STM32L5)|| defined(STM32L4) || defined(STM32U5) || defined(STM32F3) || defined(STM32H5) || defined(STM32F1) || defined(STM32G0)
            LL_ADC_DisableIT_EOS(ptradc->peripheralPtr);
            #else
            LL_ADC_DisableIT_EOCS(ptradc->peripheralPtr);
            #endif
        }
        else if(ADC_DMA_INTERRUPT_MODE == mode)
        {
            deconfigure_ADCs_DMA(ptradc->peripheralPtr,ptradc->dmaPeripheralPtr,ptradc->dmastream);
            /* Set DMA transfer to None */
            #ifndef STM32H7
            LL_ADC_REG_SetDMATransfer(ptradc->peripheralPtr, LL_ADC_REG_DMA_TRANSFER_NONE);
            #endif
        }
        ptradc->InternalBufferPtr = NULL;
        ptradc->InternalBufferSize = 0;
        ptradc->dmaPeripheralPtr = NULL;
        ptradc->dmastream = 0;
        ptradc->RegularNoOfConversion = 0;
        ptradc->RegStatus = ADC_DEINIT;
        LL_ADC_REG_SetSequencerLength(ptradc->peripheralPtr,ptradc->RegularNoOfConversion);
    }
    else
    {
        ptradc->InjectedNoOfConversion = 0;
        ptradc->InjStatus = ADC_DEINIT;
		#if MW_ADC_INJ_SUPPORTED == 1
        if(ADC_INTERRUPT_MODE == mode)
        {
            /* Disable ADC EOC for ISR to get trigger */
            LL_ADC_DisableIT_JEOS(ptradc->peripheralPtr);
        }
		#endif
		
    }
}
}

__STATIC_INLINE int8_t adcDisable(ADC_Type_T * ptradc)
{
    int8_t isEnabled;
    isEnabled = LL_ADC_IsEnabled(ptradc->peripheralPtr);
    if (isEnabled == 1)
     {
        /* Disable the ADC module */
        LL_ADC_Disable(ptradc->peripheralPtr);
     }
     return isEnabled;
}

/* ADC Calibration functions */

void enableADCAutomaticCalibration (ADC_Type_T * ptradc, uint32_T calibrationMode, uint8_T adcConversionMode)
{
    #if defined(STM32H7)
    adcDisable(ptradc);
    if(adcConversionMode == 0) /* Only single ended calibration */
    {
        adcDisable(ptradc);
        LL_ADC_StartCalibration (ptradc->peripheralPtr, calibrationMode, LL_ADC_SINGLE_ENDED);
        while(LL_ADC_IsCalibrationOnGoing(ptradc->peripheralPtr) == 1) {}
    }
    else if(adcConversionMode == 1) /*Only differential ended calibration */
    {
		#if defined(LL_ADC_DIFFERENTIAL_ENDED)
        adcDisable(ptradc);
        LL_ADC_StartCalibration (ptradc->peripheralPtr, calibrationMode, LL_ADC_DIFFERENTIAL_ENDED);
        while(LL_ADC_IsCalibrationOnGoing(ptradc->peripheralPtr) == 1) {}
		#endif

    }
    else /*Both single and differential ended calibration */	
	{ 	
        adcDisable(ptradc);
		LL_ADC_StartCalibration (ptradc->peripheralPtr, calibrationMode, LL_ADC_SINGLE_ENDED);
		while(LL_ADC_IsCalibrationOnGoing(ptradc->peripheralPtr) == 1) {}
		
		#if defined(LL_ADC_DIFFERENTIAL_ENDED)
        adcDisable(ptradc);
		LL_ADC_StartCalibration (ptradc->peripheralPtr, calibrationMode, LL_ADC_DIFFERENTIAL_ENDED);
		while(LL_ADC_IsCalibrationOnGoing(ptradc->peripheralPtr) == 1) {}
		#endif
    }
    /*Delay between end of ADC calibration and ADC Start*/
    volatile uint32_T count = LL_ADC_DELAY_CALIB_ENABLE_ADC_CYCLES;
    while(count > 0)
    {
        count-- ;
    }
    #endif
    #if defined(STM32U5)
        adcDisable(ptradc);
        LL_ADC_StartCalibration (ptradc->peripheralPtr, calibrationMode);
	    while(LL_ADC_IsCalibrationOnGoing(ptradc->peripheralPtr) == 1) {}
        /*Delay between end of ADC calibration and ADC Start*/
        volatile uint32_T count = LL_ADC_DELAY_CALIB_ENABLE_ADC_CYCLES;
        while(count > 0)
        {
            count-- ;
        }
    #endif
}

void enableADCAutomaticCalibrationOffset (ADC_Type_T * ptradc, uint8_T adcConversionMode)
{
    int8_t isEnabled;
    #if defined(STM32G4) || defined(STM32WB) || defined(STM32L5) || defined(STM32L4) || defined(STM32F3) || defined(STM32H5) 
    volatile int16_t cnt;
    isEnabled = adcDisable(ptradc);
    if(adcConversionMode == 0)
    {        
        isEnabled = adcDisable(ptradc);
        LL_ADC_StartCalibration (ptradc->peripheralPtr, LL_ADC_SINGLE_ENDED);        
        while(LL_ADC_IsCalibrationOnGoing(ptradc->peripheralPtr) == 1) {}
    }
    else if(adcConversionMode == 1)
    {
        #if defined(LL_ADC_DIFFERENTIAL_ENDED)
        isEnabled = adcDisable(ptradc);
        LL_ADC_StartCalibration (ptradc->peripheralPtr, LL_ADC_DIFFERENTIAL_ENDED);
        while(LL_ADC_IsCalibrationOnGoing(ptradc->peripheralPtr) == 1) {}
        #endif
    }
    else {
        isEnabled = adcDisable(ptradc);
        LL_ADC_StartCalibration (ptradc->peripheralPtr, LL_ADC_SINGLE_ENDED);
        while(LL_ADC_IsCalibrationOnGoing(ptradc->peripheralPtr) == 1) {}
        //For ADC_SUPPORT_2_5_MSPS only single ADC mode is available
        #if defined(LL_ADC_DIFFERENTIAL_ENDED)    
        /* Delay between starting ADC Single Ended and Differential Ended Calibration */
        for (cnt = 0; cnt < LL_ADC_DELAY_CALIB_ENABLE_ADC_CYCLES; cnt++)
        {
        	__NOP();
        }
        isEnabled = adcDisable(ptradc);
        LL_ADC_StartCalibration (ptradc->peripheralPtr, LL_ADC_DIFFERENTIAL_ENDED);
        while(LL_ADC_IsCalibrationOnGoing(ptradc->peripheralPtr) == 1) {}
        #endif

    }
    /*Delay between end of ADC calibration and ADC Start */
    for (cnt = 0; cnt < LL_ADC_DELAY_CALIB_ENABLE_ADC_CYCLES; cnt++)
    {
      	__NOP();
    }

    if (1 == isEnabled)
    {
    	LL_ADC_Enable(ptradc->peripheralPtr);
    }
    #elif defined(STM32F1)
    int32_t wait_loop_index;
    isEnabled = LL_ADC_IsEnabled(ptradc->peripheralPtr);
    if (0 == isEnabled)
    {
        /* Enable the ADC module */
        LL_ADC_Enable(ptradc->peripheralPtr);
    }
    wait_loop_index = LL_ADC_DELAY_ENABLE_CALIB_ADC_CYCLES;
    while(wait_loop_index != 0)
    {
      wait_loop_index--;
    }
    LL_ADC_StartCalibration (ptradc->peripheralPtr);
    while(LL_ADC_IsCalibrationOnGoing(ptradc->peripheralPtr) == 1) {}
    #endif
}


/* LocalWords:  ptradc mw adcx ADCx DMAx halfword Addr PERIPH IRQ ISR OVR ioc EOC INJ tempptradc dma
* LocalWords:  JEOS EOCS dmastream HWI CMP MSPS
*/
