.text
.globl main

# ARRAYREF, frame 32 bytes
main:
  andi sp, sp, -16
  mv s0, sp
  addi sp, sp, -32
  addi t0, s0, 8
  li t1, 8
  sw t1, -16(t0)
  mv t0, t0
  addi a1, t0, -16
  mv a0, s0
  jal ra, L8
  lw a0, -8(s0)
  li a7, 1
  ecall
  li a7, 10
  ecall

# MORE, frame 16 bytes
L8:
  mv t0, s0
  mv s0, sp
  addi sp, sp, -16
  sw t0, -8(s0)
  sw a1, -16(s0)
  lw a1, -16(s0)
  lw t1, 0(a1)
  addi t1, t1, 7
  sw t1, 0(a1)
  mv sp, s0
  lw s0, -8(s0)
  ret
