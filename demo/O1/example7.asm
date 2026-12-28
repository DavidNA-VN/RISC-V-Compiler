.text
.globl main

# EXAMPLE2, frame 0 bytes
main:
  andi sp, sp, -16
  li s1, 1
L7:
  li t1, 7
  blt t1, s1, L8
  li a0, 10
  li a7, 11
  ecall
  mv a0, s1
  li a7, 1
  ecall
  addi s1, s1, 1
  j L7
L8:
  li a7, 10
  ecall
