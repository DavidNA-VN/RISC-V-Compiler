.text
.globl main

# DIVZ, frame 0 bytes
main:
  andi sp, sp, -16
  j div_zero
  li a7, 10
  ecall
div_zero:
  la a0, div_text
  li a7, 4
  ecall
  li a7, 10
  ecall
.data
div_text: .asciz "Runtime error: Divide by zero!\n"
.text
