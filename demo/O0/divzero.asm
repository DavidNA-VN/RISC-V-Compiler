.text
.globl main

# DIVZ, frame 16 bytes
main:
  andi sp, sp, -16
  mv s0, sp
  addi sp, sp, -16
  sw zero, -4(s0)
  lw t0, -4(s0)
  li t1, 4
  beq t0, zero, div_zero
  div t1, t1, t0
  mv a0, t1
  li a7, 1
  ecall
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
