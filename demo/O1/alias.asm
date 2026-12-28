.text
.globl main

# ALIAS, frame 16 bytes
main:
  andi sp, sp, -16
  mv s0, sp
  addi sp, sp, -16
  li t0, 7
  sw t0, -4(s0)
  addi t0, s0, -4
  lw t1, 0(t0)
  addi t1, t1, 1
  sw t1, 0(t0)
  lw t1, 0(t0)
  lw t2, 0(t0)
  add t1, t1, t2
  sw t1, 0(t0)
  lw a0, -4(s0)
  li a7, 1
  ecall
  li a7, 10
  ecall
