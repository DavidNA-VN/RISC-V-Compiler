.text
.globl main

# EXAMPLE2, frame 16 bytes
main:
  andi sp, sp, -16
  mv s0, sp
  addi sp, sp, -16
  li s1, 1
L10:
  li t1, 7
  blt t1, s1, L11
  li a0, 10
  li a7, 11
  ecall
  mv a1, s1
  mv a0, s0
  jal ra, L7
  li a7, 1
  ecall
  addi s1, s1, 1
  j L10
L11:
  li a7, 10
  ecall

# F, frame 32 bytes
L7:
  mv t0, s0
  mv s0, sp
  addi sp, sp, -32
  sw ra, -4(s0)
  sw t0, -8(s0)
  sw a0, -12(s0)
  sw zero, -16(s0)
  mv t2, a1
  bne a1, zero, L8
  li t0, 1
  sw t0, -16(s0)
  j L9
L8:
  addi a1, t2, -1
  sw t2, -24(s0)
  lw a0, -12(s0)
  jal ra, L7
  lw t1, -24(s0)
  mul t1, t1, a0
  sw t1, -16(s0)
L9:
  lw a0, -16(s0)
  lw ra, -4(s0)
  mv sp, s0
  lw s0, -8(s0)
  ret
