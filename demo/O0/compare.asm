.text
.globl main

# COMPARE, frame 16 bytes
main:
  andi sp, sp, -16
  mv s0, sp
  addi sp, sp, -16
  li t0, 2
  sw t0, -4(s0)
  li t0, 3
  sw t0, -8(s0)
  lw t0, -4(s0)
  lw t1, -8(s0)
  bne t0, t1, L7
  li a0, 0
  li a7, 1
  ecall
  j L8
L7:
  li a0, 1
  li a7, 1
  ecall
L8:
  lw t0, -4(s0)
  lw t1, -8(s0)
  beq t0, t1, L9
  li a0, 2
  li a7, 1
  ecall
L9:
  lw t0, -4(s0)
  lw t1, -8(s0)
  bge t0, t1, L10
  li a0, 3
  li a7, 1
  ecall
L10:
  lw t0, -8(s0)
  lw t1, -4(s0)
  bge t1, t0, L11
  li a0, 4
  li a7, 1
  ecall
L11:
  lw t0, -4(s0)
  lw t1, -4(s0)
  blt t1, t0, L12
  li a0, 5
  li a7, 1
  ecall
L12:
  lw t0, -4(s0)
  lw t1, -4(s0)
  blt t0, t1, L13
  li a0, 6
  li a7, 1
  ecall
L13:
L14:
  lw t0, -4(s0)
  lw t1, -8(s0)
  bge t1, t0, L15
  lw t0, -4(s0)
  addi t0, t0, -1
  sw t0, -4(s0)
  j L14
L15:
  li a7, 10
  ecall
