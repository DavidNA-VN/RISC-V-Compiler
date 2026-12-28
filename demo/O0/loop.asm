.text
.globl main

# LOOP, frame 32 bytes
main:
  andi sp, sp, -16
  mv s0, sp
  addi sp, sp, -32
  sw zero, -20(s0)
  li t0, 6
  sw t0, -24(s0)
  lw t0, -20(s0)
  slli t0, t0, 2
  add t0, s0, t0
  sw t0, -28(s0)
  lw t0, -28(s0)
  li t1, 1
  sw t1, -16(t0)
L7:
  lw t0, -28(s0)
  lw t0, -16(t0)
  lw t1, -24(s0)
  blt t1, t0, L8
  lw t0, -16(s0)
  mv a0, t0
  li a7, 1
  ecall
  li t0, 1
  sw t0, -20(s0)
  lw t0, -24(s0)
  addi t0, t0, -1
  sw t0, -24(s0)
  lw t0, -28(s0)
  lw t0, -16(t0)
  addi t0, t0, 1
  lw t1, -28(s0)
  sw t0, -16(t1)
  j L7
L8:
  li a0, 10
  li a7, 11
  ecall
  lw t0, -16(s0)
  mv a0, t0
  li a7, 1
  ecall
  li a7, 10
  ecall
