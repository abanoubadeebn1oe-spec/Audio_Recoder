/*
 * SPI_Private.h
 *
 *  Created on: Dec 6, 2026
 *      Author: Abanob
 */

#ifndef MCAL_SPI_SPI_PRIVATE_H_
#define MCAL_SPI_SPI_PRIVATE_H_

         _

#include <stdint.h>

/* ================= SPI Register Bits ================= */
typedef enum
{
    /* SPCR Bits (Sequential from Bit 0 to 7) */
    SPR0,       /* Bit 0: SPI Clock Rate Select 0 */
    SPR1,       /* Bit 1: SPI Clock Rate Select 1 */
    CPHA,       /* Bit 2: Clock Phase */
    CPOL,       /* Bit 3: Clock Polarity */
    MSTR,       /* Bit 4: Master/Slave Select */
    DORD,       /* Bit 5: Data Order */
    SPE,        /* Bit 6: SPI Enable */
    SPIE,       /* Bit 7: SPI Interrupt Enable */

    /* SPSR Bits (Explicit assignment due to reserved bits in between) */
    SPI2X = 0,  /* Bit 0: Double SPI Speed Bit */
    WCOL  = 6,  /* Bit 6: Write Collision Flag */
    SPIF  = 7   /* Bit 7: SPI Interrupt Flag */

} SPI_BitName_t;


/* ============== Configuration Options ============== */

typedef enum
{
	SPI_MASTER,
	SPI_SLAVE
}SPI_MODE_t;

typedef enum
{
	SMSB_First,
	LSB_First
}SPI_DataOrder_t;

typedef enum
{
	Rising_Falling,
	Falling_Rising
}SPI_CLKPolarity_t;

typedef enum
{
	Sample_Leading,
	Sample_Trailing
}SPI_CLKPhase_t;

typedef enum
{
	SPI_IntEnable,
	SPI_IntDisable
}SPI_InerruptState_t;

typedef enum
{
	SPI_DoubleSpeedEnable,
	SPI_DoubleSpeedDisable
}SPI_DoubleSpeed_t;

typedef enum
{
	SPI_CLKDiv4,
	SPI_CLKDiv16,
	SPI_CLKDiv64,
	SPI_CLKDiv128
}SPI_CLKDivision_t;



#endif /* MCAL_SPI_SPI_PRIVATE_H_ */
