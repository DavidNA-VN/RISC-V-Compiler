.text
.globl main
  j main

# SWAP, frame 32 bytes
L7:
  mv t0, s0
  mv s0, sp
  addi sp, sp, -32
  sw ra, -4(s0)
  sw t0, -8(s0)
  sw a0, -12(s0)
  sw a1, -16(s0)
  sw a2, -20(s0)
  lw t0, -16(s0)
  lw t0, 0(t0)
  sw t0, -24(s0)
  lw t0, -16(s0)
  lw t1, -20(s0)
  lw t1, 0(t1)
  sw t1, 0(t0)
  lw t0, -20(s0)
  lw t1, -24(s0)
  sw t1, 0(t0)
  lw ra, -4(s0)
  mv sp, s0
  lw s0, -8(s0)
  ret

# TESTSWAP, frame 16 bytes
main:
  andi sp, sp, -16
  mv s0, sp
  addi sp, sp, -16
  li t0, 10
  sw t0, -4(s0)
  li t0, 20
  sw t0, -8(s0)
  addi t0, s0, -4
  addi t1, s0, -8
  mv a1, t0
  mv a2, t1
  mv a0, s0
  jal ra, L7
  lw t0, -4(s0)
  mv a0, t0
  li a7, 1
  ecall
  li a0, 10
  li a7, 11
  ecall
  lw t0, -8(s0)
  mv a0, t0
  li a7, 1
  ecall
  li a0, 10
  li a7, 11
  ecall
  li a7, 10
  ecall
