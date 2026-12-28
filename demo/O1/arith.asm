.text
.globl main

# MATH, frame 0 bytes
main:
  andi sp, sp, -16
  mv s0, sp
  jal ra, read_int
  mv s1, a0
  jal ra, read_int
  mv s2, a0
  addi t0, s1, 5
  addi t1, a0, -2
  mul t0, t0, t1
  li t1, 3
  div a0, t0, t1
  li a7, 1
  ecall
  li a0, 10
  li a7, 11
  ecall
  slli t0, s1, 3
  sub t0, t0, s2
  li t1, 3000
  add a0, t0, t1
  li a7, 1
  ecall
  li a0, 10
  li a7, 11
  ecall
  add t0, s1, s2
  neg a0, t0
  li a7, 1
  ecall
  li a7, 10
  ecall
.data
.align 2
look: .word -1
input_byte: .space 1
.text
read_char:
  la a1, look
  lw a0, 0(a1)
  blt a0, zero, fresh
  li a2, -1
  sw a2, 0(a1)
  ret
fresh:
  li a0, 0
  la a1, input_byte
  li a2, 1
  li a7, 63
  ecall
  bge zero, a0, eof_char
  lbu a0, 0(a1)
  ret
eof_char:
  li a0, -1
  ret
read_int:
  mv a6, ra
  li a3, 0
  li a4, 1
skip_space:
  jal ra, read_char
  li a5, 32
  beq a0, a5, skip_space
  addi a5, a0, -9
  sltiu a5, a5, 5
  bne a5, zero, skip_space
  li a5, 43
  beq a0, a5, after_sign
  li a5, 45
  bne a0, a5, digits
  li a4, -1
after_sign:
  jal ra, read_char
digits:
  addi a1, a0, -48
  li a5, 10
  bgeu a1, a5, int_done
  mul a3, a3, a5
  add a3, a3, a1
  jal ra, read_char
  j digits
int_done:
  la a1, look
  sw a0, 0(a1)
  mul a0, a3, a4
  jr a6
