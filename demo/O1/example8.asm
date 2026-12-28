.text
.globl main

# EXAMPLE2, frame 4032 bytes
main:
  andi sp, sp, -16
  mv s0, sp
  li t6, -4032
  add sp, sp, t6
  jal ra, read_int
  mv s1, a0
  jal ra, read_int
  mv s2, a0
  jal ra, read_int
  mv s3, a0
  li s4, 0
L7:
  addi t1, s1, -1
  blt t1, s4, L8
  li s5, 0
L9:
  addi t1, s2, -1
  blt t1, s5, L10
  li s6, 0
L11:
  addi t1, s3, -1
  blt t1, s6, L12
  li t1, 400
  mul t0, s4, t1
  add t0, s0, t0
  li t2, 40
  mul t1, s5, t2
  add t0, t0, t1
  slli t1, s6, 2
  add t0, t0, t1
  jal ra, read_int
  li t6, -4012
  add t6, t0, t6
  sw a0, 0(t6)
  addi s6, s6, 1
  j L11
L12:
  addi s5, s5, 1
  j L9
L10:
  addi s4, s4, 1
  j L7
L8:
  li s7, 0
  li s4, 0
L13:
  addi t1, s1, -1
  blt t1, s4, L14
  li s5, 0
L15:
  addi t1, s2, -1
  blt t1, s5, L16
  li s6, 0
L17:
  addi t1, s3, -1
  blt t1, s6, L18
  li t2, 400
  mul t1, s4, t2
  add t1, s0, t1
  li t3, 40
  mul t2, s5, t3
  add t1, t1, t2
  slli t2, s6, 2
  add t1, t1, t2
  li t6, -4012
  add t6, t1, t6
  lw t1, 0(t6)
  add s7, s7, t1
  addi s6, s6, 1
  j L17
L18:
  addi s5, s5, 1
  j L15
L16:
  addi s4, s4, 1
  j L13
L14:
  mv a0, s7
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
