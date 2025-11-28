#include "display.h"

#include <stdio.h>
#include "cmsis/cmsis_device.h"

#include "binary.h"
#include "system.h"
#include "potentiometer.h"
#include "frequency_meter.h"

SPI_HandleTypeDef display_spi_handle; //Internal SPI handle.
typedef uint8_t display_spi_byte_t; //SPI byte type.
typedef display_spi_byte_t display_spi_command_t; //SPI command type.
typedef display_spi_byte_t display_spi_datum_t; //SPI datum type.

//SPI initialization command sequence.
const display_spi_command_t DISPLAY_SPI_INITIALIZE_COMMANDS[] = {
    0xAE,
    0x20, 0x00,
    0x40,
    0xA0 | 0x01,
    0xA8, 0x40 - 1,
    0xC0 | 0x08,
    0xD3, 0x00,
    0xDA, 0x32,
    0xD5, 0x80,
    0xD9, 0x22,
    0xDB, 0x30,
    0x81, 0xFF,
    0xA4,
    0xA6,
    0xAD, 0x30,
    0x8D, 0x10,
    0xAE | 0x01,
    0xC0,
    0xA0
};

//SPI character data.
const display_spi_datum_t DISPLAY_SPI_CHARACTERS[][8] = {
    {0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000},  // SPACE
    {0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000},  // SPACE
    {0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000},  // SPACE
    {0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000},  // SPACE
    {0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000},  // SPACE
    {0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000},  // SPACE
    {0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000},  // SPACE
    {0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000},  // SPACE
    {0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000},  // SPACE
    {0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000},  // SPACE
    {0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000},  // SPACE
    {0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000},  // SPACE
    {0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000},  // SPACE
    {0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000},  // SPACE
    {0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000},  // SPACE
    {0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000},  // SPACE
    {0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000},  // SPACE
    {0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000},  // SPACE
    {0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000},  // SPACE
    {0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000},  // SPACE
    {0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000},  // SPACE
    {0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000},  // SPACE
    {0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000},  // SPACE
    {0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000},  // SPACE
    {0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000},  // SPACE
    {0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000},  // SPACE
    {0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000},  // SPACE
    {0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000},  // SPACE
    {0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000},  // SPACE
    {0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000},  // SPACE
    {0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000},  // SPACE
    {0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000},  // SPACE
    {0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000},  // SPACE
    {0b00000000, 0b00000000, 0b01011111, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000},  // !
    {0b00000000, 0b00000111, 0b00000000, 0b00000111, 0b00000000, 0b00000000, 0b00000000, 0b00000000},  // "
    {0b00010100, 0b01111111, 0b00010100, 0b01111111, 0b00010100, 0b00000000, 0b00000000, 0b00000000},  // #
    {0b00100100, 0b00101010, 0b01111111, 0b00101010, 0b00010010, 0b00000000, 0b00000000, 0b00000000},  // $
    {0b00100011, 0b00010011, 0b00001000, 0b01100100, 0b01100010, 0b00000000, 0b00000000, 0b00000000},  // %
    {0b00110110, 0b01001001, 0b01010101, 0b00100010, 0b01010000, 0b00000000, 0b00000000, 0b00000000},  // &
    {0b00000000, 0b00000101, 0b00000011, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000},  // '
    {0b00000000, 0b00011100, 0b00100010, 0b01000001, 0b00000000, 0b00000000, 0b00000000, 0b00000000},  // (
    {0b00000000, 0b01000001, 0b00100010, 0b00011100, 0b00000000, 0b00000000, 0b00000000, 0b00000000},  //)
    {0b00010100, 0b00001000, 0b00111110, 0b00001000, 0b00010100, 0b00000000, 0b00000000, 0b00000000},  // *
    {0b00001000, 0b00001000, 0b00111110, 0b00001000, 0b00001000, 0b00000000, 0b00000000, 0b00000000},  // +
    {0b00000000, 0b01010000, 0b00110000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000},  // ,
    {0b00001000, 0b00001000, 0b00001000, 0b00001000, 0b00001000, 0b00000000, 0b00000000, 0b00000000},  // -
    {0b00000000, 0b01100000, 0b01100000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000},  // .
    {0b00100000, 0b00010000, 0b00001000, 0b00000100, 0b00000010, 0b00000000, 0b00000000, 0b00000000},  // /
    {0b00111110, 0b01010001, 0b01001001, 0b01000101, 0b00111110, 0b00000000, 0b00000000, 0b00000000},  // 0
    {0b00000000, 0b01000010, 0b01111111, 0b01000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000},  // 1
    {0b01000010, 0b01100001, 0b01010001, 0b01001001, 0b01000110, 0b00000000, 0b00000000, 0b00000000},  // 2
    {0b00100001, 0b01000001, 0b01000101, 0b01001011, 0b00110001, 0b00000000, 0b00000000, 0b00000000},  // 3
    {0b00011000, 0b00010100, 0b00010010, 0b01111111, 0b00010000, 0b00000000, 0b00000000, 0b00000000},  // 4
    {0b00100111, 0b01000101, 0b01000101, 0b01000101, 0b00111001, 0b00000000, 0b00000000, 0b00000000},  // 5
    {0b00111100, 0b01001010, 0b01001001, 0b01001001, 0b00110000, 0b00000000, 0b00000000, 0b00000000},  // 6
    {0b00000011, 0b00000001, 0b01110001, 0b00001001, 0b00000111, 0b00000000, 0b00000000, 0b00000000},  // 7
    {0b00110110, 0b01001001, 0b01001001, 0b01001001, 0b00110110, 0b00000000, 0b00000000, 0b00000000},  // 8
    {0b00000110, 0b01001001, 0b01001001, 0b00101001, 0b00011110, 0b00000000, 0b00000000, 0b00000000},  // 9
    {0b00000000, 0b00110110, 0b00110110, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000},  // :
    {0b00000000, 0b01010110, 0b00110110, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000},  // ;
    {0b00001000, 0b00010100, 0b00100010, 0b01000001, 0b00000000, 0b00000000, 0b00000000, 0b00000000},  // <
    {0b00010100, 0b00010100, 0b00010100, 0b00010100, 0b00010100, 0b00000000, 0b00000000, 0b00000000},  // =
    {0b00000000, 0b01000001, 0b00100010, 0b00010100, 0b00001000, 0b00000000, 0b00000000, 0b00000000},  // >
    {0b00000010, 0b00000001, 0b01010001, 0b00001001, 0b00000110, 0b00000000, 0b00000000, 0b00000000},  // ?
    {0b00110010, 0b01001001, 0b01111001, 0b01000001, 0b00111110, 0b00000000, 0b00000000, 0b00000000},  // @
    {0b01111110, 0b00010001, 0b00010001, 0b00010001, 0b01111110, 0b00000000, 0b00000000, 0b00000000},  // A
    {0b01111111, 0b01001001, 0b01001001, 0b01001001, 0b00110110, 0b00000000, 0b00000000, 0b00000000},  // B
    {0b00111110, 0b01000001, 0b01000001, 0b01000001, 0b00100010, 0b00000000, 0b00000000, 0b00000000},  // C
    {0b01111111, 0b01000001, 0b01000001, 0b00100010, 0b00011100, 0b00000000, 0b00000000, 0b00000000},  // D
    {0b01111111, 0b01001001, 0b01001001, 0b01001001, 0b01000001, 0b00000000, 0b00000000, 0b00000000},  // E
    {0b01111111, 0b00001001, 0b00001001, 0b00001001, 0b00000001, 0b00000000, 0b00000000, 0b00000000},  // F
    {0b00111110, 0b01000001, 0b01001001, 0b01001001, 0b01111010, 0b00000000, 0b00000000, 0b00000000},  // G
    {0b01111111, 0b00001000, 0b00001000, 0b00001000, 0b01111111, 0b00000000, 0b00000000, 0b00000000},  // H
    {0b01000000, 0b01000001, 0b01111111, 0b01000001, 0b01000000, 0b00000000, 0b00000000, 0b00000000},  // I
    {0b00100000, 0b01000000, 0b01000001, 0b00111111, 0b00000001, 0b00000000, 0b00000000, 0b00000000},  // J
    {0b01111111, 0b00001000, 0b00010100, 0b00100010, 0b01000001, 0b00000000, 0b00000000, 0b00000000},  // K
    {0b01111111, 0b01000000, 0b01000000, 0b01000000, 0b01000000, 0b00000000, 0b00000000, 0b00000000},  // L
    {0b01111111, 0b00000010, 0b00001100, 0b00000010, 0b01111111, 0b00000000, 0b00000000, 0b00000000},  // M
    {0b01111111, 0b00000100, 0b00001000, 0b00010000, 0b01111111, 0b00000000, 0b00000000, 0b00000000},  // N
    {0b00111110, 0b01000001, 0b01000001, 0b01000001, 0b00111110, 0b00000000, 0b00000000, 0b00000000},  // O
    {0b01111111, 0b00001001, 0b00001001, 0b00001001, 0b00000110, 0b00000000, 0b00000000, 0b00000000},  // P
    {0b00111110, 0b01000001, 0b01010001, 0b00100001, 0b01011110, 0b00000000, 0b00000000, 0b00000000},  // Q
    {0b01111111, 0b00001001, 0b00011001, 0b00101001, 0b01000110, 0b00000000, 0b00000000, 0b00000000},  // R
    {0b01000110, 0b01001001, 0b01001001, 0b01001001, 0b00110001, 0b00000000, 0b00000000, 0b00000000},  // S
    {0b00000001, 0b00000001, 0b01111111, 0b00000001, 0b00000001, 0b00000000, 0b00000000, 0b00000000},  // T
    {0b00111111, 0b01000000, 0b01000000, 0b01000000, 0b00111111, 0b00000000, 0b00000000, 0b00000000},  // U
    {0b00011111, 0b00100000, 0b01000000, 0b00100000, 0b00011111, 0b00000000, 0b00000000, 0b00000000},  // V
    {0b00111111, 0b01000000, 0b00111000, 0b01000000, 0b00111111, 0b00000000, 0b00000000, 0b00000000},  // W
    {0b01100011, 0b00010100, 0b00001000, 0b00010100, 0b01100011, 0b00000000, 0b00000000, 0b00000000},  // X
    {0b00000111, 0b00001000, 0b01110000, 0b00001000, 0b00000111, 0b00000000, 0b00000000, 0b00000000},  // Y
    {0b01100001, 0b01010001, 0b01001001, 0b01000101, 0b01000011, 0b00000000, 0b00000000, 0b00000000},  // Z
    {0b01111111, 0b01000001, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000},  // [
    {0b00010101, 0b00010110, 0b01111100, 0b00010110, 0b00010101, 0b00000000, 0b00000000, 0b00000000},  // back slash
    {0b00000000, 0b00000000, 0b00000000, 0b01000001, 0b01111111, 0b00000000, 0b00000000, 0b00000000},  // ]
    {0b00000100, 0b00000010, 0b00000001, 0b00000010, 0b00000100, 0b00000000, 0b00000000, 0b00000000},  // ^
    {0b01000000, 0b01000000, 0b01000000, 0b01000000, 0b01000000, 0b00000000, 0b00000000, 0b00000000},  // _
    {0b00000000, 0b00000001, 0b00000010, 0b00000100, 0b00000000, 0b00000000, 0b00000000, 0b00000000},  // `
    {0b00100000, 0b01010100, 0b01010100, 0b01010100, 0b01111000, 0b00000000, 0b00000000, 0b00000000},  // a
    {0b01111111, 0b01001000, 0b01000100, 0b01000100, 0b00111000, 0b00000000, 0b00000000, 0b00000000},  // b
    {0b00111000, 0b01000100, 0b01000100, 0b01000100, 0b00100000, 0b00000000, 0b00000000, 0b00000000},  // c
    {0b00111000, 0b01000100, 0b01000100, 0b01001000, 0b01111111, 0b00000000, 0b00000000, 0b00000000},  // d
    {0b00111000, 0b01010100, 0b01010100, 0b01010100, 0b00011000, 0b00000000, 0b00000000, 0b00000000},  // e
    {0b00001000, 0b01111110, 0b00001001, 0b00000001, 0b00000010, 0b00000000, 0b00000000, 0b00000000},  // f
    {0b00001100, 0b01010010, 0b01010010, 0b01010010, 0b00111110, 0b00000000, 0b00000000, 0b00000000},  // g
    {0b01111111, 0b00001000, 0b00000100, 0b00000100, 0b01111000, 0b00000000, 0b00000000, 0b00000000},  // h
    {0b00000000, 0b01000100, 0b01111101, 0b01000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000},  // i
    {0b00100000, 0b01000000, 0b01000100, 0b00111101, 0b00000000, 0b00000000, 0b00000000, 0b00000000},  // j
    {0b01111111, 0b00010000, 0b00101000, 0b01000100, 0b00000000, 0b00000000, 0b00000000, 0b00000000},  // k
    {0b00000000, 0b01000001, 0b01111111, 0b01000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000},  // l
    {0b01111100, 0b00000100, 0b00011000, 0b00000100, 0b01111000, 0b00000000, 0b00000000, 0b00000000},  // m
    {0b01111100, 0b00001000, 0b00000100, 0b00000100, 0b01111000, 0b00000000, 0b00000000, 0b00000000},  // n
    {0b00111000, 0b01000100, 0b01000100, 0b01000100, 0b00111000, 0b00000000, 0b00000000, 0b00000000},  // o
    {0b01111100, 0b00010100, 0b00010100, 0b00010100, 0b00001000, 0b00000000, 0b00000000, 0b00000000},  // p
    {0b00001000, 0b00010100, 0b00010100, 0b00011000, 0b01111100, 0b00000000, 0b00000000, 0b00000000},  // q
    {0b01111100, 0b00001000, 0b00000100, 0b00000100, 0b00001000, 0b00000000, 0b00000000, 0b00000000},  // r
    {0b01001000, 0b01010100, 0b01010100, 0b01010100, 0b00100000, 0b00000000, 0b00000000, 0b00000000},  // s
    {0b00000100, 0b00111111, 0b01000100, 0b01000000, 0b00100000, 0b00000000, 0b00000000, 0b00000000},  // t
    {0b00111100, 0b01000000, 0b01000000, 0b00100000, 0b01111100, 0b00000000, 0b00000000, 0b00000000},  // u
    {0b00011100, 0b00100000, 0b01000000, 0b00100000, 0b00011100, 0b00000000, 0b00000000, 0b00000000},  // v
    {0b00111100, 0b01000000, 0b00111000, 0b01000000, 0b00111100, 0b00000000, 0b00000000, 0b00000000},  // w
    {0b01000100, 0b00101000, 0b00010000, 0b00101000, 0b01000100, 0b00000000, 0b00000000, 0b00000000},  // x
    {0b00001100, 0b01010000, 0b01010000, 0b01010000, 0b00111100, 0b00000000, 0b00000000, 0b00000000},  // y
    {0b01000100, 0b01100100, 0b01010100, 0b01001100, 0b01000100, 0b00000000, 0b00000000, 0b00000000},  // z
    {0b00000000, 0b00001000, 0b00110110, 0b01000001, 0b00000000, 0b00000000, 0b00000000, 0b00000000},  // {
    {0b00000000, 0b00000000, 0b01111111, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000},  // |
    {0b00000000, 0b01000001, 0b00110110, 0b00001000, 0b00000000, 0b00000000, 0b00000000, 0b00000000},  // }
    {0b00001000, 0b00001000, 0b00101010, 0b00011100, 0b00001000, 0b00000000, 0b00000000, 0b00000000},  // ~
    {0b00001000, 0b00011100, 0b00101010, 0b00001000, 0b00001000, 0b00000000, 0b00000000, 0b00000000}   // <-
};

void display_spi_transmit_byte(display_spi_byte_t byte); //Transmit byte to SPI device.
void display_spi_transmit_command(display_spi_command_t command); //Transmit command to SPI device.
void display_spi_transmit_datum(display_spi_datum_t datum); //Transmit datum to SPI device.

void display_initialize() {
    BINARY_SET_MASK(&RCC->AHBENR, RCC_AHBENR_GPIOBEN); //Enable GPIO port B clock.
    BINARY_SET_MASK(&RCC->APB1ENR, RCC_APB1ENR_SPI2EN); //Enable SPI2 clock.

    //Configure GPIO port B.
    //Configure pin 8 for SPI chip select.
    BINARY_WRITE_BITS(&GPIOB->MODER, GPIO_MODER_MODER8_Pos, 2, 0b01); //Set mode to general purpose output.
    BINARY_CLEAR_MASK(&GPIOB->OTYPER, GPIO_OTYPER_OT_8); //Set output type to push-pull.
    BINARY_WRITE_BITS(&GPIOB->OSPEEDR, GPIO_OSPEEDR_OSPEEDR8_Pos, 2, 0b01); //Set output speed to medium.
    BINARY_WRITE_BITS(&GPIOB->PUPDR, GPIO_PUPDR_PUPDR8_Pos, 2, 0b00); //Disable pull-up and pull-down.

    //Configure pin 9 for SPI data/command.
    BINARY_WRITE_BITS(&GPIOB->MODER, GPIO_MODER_MODER9_Pos, 2, 0b01); //Set mode to general purpose output.
    BINARY_CLEAR_MASK(&GPIOB->OTYPER, GPIO_OTYPER_OT_9); //Set output type to push-pull.
    BINARY_WRITE_BITS(&GPIOB->OSPEEDR, GPIO_OSPEEDR_OSPEEDR9_Pos, 2, 0b01); //Set output speed to medium.
    BINARY_WRITE_BITS(&GPIOB->PUPDR, GPIO_PUPDR_PUPDR9_Pos, 2, 0b00); //Disable pull-up and pull-down.

    //Configure pin 11 for SPI reset.
    BINARY_WRITE_BITS(&GPIOB->MODER, GPIO_MODER_MODER11_Pos, 2, 0b01); //Set mode to general purpose output.
    BINARY_CLEAR_MASK(&GPIOB->OTYPER, GPIO_OTYPER_OT_11); //Set output type to push-pull.
    BINARY_WRITE_BITS(&GPIOB->OSPEEDR, GPIO_OSPEEDR_OSPEEDR11_Pos, 2, 0b01); //Set output speed to medium.
    BINARY_WRITE_BITS(&GPIOB->PUPDR, GPIO_PUPDR_PUPDR11_Pos, 2, 0b00); //Disable pull-up and pull-down.

    //Configure pin 13 for SPI clock.
    BINARY_WRITE_BITS(&GPIOB->MODER, GPIO_MODER_MODER13_Pos, 2, 0b10); //Set mode to alternate function.
    BINARY_CLEAR_MASK(&GPIOB->OTYPER, GPIO_OTYPER_OT_13); //Set output type to push-pull.
    BINARY_WRITE_BITS(&GPIOB->OSPEEDR, GPIO_OSPEEDR_OSPEEDR13_Pos, 2, 0b01); //Set output speed to medium.
    BINARY_WRITE_BITS(&GPIOB->PUPDR, GPIO_PUPDR_PUPDR13_Pos, 2, 0b00); //Disable pull-up and pull-down.
    BINARY_WRITE_BITS(&GPIOB->AFR[1], GPIO_AFRH_AFSEL13_Pos, 4, 0b0000); //Set alternate function to AF0.

    //Configure pin 15 for SPI master out/slave in.
    BINARY_WRITE_BITS(&GPIOB->MODER, GPIO_MODER_MODER15_Pos, 2, 0b10); //Set mode to alternate function.
    BINARY_CLEAR_MASK(&GPIOB->OTYPER, GPIO_OTYPER_OT_15); //Set output type to push-pull.
    BINARY_WRITE_BITS(&GPIOB->OSPEEDR, GPIO_OSPEEDR_OSPEEDR15_Pos, 2, 0b01); //Set output speed to medium.
    BINARY_WRITE_BITS(&GPIOB->PUPDR, GPIO_PUPDR_PUPDR15_Pos, 2, 0b00); //Disable pull-up and pull-down.
    BINARY_WRITE_BITS(&GPIOB->AFR[1], GPIO_AFRH_AFSEL15_Pos, 4, 0b0000); //Set alternate function to AF0.

    //Configure SPI2 device.
    display_spi_handle.Instance = SPI2;
    display_spi_handle.Init.Direction = SPI_DIRECTION_1LINE;
    display_spi_handle.Init.Mode = SPI_MODE_MASTER;
    display_spi_handle.Init.DataSize = SPI_DATASIZE_8BIT;
    display_spi_handle.Init.CLKPolarity = SPI_POLARITY_LOW;
    display_spi_handle.Init.CLKPhase = SPI_PHASE_1EDGE;
    display_spi_handle.Init.NSS = SPI_NSS_SOFT;
    display_spi_handle.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_256;
    display_spi_handle.Init.FirstBit = SPI_FIRSTBIT_MSB;
    display_spi_handle.Init.CRCPolynomial = 7;
    HAL_SPI_Init(&display_spi_handle);
    __HAL_SPI_ENABLE(&display_spi_handle);

    //Reset OLED display.
    GPIOB->BRR = GPIO_BRR_BR_11; //Set SPI reset pin low.
    system_sleep(10); //Sleep for 10ms.
    GPIOB->BSRR = GPIO_BSRR_BS_11; //Set SPI reset pin high.
    system_sleep(10); //Sleep for 10ms.

    //Initialize OLED display.
    for (unsigned int i = 0; i < sizeof(DISPLAY_SPI_INITIALIZE_COMMANDS); i++) { //For each command in SPI initialization command sequence:
        display_spi_transmit_command(DISPLAY_SPI_INITIALIZE_COMMANDS[i]); //Transmit ith command.
    }

    //Clear OLED display to blank.
    for (int page = 0; page < 8; page++) { //For each page:
        display_spi_transmit_command(0xB0 + page); //Set page.
        display_spi_transmit_command(0x02); //Set column offset.
        display_spi_transmit_command(0x10); //Set column.
        for (int segment = 0; segment < 128; segment++) { //For each segment:
            display_spi_transmit_datum(0x00); //Transmit blank datum.
        }
    }
}

void display_update() {
    uint8_t buffer[17]; //Single-row ASCII character buffer.

    //Print potentiometer resistance output line.
    snprintf((char*)buffer, sizeof(buffer), "R: %8u ohms", potentiometer_get_ohms()); //Fill buffer with potentiometer resistance output.
    
    display_spi_transmit_command(0xB0); //Set page to page 1.
    display_spi_transmit_command(0x02); //Set column offset.
    display_spi_transmit_command(0x10); //Set column.
    for (int i = 0; i < 17; i++) { //For each character in buffer:
        //End page if end of character buffer has been reached.
        if (buffer[i] == '\0') {
            break;
        }

        for (int j = 0; j < 8; j++) { //For each segment:
            display_spi_transmit_datum(DISPLAY_SPI_CHARACTERS[buffer[i]][j]); //Transmit character datum.
        }
    }

    //Print frequency line.
    switch (frequency_meter_get_source()) {
    case FREQUENCY_METER_SOURCE_NONE: //Fill buffer with not applicable line if frequency meter is disabled.
        snprintf((char*)buffer, sizeof(buffer), "F:            --");
        break;
    default: //Fill buffer with frequency line if frequency meter is enabled.
        snprintf((char*)buffer, sizeof(buffer), "F: %10lu Hz", frequency_meter_get_hertz());
        break;
    }
    
    display_spi_transmit_command(0xB1); //Set page to page 2.
    display_spi_transmit_command(0x02); //Set column offset.
    display_spi_transmit_command(0x10); //Set column.
    for (int i = 0; i < 17; i++) { //For each character in buffer:
        //End page if end of character buffer has been reached.
        if (buffer[i] == '\0') {
            break;
        }

        for (int j = 0; j < 8; j++) { //For each segment:
            display_spi_transmit_datum(DISPLAY_SPI_CHARACTERS[buffer[i]][j]); //Transmit character datum.
        }
    }

    //Print frequency meter source line.
    //Fill buffer with applicable source line.
    switch (frequency_meter_get_source()) {
    case FREQUENCY_METER_SOURCE_FUNCTION_GENERATOR:
        snprintf((char*)buffer, sizeof(buffer), "S:  Fn Generator");
        break;
    case FREQUENCY_METER_SOURCE_VIBRATOR:
        snprintf((char*)buffer, sizeof(buffer), "S:      Vibrator");
        break;
    default:
        snprintf((char*)buffer, sizeof(buffer), "S:          None");
        break;
    }

    display_spi_transmit_command(0xB2); //Set page to page 3.
    display_spi_transmit_command(0x02); //Set column offset.
    display_spi_transmit_command(0x10); //Set column.
    for (int i = 0; i < 17; i++) { //For each character in buffer:
        //End page if end of character buffer has been reached.
        if (buffer[i] == '\0') {
            break;
        }

        for (int j = 0; j < 8; j++) { //For each segment:
            display_spi_transmit_datum(DISPLAY_SPI_CHARACTERS[buffer[i]][j]); //Transmit character datum.
        }
    }
}

void display_spi_transmit_byte(display_spi_byte_t byte)
{
    while (!(SPI2->SR & SPI_SR_TXE)); //Wait until SPI2 is ready for trasnmission.
    HAL_SPI_Transmit(&display_spi_handle, &byte, 1, HAL_MAX_DELAY); //Transmit byte.
    while (!(SPI2->SR & SPI_SR_TXE)); //Wait until transmission is complete.
}

void display_spi_transmit_command(display_spi_command_t command) {
    GPIOB->BSRR = GPIO_BSRR_BS_8; //Set SPI chip select pin high.
    GPIOB->BRR = GPIO_BRR_BR_9; //Set SPI data/command pin high.
    GPIOB->BRR = GPIO_BRR_BR_8; //Set SPI chip select pin low.
    display_spi_transmit_byte(command); //Transmit SPI command.
    GPIOB->BSRR = GPIO_BSRR_BS_8; //Set SPI chip select pin high.
}

void display_spi_transmit_datum(display_spi_datum_t datum) {
    GPIOB->BSRR = GPIO_BSRR_BS_8; //Set SPI chip select pin high.
    GPIOB->BSRR = GPIO_BSRR_BS_9; //Set SPI data/command pin low.
    GPIOB->BRR = GPIO_BRR_BR_8; //Set SPI chip select pin low.
    display_spi_transmit_byte(datum); //Transmit SPI datum.
    GPIOB->BSRR = GPIO_BSRR_BS_8; //Set SPI chip select pin high.
}
