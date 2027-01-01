/**
 * @file			std_macros.h
 * @author			Abdrahman Ezzat
 * @see				https://github.com/abdrrrahman
 * @layer			LIB
 * @module			Standard Macros
 * @version			0.1
 * @date			2026-10-27
 * @brief			
 */

#ifndef STD_MACROS_H_
#define STD_MACROS_H_

#define REGISTER_SIZE 8

#define SET_BIT(reg, bit) reg |= (1 << bit)
#define CLR_BIT(reg, bit) reg &= ~(1 << bit)
#define TOG_BIT(reg, bit) reg ^= (1 << bit)
#define READ_BIT(reg, bit) ((reg & (1 << bit)) >> bit)
#define IS_BIT_SET(reg, bit) (reg & (1 << bit)) >> bit
#define IS_BIT_CLR(reg, bit) !((reg & (1 << bit)) >> bit)
#define ROR(reg, num) reg = (reg << (REGISTER_SIZE - num)) | (reg >> (num))
#define ROL(reg, num) reg = (reg >> (REGISTER_SIZE - num)) | (reg << (num))

#endif