//Binary utilities.

#ifndef BINARY_H_INCLUDED
#define BINARY_H_INCLUDED

#define BINARY_SET_MASK(address, mask) *(address) |= (mask) //Set all masked bits in value at address.
#define BINARY_CLEAR_MASK(address, mask) *(address) &= ~(mask) //Clear all masked bits in value at address.
#define BINARY_APPLY_MASK(address, mask) (*(address) & (mask)) //Return all masked bits present in value at address.
#define BINARY_CHECK_MASK(address, mask) (BINARY_APPLY_MASK(address, mask) > 0) //Evaluate to true if one or more masked bits are set in value at address. Otherwise, evaluate to false.

#define BINARY_SET_BIT(address, offset) BINARY_SET_MASK(address, 1 << (offset)) //Set nth bit in value at address.
#define BINARY_CLEAR_BIT(address, offset) BINARY_CLEAR_MASK(address, 1 << (offset)) //Clear nth bit in value at address.
#define BINARY_GET_BIT(address, offset) (BINARY_APPLY_MASK(address, 1 << (offset)) >> (offset)) //Return value of nth bit in value at address.
#define BINARY_CHECK_BIT(address, offset) (BINARY_APPLY_MASK(address, 1 << (offset)) > 0) //Evaluate to true if nth bit is set in value at address. Otherwise, evaluate to false.

#define BINARY_WRITE_BITS(address, offset, width, value) *(address) = (*(address) & ~(((1 << (width)) - 1) << (offset))) | ((value) << (offset)) //Write binary string to offset of value at address.
#define BINARY_GET_BITS(address, offset, width) (BINARY_APPLY_MASK(address, ((1 << (width)) - 1) << (offset)) >> (offset)) //Return binary string at offset of value in address.

#endif
