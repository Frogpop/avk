	.file	"asm_bench.c"
	.text
	.section .rdata,"dr"
.LC0:
	.ascii "%llu\12\0"
	.section	.text.startup,"x"
	.p2align 4
	.globl	main
	.def	main;	.scl	2;	.type	32;	.endef
	.seh_proc	main
main:
	pushq	%rbp
	.seh_pushreg	%rbp
	pushq	%rdi
	.seh_pushreg	%rdi
	pushq	%rsi
	.seh_pushreg	%rsi
	pushq	%rbx
	.seh_pushreg	%rbx
	subq	$40, %rsp
	.seh_stackalloc	40
	.seh_endprologue
	xorl	%ebx, %ebx
	movl	$1000000, %esi
	movl	%ecx, %edi
	movq	%rdx, %rbp
	call	__main
	cmpl	$1, %edi
	jg	.L23
.L2:
	xorl	%eax, %eax
	movl	$3, %edx
	.p2align 4
	.p2align 3
.L6:
/APP
 # 9 "asm_bench.c" 1
	imul %rdx, %rdx
 # 0 "" 2
 # 9 "asm_bench.c" 1
	imul %rdx, %rdx
 # 0 "" 2
 # 9 "asm_bench.c" 1
	imul %rdx, %rdx
 # 0 "" 2
 # 9 "asm_bench.c" 1
	imul %rdx, %rdx
 # 0 "" 2
 # 9 "asm_bench.c" 1
	imul %rdx, %rdx
 # 0 "" 2
 # 9 "asm_bench.c" 1
	imul %rdx, %rdx
 # 0 "" 2
 # 9 "asm_bench.c" 1
	imul %rdx, %rdx
 # 0 "" 2
 # 9 "asm_bench.c" 1
	imul %rdx, %rdx
 # 0 "" 2
 # 9 "asm_bench.c" 1
	imul %rdx, %rdx
 # 0 "" 2
 # 9 "asm_bench.c" 1
	imul %rdx, %rdx
 # 0 "" 2
 # 9 "asm_bench.c" 1
	imul %rdx, %rdx
 # 0 "" 2
 # 9 "asm_bench.c" 1
	imul %rdx, %rdx
 # 0 "" 2
 # 9 "asm_bench.c" 1
	imul %rdx, %rdx
 # 0 "" 2
 # 9 "asm_bench.c" 1
	imul %rdx, %rdx
 # 0 "" 2
 # 9 "asm_bench.c" 1
	imul %rdx, %rdx
 # 0 "" 2
 # 9 "asm_bench.c" 1
	imul %rdx, %rdx
 # 0 "" 2
/NO_APP
	addl	$1, %eax
	cmpl	%esi, %eax
	jl	.L6
	subl	$1, %ebx
	je	.L8
.L10:
	xorl	%ebp, %ebp
	movl	$8, %r11d
	movl	$7, %ebx
	movl	$6, %edi
	movl	$5, %ecx
	movl	$4, %r8d
	movl	$1, %eax
	movl	$3, %r9d
	movl	$2, %r10d
	.p2align 4
	.p2align 3
.L11:
/APP
 # 18 "asm_bench.c" 1
	imul %rax, %rax
 # 0 "" 2
 # 19 "asm_bench.c" 1
	imul %r10, %r10
 # 0 "" 2
 # 20 "asm_bench.c" 1
	imul %r9, %r9
 # 0 "" 2
 # 21 "asm_bench.c" 1
	imul %r8, %r8
 # 0 "" 2
 # 22 "asm_bench.c" 1
	imul %rcx, %rcx
 # 0 "" 2
 # 23 "asm_bench.c" 1
	imul %rdi, %rdi
 # 0 "" 2
 # 24 "asm_bench.c" 1
	imul %rbx, %rbx
 # 0 "" 2
 # 25 "asm_bench.c" 1
	imul %r11, %r11
 # 0 "" 2
 # 26 "asm_bench.c" 1
	imul %rax, %rax
 # 0 "" 2
 # 27 "asm_bench.c" 1
	imul %r10, %r10
 # 0 "" 2
 # 28 "asm_bench.c" 1
	imul %r9, %r9
 # 0 "" 2
 # 29 "asm_bench.c" 1
	imul %r8, %r8
 # 0 "" 2
 # 30 "asm_bench.c" 1
	imul %rcx, %rcx
 # 0 "" 2
 # 31 "asm_bench.c" 1
	imul %rdi, %rdi
 # 0 "" 2
 # 32 "asm_bench.c" 1
	imul %rbx, %rbx
 # 0 "" 2
 # 33 "asm_bench.c" 1
	imul %r11, %r11
 # 0 "" 2
/NO_APP
	addl	$1, %ebp
	cmpl	%ebp, %esi
	jne	.L11
.L9:
	xorq	%rdx, %rax
	xorq	%r10, %rax
	xorq	%r9, %rax
	xorq	%r8, %rax
	xorq	%rcx, %rax
	xorq	%rdi, %rax
	xorq	%rbx, %rax
	xorq	%r11, %rax
	movq	%rax, %rdx
.L8:
	leaq	.LC0(%rip), %rcx
	call	printf
	xorl	%eax, %eax
	addq	$40, %rsp
	popq	%rbx
	popq	%rsi
	popq	%rdi
	popq	%rbp
	ret
.L23:
	movq	8(%rbp), %rcx
	call	atol
	movl	%eax, %esi
	cmpl	$2, %edi
	jne	.L24
	testl	%eax, %eax
	jg	.L2
.L12:
	movl	$3, %edx
.L15:
	movl	$8, %r11d
	movl	$7, %ebx
	movl	$6, %edi
	movl	$5, %ecx
	movl	$4, %r8d
	movl	$3, %r9d
	movl	$2, %r10d
	movl	$1, %eax
	jmp	.L9
.L24:
	movq	16(%rbp), %rcx
	call	atoi
	movl	%eax, %ebx
	cmpl	$2, %eax
	jne	.L25
	xorl	%edx, %edx
	testl	%esi, %esi
	jg	.L10
	jmp	.L15
.L25:
	testl	%esi, %esi
	jg	.L2
	subl	$1, %ebx
	movl	$3, %edx
	je	.L8
	jmp	.L12
	.seh_endproc
	.def	__main;	.scl	2;	.type	32;	.endef
	.ident	"GCC: (Rev4, Built by MSYS2 project) 16.2.0"
	.def	printf;	.scl	2;	.type	32;	.endef
	.def	atol;	.scl	2;	.type	32;	.endef
	.def	atoi;	.scl	2;	.type	32;	.endef
