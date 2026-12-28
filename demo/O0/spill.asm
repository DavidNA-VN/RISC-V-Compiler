.text
.globl main

# DEEP, frame 48 bytes
main:
  andi sp, sp, -16
  mv s0, sp
  addi sp, sp, -48
  li t0, 3
  sw t0, -4(s0)
  lw t0, -4(s0)
  lw t1, -4(s0)
  lw t2, -4(s0)
  lw t3, -4(s0)
  lw t4, -4(s0)
  lw t5, -4(s0)
  sw t0, -8(s0)
  lw t0, -4(s0)
  sw t0, -12(s0)
  lw t0, -4(s0)
  sw t0, -16(s0)
  lw t0, -4(s0)
  sw t0, -20(s0)
  lw t0, -4(s0)
  sw t0, -24(s0)
  lw t0, -4(s0)
  sw t0, -28(s0)
  lw t0, -4(s0)
  sw t0, -32(s0)
  lw t0, -4(s0)
  sw t1, -36(s0)
  lw t1, -32(s0)
  add t1, t1, t0
  lw t0, -28(s0)
  add t0, t0, t1
  lw t1, -24(s0)
  add t1, t1, t0
  lw t0, -20(s0)
  add t0, t0, t1
  lw t1, -16(s0)
  add t1, t1, t0
  lw t0, -12(s0)
  add t0, t0, t1
  add t5, t5, t0
  add t4, t4, t5
  add t3, t3, t4
  add t2, t2, t3
  lw t0, -36(s0)
  add t0, t0, t2
  lw t1, -8(s0)
  add t1, t1, t0
  mv a0, t1
  li a7, 1
  ecall
  li a7, 10
  ecall
