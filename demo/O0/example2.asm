.text
.globl main
  j main

# F, frame 32 bytes
L7:
  mv t0, s0
  mv s0, sp
  addi sp, sp, -32
  sw ra, -4(s0)
  sw t0, -8(s0)
  sw a0, -12(s0)
  sw zero, -16(s0)
  sw a1, -20(s0)
  lw t0, -20(s0)
  bne t0, zero, L8
  li t0, 1
  sw t0, -16(s0)
  j L9
L8:
  lw t0, -20(s0)
  lw t1, -20(s0)
  addi t1, t1, -1
  mv a1, t1
  sw t0, -24(s0)
  lw t0, -12(s0)
  mv a0, t0
  jal ra, L7
  mv t0, a0
  lw t1, -24(s0)
  mul t1, t1, t0
  sw t1, -16(s0)
L9:
  lw a0, -16(s0)
  lw ra, -4(s0)
  mv sp, s0
  lw s0, -8(s0)
  ret

# EXAMPLE2, frame 16 bytes
main:
  andi sp, sp, -16
  mv s0, sp
  addi sp, sp, -16
  li t0, 1
  sw t0, -4(s0)
L10:
  lw t0, -4(s0)
  li t1, 7
  blt t1, t0, L11
  li a0, 10
  li a7, 11
  ecall
  lw t0, -4(s0)
  mv a1, t0
  mv a0, s0
  jal ra, L7
  mv t0, a0
  mv a0, t0
  li a7, 1
  ecall
  lw t0, -4(s0)
  addi t0, t0, 1
  sw t0, -4(s0)
  j L10
L11:
  li a7, 10
  ecall
