/*
 * main.h
 *
 *  Created on: May 30, 2026
 *      Author: PC
 */

#ifndef MAIN_H_
#define MAIN_H_

typedef union{

	volatile uint32_t whole;
	struct{
		uint32_t PIN0 :2;
		uint32_t PIN1 :2;
		uint32_t PIN2 :2;
		uint32_t PIN3 :2;
		uint32_t PIN4 :2;
		uint32_t PIN5 :2;
		uint32_t PIN6 :2;
		uint32_t PIN7 :2;
		uint32_t PIN8 :2;
		uint32_t PIN9 :2;
		uint32_t PIN10 :2;
		uint32_t PIN11 :2;
		uint32_t PIN12 :2;
		uint32_t PIN13 :2;
		uint32_t PIN14 :2;
		uint32_t PIN15 :2;
	}bits;

}MODER_t;

typedef union {
	volatile uint32_t all;
	struct{
		uint32_t gpioa_en :1;
		uint32_t gpiob_en :1;
		uint32_t gpioc_en :1;
		uint32_t gpiod_en :1;
		uint32_t gpioe_en :1;
		uint32_t gpiof_en :1;
		uint32_t gpiog_en :1;
		uint32_t gpioh_en :1;
		uint32_t res1 :4;
		uint32_t crc_en :1;
		uint32_t res2 :5;
		uint32_t bkpsram_en :1;
		uint32_t res3 :2;
		uint32_t dma1_en :1;
		uint32_t dma2_en :1;
		uint32_t res4 :6;
		uint32_t otghs_en :1;
		uint32_t otghsulpi_en :1;
		uint32_t res5 :1;
	}bits;

}RCC_AHB1ENR_t;

typedef union {
	volatile uint32_t all;
	struct{
		uint32_t tim2_en :1;
		uint32_t tim3_en :1;
		uint32_t tim4_en :1;
		uint32_t tim5_en :1;
		uint32_t tim6_en :1;
		uint32_t tim7_en :1;
		uint32_t tim12_en :1;
		uint32_t tim13_en :1;
		uint32_t tim14_en :1;
		uint32_t res1 :1;
		uint32_t res2 :1;
		uint32_t wwdg_en :1;
		uint32_t res3 :1;
		uint32_t res4 :1;
		uint32_t spi2_en :1;
		uint32_t spi3_en :1;
		uint32_t spdifrx_en :1;
		uint32_t usart2_en :1;
		uint32_t usart3_en :1;
		uint32_t uart4_en :1;
		uint32_t uart5_en :1;
		uint32_t i2c1_en :1;
		uint32_t i2c2_en :1;
		uint32_t i2c3_en :1;
		uint32_t fmpi2c1_en :1;
		uint32_t can1_en :1;
		uint32_t can2_en :1;
		uint32_t cec_en :1;
		uint32_t pwr_en :1;
		uint32_t dac_en :1;
		uint32_t res5 :1;
		uint32_t res6 :1;
	}bits;

}RCC_APB1ENR_t;



typedef struct{
	volatile MODER_t MODER;
	uint32_t volatile OTYPER;
	uint32_t volatile OSPEEDR;
	uint32_t volatile PUPDR;
	uint32_t volatile IDR;
	uint32_t volatile ODR;
	uint32_t volatile BSRR;
	uint32_t volatile LCKR;
	uint32_t volatile AFRL;
	uint32_t volatile AFRH;
}GPIO_Def;

typedef struct{
	uint32_t volatile RCC_CR;
	uint32_t volatile RCC_PLLCFGR;
	uint32_t volatile RCC_CFGR;
	uint32_t volatile RCC_CIR;
	uint32_t volatile RCC_AHB1RSTR;
	uint32_t volatile RCC_AHB2RSTR;
	uint32_t volatile RCC_AHB3RSTR;
	uint32_t volatile Reserved1;
	uint32_t volatile RCC_APB1RSTR;
	uint32_t volatile RCC_APB2RSTR;
	uint32_t volatile Reserved2;
	uint32_t volatile Reserved3;
	volatile RCC_AHB1ENR_t RCC_AHB1ENR;
	uint32_t volatile RCC_AHB2ENR;
	uint32_t volatile RCC_AHB3ENR;
	uint32_t volatile Reserved4;
	volatile RCC_APB1ENR_t RCC_APB1ENR;
	uint32_t volatile RCC_APB2ENR;
	uint32_t volatile Reserved5;
	uint32_t volatile Reserved6;
	uint32_t volatile RCC_AHB1LPENR;
	uint32_t volatile RCC_AHB2LPENR;
	uint32_t volatile RCC_AHB3LPENR;
	uint32_t volatile Reserved7;
	uint32_t volatile RCC_APB1LPENR;
	uint32_t volatile RCC_APB2LPENR;
	uint32_t volatile Reserved8;
	uint32_t volatile Reserved9;
}RCC_Def;

typedef struct{
	uint32_t volatile USART_SR;
	uint32_t volatile USART_DR;
	uint32_t volatile USART_BRR;
	uint32_t volatile USART_CR1;
	uint32_t volatile USART_CR2;
	uint32_t volatile USART_CR3;
	uint32_t volatile USART_GTPR;
}USART_Def;


#endif /* MAIN_H_ */
