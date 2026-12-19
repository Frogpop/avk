# Ассемблер и размещение кода

Фрагменты GCC: `-O2 -fno-tree-vectorize -S algorithms.c`.

| Функция | jcc / cmov / setcc | Косвенный переход |
|---|---|---|
| sum_if | je, jge, jne | нет |
| sum_ternary | cmovl, je, jne | нет |
| sum_mul | cmovge, je, jne | нет |
| sum_all | je, jne | нет |
| abs_if | jl | нет |
| abs_ternary | cmovl | нет |
| abs_mask | — | нет |
| relu_if | cmovns | нет |
| relu_ternary | cmovns | нет |
| relu_mask | cmovns | нет |
| max_if | cmovge | нет |
| max_ternary | cmovge | нет |
| max_mask | cmovge | нет |
| add_if | je, jle | нет |
| add_goto | je, jle | нет |
| add_safe | cmovs, je | нет |
| ascii_cmp | setbe | нет |
| ascii_table | — | нет |
| inc_if | je | нет |
| inc_math | — | нет |
| zero_if | jne | нет |
| zero_math | cmove | нет |
| orders_if | je, jne | нет |
| orders_split | je, jne | нет |
| lower_if | jb, jl | нет |
| lower_mask | cmovge, cmovl, je, jne | нет |
| lower_prefetch | cmovge, cmovl, cmovne, je, jne, setg | нет |
| lower_eytzinger | cmovge, jb, je, jnb, setl | нет |
| dispatch_switch | ja | да |
| dispatch_ptr | — | да |
| dispatch_direct | — | нет |
| rare_error | — | нет |

## sum_if

```asm
sum_if:
	.seh_endprologue
	testq	%rdx, %rdx
	je	.L19
	leaq	(%rcx,%rdx,4), %r9
	xorl	%edx, %edx
	.p2align 5
	.p2align 4
	.p2align 3
.L18:
	movslq	(%rcx), %rax
	cmpl	%r8d, %eax
	jge	.L17
	addq	%rax, %rdx
.L17:
	addq	$4, %rcx
	cmpq	%r9, %rcx
	jne	.L18
	movq	%rdx, %rax
	ret
	.p2align 4,,10
	.p2align 3
.L19:
	xorl	%edx, %edx
	movq	%rdx, %rax
	ret
```

## sum_ternary

```asm
sum_ternary:
	.seh_endprologue
	testq	%rdx, %rdx
	je	.L25
	leaq	(%rcx,%rdx,4), %r10
	xorl	%edx, %edx
	.p2align 5
	.p2align 4
	.p2align 3
.L24:
	movslq	(%rcx), %rax
	movq	%rax, %r9
	addq	%rdx, %rax
	cmpl	%r8d, %r9d
	cmovl	%rax, %rdx
	addq	$4, %rcx
	cmpq	%r10, %rcx
	jne	.L24
	movq	%rdx, %rax
	ret
	.p2align 4,,10
	.p2align 3
.L25:
	xorl	%edx, %edx
	movq	%rdx, %rax
	ret
```

## sum_mul

```asm
sum_mul:
	.seh_endprologue
	testq	%rdx, %rdx
	je	.L30
	leaq	(%rcx,%rdx,4), %r10
	xorl	%r9d, %r9d
	xorl	%edx, %edx
	.p2align 5
	.p2align 4
	.p2align 3
.L29:
	movslq	(%rcx), %rax
	cmpl	%r8d, %eax
	cmovge	%r9, %rax
	addq	$4, %rcx
	addq	%rax, %rdx
	cmpq	%rcx, %r10
	jne	.L29
	movq	%rdx, %rax
	ret
	.p2align 4,,10
	.p2align 3
.L30:
	xorl	%edx, %edx
	movq	%rdx, %rax
	ret
```

## sum_all

```asm
sum_all:
	.seh_endprologue
	testq	%rdx, %rdx
	je	.L35
	leaq	(%rcx,%rdx,4), %r8
	xorl	%eax, %eax
	.p2align 4
	.p2align 4
	.p2align 3
.L34:
	movslq	(%rcx), %rdx
	addq	$4, %rcx
	addq	%rdx, %rax
	cmpq	%r8, %rcx
	jne	.L34
	ret
	.p2align 4,,10
	.p2align 3
.L35:
	xorl	%eax, %eax
	ret
```

## abs_if

```asm
abs_if:
	.seh_endprologue
	cmpl	%edx, %ecx
	jl	.L40
	movl	%ecx, %eax
	subl	%edx, %eax
	ret
	.p2align 4,,10
	.p2align 3
.L40:
	movl	%edx, %eax
	subl	%ecx, %eax
	ret
```

## abs_ternary

```asm
abs_ternary:
	.seh_endprologue
	movl	%edx, %r8d
	movl	%ecx, %eax
	subl	%ecx, %r8d
	subl	%edx, %eax
	cmpl	%edx, %ecx
	cmovl	%r8d, %eax
	ret
```

## abs_mask

```asm
abs_mask:
	.seh_endprologue
	subl	%edx, %ecx
	movl	%ecx, %eax
	movl	%ecx, %edx
	sarl	$31, %eax
	shrl	$31, %edx
	xorl	%ecx, %eax
	addl	%edx, %eax
	ret
```

## relu_if

```asm
relu_if:
	.seh_endprologue
	xorl	%eax, %eax
	testl	%ecx, %ecx
	cmovns	%ecx, %eax
	ret
```

## relu_ternary

```asm
relu_ternary:
	.seh_endprologue
	xorl	%eax, %eax
	testl	%ecx, %ecx
	cmovns	%ecx, %eax
	ret
```

## relu_mask

```asm
relu_mask:
	.seh_endprologue
	xorl	%eax, %eax
	testl	%ecx, %ecx
	cmovns	%ecx, %eax
	ret
```

## max_if

```asm
max_if:
	.seh_endprologue
	cmpl	%edx, %ecx
	movl	%edx, %eax
	cmovge	%ecx, %eax
	ret
```

## max_ternary

```asm
max_ternary:
	.seh_endprologue
	cmpl	%ecx, %edx
	movl	%ecx, %eax
	cmovge	%edx, %eax
	ret
```

## max_mask

```asm
max_mask:
	.seh_endprologue
	cmpl	%ecx, %edx
	movl	%ecx, %eax
	cmovge	%edx, %eax
	ret
```

## add_if

```asm
add_if:
	.seh_endprologue
	testq	%rcx, %rcx
	je	.L51
	testl	%edx, %edx
	jle	.L51
	addl	%edx, (%rcx)
.L51:
	ret
```

## add_goto

```asm
add_goto:
	.seh_endprologue
	testl	%edx, %edx
	jle	.L59
	testq	%rcx, %rcx
	je	.L59
	addl	%edx, (%rcx)
.L60:
.L59:
	ret
```

## add_safe

```asm
add_safe:
	subq	$24, %rsp
	.seh_stackalloc	24
	.seh_endprologue
	testq	%rcx, %rcx
	je	.L63
	movl	(%rcx), %eax
.L62:
	xorl	%r8d, %r8d
	testl	%edx, %edx
	cmovs	%r8d, %edx
	addl	%eax, %edx
	movl	%edx, (%rcx)
	addq	$24, %rsp
	ret
	.p2align 4,,10
	.p2align 3
.L63:
	xorl	%eax, %eax
	leaq	12(%rsp), %rcx
	jmp	.L62
```

## ascii_cmp

```asm
ascii_cmp:
	.seh_endprologue
	xorl	%eax, %eax
	movzbl	%cl, %ecx
	subl	$97, %ecx
	cmpl	$25, %ecx
	setbe	%al
	ret
```

## ascii_table

```asm
ascii_table:
	.seh_endprologue
	leaq	lowercase_table(%rip), %rax
	movzbl	%cl, %ecx
	movzbl	(%rax,%rcx), %eax
	ret
```

## inc_if

```asm
inc_if:
	.seh_endprologue
	movl	%ecx, %eax
	testl	%edx, %edx
	je	.L67
	addl	$1, %eax
.L67:
	ret
```

## inc_math

```asm
inc_math:
	.seh_endprologue
	cmpl	$1, %edx
	movl	%ecx, %eax
	sbbl	$-1, %eax
	ret
```

## zero_if

```asm
zero_if:
	.seh_endprologue
	testl	%edx, %edx
	jne	.L74
	movl	%ecx, %eax
	ret
	.p2align 4,,10
	.p2align 3
.L74:
	xorl	%eax, %eax
	ret
```

## zero_math

```asm
zero_math:
	.seh_endprologue
	xorl	%eax, %eax
	testl	%edx, %edx
	cmove	%ecx, %eax
	ret
```

## orders_if

```asm
orders_if:
	.seh_endprologue
	testq	%rdx, %rdx
	je	.L81
	leaq	(%rcx,%rdx,8), %r9
	xorl	%r8d, %r8d
	jmp	.L80
	.p2align 5
	.p2align 4,,10
	.p2align 3
.L83:
	leal	(%rdx,%rdx,2), %eax
	addq	$8, %rcx
	cltq
	addq	%rax, %r8
	cmpq	%r9, %rcx
	je	.L76
.L80:
	movl	4(%rcx), %eax
	movl	(%rcx), %edx
	testl	%eax, %eax
	jne	.L83
	leal	0(,%rdx,8), %eax
	addq	$8, %rcx
	subl	%edx, %eax
	cltq
	addq	%rax, %r8
	cmpq	%r9, %rcx
	jne	.L80
.L76:
	movq	%r8, %rax
	ret
	.p2align 4,,10
	.p2align 3
.L81:
	xorl	%r8d, %r8d
	movq	%r8, %rax
	ret
```

## orders_split

```asm
orders_split:
	.seh_endprologue
	testq	%rdx, %rdx
	je	.L92
	leaq	(%rcx,%rdx,8), %r11
	xorl	%r10d, %r10d
	xorl	%eax, %eax
	jmp	.L88
	.p2align 5
	.p2align 4,,10
	.p2align 3
.L103:
	addq	$8, %rcx
	movl	%edx, (%r8,%rax,4)
	addq	$1, %rax
	cmpq	%r11, %rcx
	je	.L102
.L88:
	movl	(%rcx), %edx
	cmpl	$0, 4(%rcx)
	jne	.L103
	addq	$8, %rcx
	movl	%edx, (%r9,%r10,4)
	addq	$1, %r10
	cmpq	%r11, %rcx
	jne	.L88
.L102:
	testq	%rax, %rax
	je	.L89
	leaq	(%r8,%rax,4), %rcx
	xorl	%eax, %eax
	.p2align 5
	.p2align 4
	.p2align 3
.L90:
	movl	(%r8), %edx
	addq	$4, %r8
	leal	(%rdx,%rdx,2), %edx
	movslq	%edx, %rdx
	addq	%rdx, %rax
	cmpq	%r8, %rcx
	jne	.L90
.L89:
	testq	%r10, %r10
	je	.L84
	leaq	(%r9,%r10,4), %r8
	.p2align 5
	.p2align 4
	.p2align 3
.L91:
	movl	(%r9), %ecx
	addq	$4, %r9
	leal	0(,%rcx,8), %edx
	subl	%ecx, %edx
	movslq	%edx, %rdx
	addq	%rdx, %rax
	cmpq	%r9, %r8
	jne	.L91
.L84:
	ret
	.p2align 4,,10
	.p2align 3
.L92:
	xorl	%eax, %eax
	ret
```

## lower_if

```asm
lower_if:
	.seh_endprologue
	xorl	%r9d, %r9d
	jmp	.L106
	.p2align 5
	.p2align 4,,10
	.p2align 3
.L107:
	movq	%rdx, %rax
	subq	%r9, %rax
	shrq	%rax
	addq	%r9, %rax
	cmpl	%r8d, (%rcx,%rax,4)
	jl	.L109
	movq	%rax, %rdx
.L106:
	cmpq	%rdx, %r9
	jb	.L107
	movq	%r9, %rax
	ret
	.p2align 4,,10
	.p2align 3
.L109:
	leaq	1(%rax), %r9
	jmp	.L106
```

## lower_mask

```asm
lower_mask:
	.seh_endprologue
	xorl	%r10d, %r10d
	testq	%rdx, %rdx
	je	.L110
	.p2align 6
	.p2align 4
	.p2align 3
.L112:
	movq	%rdx, %r9
	shrq	%r9
	leaq	(%r9,%r10), %rax
	movl	(%rcx,%rax,4), %r11d
	addq	$1, %rax
	cmpl	%r8d, %r11d
	cmovl	%rax, %r10
	subq	$1, %rdx
	subq	%r9, %rdx
	cmpl	%r8d, %r11d
	cmovge	%r9, %rdx
	testq	%rdx, %rdx
	jne	.L112
.L110:
	movq	%r10, %rax
	ret
```

## lower_prefetch

```asm
lower_prefetch:
	pushq	%rbx
	.seh_pushreg	%rbx
	.seh_endprologue
	xorl	%eax, %eax
	movq	%rcx, %r9
	movl	%r8d, %ebx
	testq	%rdx, %rdx
	je	.L115
	.p2align 4
	.p2align 3
.L120:
	movq	%rdx, %rcx
	shrq	%rcx
	jne	.L117
	cmpl	(%r9,%rax,4), %ebx
	leaq	1(%rax), %rdx
	setg	%cl
	testb	%cl, %cl
	cmovne	%rdx, %rax
.L115:
	popq	%rbx
	ret
	.p2align 4,,10
	.p2align 3
.L117:
	movq	%rdx, %r10
	leaq	(%rcx,%rax), %r8
	subq	$1, %rdx
	shrq	$2, %r10
	leaq	1(%r8), %r11
	addq	%rax, %r10
	prefetcht2	(%r9,%r10,4)
	subq	%rcx, %rdx
	je	.L118
	movq	%rdx, %r10
	shrq	%r10
	addq	%r11, %r10
	cmpl	%ebx, (%r9,%r8,4)
	cmovl	%r11, %rax
	cmovge	%rcx, %rdx
	prefetcht2	(%r9,%r10,4)
	jmp	.L120
.L118:
	cmpl	%ebx, (%r9,%r8,4)
	cmovge	%rcx, %rdx
	cmovl	%r11, %rax
	testq	%rdx, %rdx
	jne	.L120
	popq	%rbx
	ret
```

## lower_eytzinger

```asm
lower_eytzinger:
	.seh_endprologue
	testq	%rdx, %rdx
	je	.L137
	movq	%rdx, %r11
	xorl	%r10d, %r10d
	movl	$1, %eax
	shrq	$4, %r11
	.p2align 6
	.p2align 4
	.p2align 3
.L136:
	cmpq	%rax, %r11
	jb	.L135
	movq	%rax, %r9
	salq	$6, %r9
	prefetcht2	(%rcx,%r9)
.L135:
	movl	(%rcx,%rax,4), %r9d
	cmpl	%r8d, %r9d
	setl	%r9b
	cmovge	%rax, %r10
	movzbl	%r9b, %r9d
	leaq	(%r9,%rax,2), %rax
	cmpq	%rax, %rdx
	jnb	.L136
	leaq	1(%r10,%rdx), %rax
	movslq	(%rcx,%rax,4), %rax
	ret
	.p2align 4,,10
	.p2align 3
.L137:
	xorl	%r10d, %r10d
	leaq	1(%r10,%rdx), %rax
	movslq	(%rcx,%rax,4), %rax
	ret
```

## dispatch_switch

```asm
dispatch_switch:
	.seh_endprologue
	movl	%ecx, %r8d
	cmpl	$7, %edx
	ja	.L141
	leaq	.L143(%rip), %rcx
	movl	%edx, %edx
	movslq	(%rcx,%rdx,4), %rax
	addq	%rcx, %rax
	movl	%r8d, %ecx
	jmp	*%rax
	.section .rdata,"dr"
	.align 4
.L143:
	.long	.L150-.L143
	.long	.L149-.L143
	.long	.L148-.L143
	.long	.L147-.L143
	.long	.L146-.L143
	.long	.L145-.L143
	.long	.L144-.L143
	.long	.L142-.L143
	.text
	.p2align 4,,10
	.p2align 3
.L144:
	jmp	h6
	.p2align 4,,10
	.p2align 3
.L142:
	jmp	h7
	.p2align 4,,10
	.p2align 3
.L150:
	jmp	h0
	.p2align 4,,10
	.p2align 3
.L149:
	jmp	h1
	.p2align 4,,10
	.p2align 3
.L148:
	jmp	h2
	.p2align 4,,10
	.p2align 3
.L147:
	jmp	h3
	.p2align 4,,10
	.p2align 3
.L146:
	jmp	h4
	.p2align 4,,10
	.p2align 3
.L145:
	jmp	h5
	nop
```

## dispatch_ptr

```asm
dispatch_ptr:
	.seh_endprologue
	leaq	handlers(%rip), %rax
	movslq	%edx, %rdx
	rex.W jmp	*(%rax,%rdx,8)
```

## dispatch_direct

```asm
dispatch_direct:
	.seh_endprologue
	jmp	h0
```

## rare_error

```asm
rare_error:
	.seh_endprologue
	movl	%ecx, %eax
	negl	%eax
	ret
```

## Секция холодной функции

```asm
	.p2align 4,,10
	.p2align 3
.L137:
	xorl	%r10d, %r10d
	leaq	1(%r10,%rdx), %rax
	movslq	(%rcx,%rax,4), %rax
	ret
	.seh_endproc
	.section	.text.unlikely,"x"
	.globl	rare_error
	.def	rare_error;	.scl	2;	.type	32;	.endef
	.seh_proc	rare_error
rare_error:
```

# Размещение и PGO

## Сборка baseline

| Функция | Адрес | cmov | jcc |
|---|---|---|---|
| sum_ternary | 0000000140003230 | 1 | 2 |
| lower_mask | 00000001400035b0 | 2 | 2 |
| dispatch_switch | 0000000140003790 | 0 | 1 |
| dispatch_ptr | 0000000140003800 | 0 | 0 |
| dispatch_direct | 0000000140003810 | 0 | 0 |
| rare_error | 0000000140012830 | 0 | 0 |
| dispatch_switch.cold | 0000000140012835 | 0 | 0 |

### sum_ternary

```asm
0000000140003230 <sum_ternary>:
   140003230:	48 85 d2             	test   %rdx,%rdx
   140003233:	74 2b                	je     140003260 <sum_ternary+0x30>
   140003235:	4c 8d 14 91          	lea    (%rcx,%rdx,4),%r10
   140003239:	31 d2                	xor    %edx,%edx
   14000323b:	0f 1f 44 00 00       	nopl   0x0(%rax,%rax,1)
   140003240:	48 63 01             	movslq (%rcx),%rax
   140003243:	49 89 c1             	mov    %rax,%r9
   140003246:	48 01 d0             	add    %rdx,%rax
   140003249:	45 39 c1             	cmp    %r8d,%r9d
   14000324c:	48 0f 4c d0          	cmovl  %rax,%rdx
   140003250:	48 83 c1 04          	add    $0x4,%rcx
   140003254:	4c 39 d1             	cmp    %r10,%rcx
   140003257:	75 e7                	jne    140003240 <sum_ternary+0x10>
   140003259:	48 89 d0             	mov    %rdx,%rax
   14000325c:	c3                   	ret
   14000325d:	0f 1f 00             	nopl   (%rax)
   140003260:	31 d2                	xor    %edx,%edx
   140003262:	48 89 d0             	mov    %rdx,%rax
   140003265:	c3                   	ret
   140003266:	66 2e 0f 1f 84 00 00 	cs nopw 0x0(%rax,%rax,1)
   14000326d:	00 00 00 

```

### lower_mask

```asm
00000001400035b0 <lower_mask>:
   1400035b0:	45 31 d2             	xor    %r10d,%r10d
   1400035b3:	48 85 d2             	test   %rdx,%rdx
   1400035b6:	74 34                	je     1400035ec <lower_mask+0x3c>
   1400035b8:	0f 1f 84 00 00 00 00 	nopl   0x0(%rax,%rax,1)
   1400035bf:	00 
   1400035c0:	49 89 d1             	mov    %rdx,%r9
   1400035c3:	49 d1 e9             	shr    $1,%r9
   1400035c6:	4b 8d 04 11          	lea    (%r9,%r10,1),%rax
   1400035ca:	44 8b 1c 81          	mov    (%rcx,%rax,4),%r11d
   1400035ce:	48 83 c0 01          	add    $0x1,%rax
   1400035d2:	45 39 c3             	cmp    %r8d,%r11d
   1400035d5:	4c 0f 4c d0          	cmovl  %rax,%r10
   1400035d9:	48 83 ea 01          	sub    $0x1,%rdx
   1400035dd:	4c 29 ca             	sub    %r9,%rdx
   1400035e0:	45 39 c3             	cmp    %r8d,%r11d
   1400035e3:	49 0f 4d d1          	cmovge %r9,%rdx
   1400035e7:	48 85 d2             	test   %rdx,%rdx
   1400035ea:	75 d4                	jne    1400035c0 <lower_mask+0x10>
   1400035ec:	4c 89 d0             	mov    %r10,%rax
   1400035ef:	c3                   	ret

```

### dispatch_switch

```asm
0000000140003790 <dispatch_switch>:
   140003790:	41 89 c8             	mov    %ecx,%r8d
   140003793:	83 fa 07             	cmp    $0x7,%edx
   140003796:	0f 87 99 f0 00 00    	ja     140012835 <dispatch_switch.cold>
   14000379c:	48 8d 0d 5d 2d 01 00 	lea    0x12d5d(%rip),%rcx        # 140016500 <.rdata>
   1400037a3:	89 d2                	mov    %edx,%edx
   1400037a5:	48 63 04 91          	movslq (%rcx,%rdx,4),%rax
   1400037a9:	48 01 c8             	add    %rcx,%rax
   1400037ac:	44 89 c1             	mov    %r8d,%ecx
   1400037af:	ff e0                	jmp    *%rax
   1400037b1:	0f 1f 80 00 00 00 00 	nopl   0x0(%rax)
   1400037b8:	e9 13 fa ff ff       	jmp    1400031d0 <h6>
   1400037bd:	0f 1f 00             	nopl   (%rax)
   1400037c0:	e9 1b fa ff ff       	jmp    1400031e0 <h7>
   1400037c5:	0f 1f 00             	nopl   (%rax)
   1400037c8:	e9 a3 f9 ff ff       	jmp    140003170 <h0>
   1400037cd:	0f 1f 00             	nopl   (%rax)
   1400037d0:	e9 ab f9 ff ff       	jmp    140003180 <h1>
   1400037d5:	0f 1f 00             	nopl   (%rax)
   1400037d8:	e9 b3 f9 ff ff       	jmp    140003190 <h2>
   1400037dd:	0f 1f 00             	nopl   (%rax)
   1400037e0:	e9 bb f9 ff ff       	jmp    1400031a0 <h3>
   1400037e5:	0f 1f 00             	nopl   (%rax)
   1400037e8:	e9 c3 f9 ff ff       	jmp    1400031b0 <h4>
   1400037ed:	0f 1f 00             	nopl   (%rax)
   1400037f0:	e9 cb f9 ff ff       	jmp    1400031c0 <h5>
   1400037f5:	90                   	nop
   1400037f6:	66 2e 0f 1f 84 00 00 	cs nopw 0x0(%rax,%rax,1)
   1400037fd:	00 00 00 

```

### dispatch_ptr

```asm
0000000140003800 <dispatch_ptr>:
   140003800:	48 8d 05 19 2d 01 00 	lea    0x12d19(%rip),%rax        # 140016520 <handlers>
   140003807:	48 63 d2             	movslq %edx,%rdx
   14000380a:	48 ff 24 d0          	rex.W jmp *(%rax,%rdx,8)
   14000380e:	66 90                	xchg   %ax,%ax

```

### dispatch_direct

```asm
0000000140003810 <dispatch_direct>:
   140003810:	e9 5b f9 ff ff       	jmp    140003170 <h0>
   140003815:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
   14000381c:	00 00 00 00 

```

### rare_error

```asm
0000000140012830 <rare_error>:
   140012830:	89 c8                	mov    %ecx,%eax
   140012832:	f7 d8                	neg    %eax
   140012834:	c3                   	ret

```

### dispatch_switch.cold

```asm
0000000140012835 <dispatch_switch.cold>:
   140012835:	eb f9                	jmp    140012830 <rare_error>
   140012837:	90                   	nop
   140012838:	90                   	nop
   140012839:	90                   	nop
   14001283a:	90                   	nop
   14001283b:	90                   	nop
   14001283c:	90                   	nop
   14001283d:	90                   	nop
   14001283e:	90                   	nop
   14001283f:	90                   	nop

```

## Сборка pgo-all

| Функция | Адрес | cmov | jcc |
|---|---|---|---|
| sum_ternary | 000000014000a860 | 3 | 6 |
| lower_mask | 000000014000a140 | 2 | 2 |
| dispatch_switch | 000000014000ae00 | 0 | 1 |
| dispatch_ptr | 000000014000ae80 | 0 | 0 |
| dispatch_direct | 000000014000ae90 | 0 | 0 |
| rare_error | 000000014000af49 | 0 | 0 |
| dispatch_switch.cold | 000000014000af47 | 0 | 0 |

### sum_ternary

```asm
000000014000a860 <sum_ternary>:
   14000a860:	48 83 ec 28          	sub    $0x28,%rsp
   14000a864:	0f 11 34 24          	movups %xmm6,(%rsp)
   14000a868:	0f 11 7c 24 10       	movups %xmm7,0x10(%rsp)
   14000a86d:	49 89 ca             	mov    %rcx,%r10
   14000a870:	49 89 d1             	mov    %rdx,%r9
   14000a873:	48 85 d2             	test   %rdx,%rdx
   14000a876:	0f 84 fd 00 00 00    	je     14000a979 <sum_ternary+0x119>
   14000a87c:	48 8d 42 ff          	lea    -0x1(%rdx),%rax
   14000a880:	48 83 f8 02          	cmp    $0x2,%rax
   14000a884:	0f 86 e9 00 00 00    	jbe    14000a973 <sum_ternary+0x113>
   14000a88a:	48 89 d1             	mov    %rdx,%rcx
   14000a88d:	66 41 0f 6e f8       	movd   %r8d,%xmm7
   14000a892:	66 0f ef ed          	pxor   %xmm5,%xmm5
   14000a896:	4c 89 d0             	mov    %r10,%rax
   14000a899:	48 c1 e9 02          	shr    $0x2,%rcx
   14000a89d:	66 0f 70 ff 00       	pshufd $0x0,%xmm7,%xmm7
   14000a8a2:	48 89 ca             	mov    %rcx,%rdx
   14000a8a5:	48 c1 e2 04          	shl    $0x4,%rdx
   14000a8a9:	4c 01 d2             	add    %r10,%rdx
   14000a8ac:	0f 1f 40 00          	nopl   0x0(%rax)
   14000a8b0:	f3 0f 6f 00          	movdqu (%rax),%xmm0
   14000a8b4:	66 0f 6f d7          	movdqa %xmm7,%xmm2
   14000a8b8:	48 83 c0 10          	add    $0x10,%rax
   14000a8bc:	66 0f 66 d0          	pcmpgtd %xmm0,%xmm2
   14000a8c0:	66 0f 6f d8          	movdqa %xmm0,%xmm3
   14000a8c4:	66 0f 6f c8          	movdqa %xmm0,%xmm1
   14000a8c8:	66 0f 72 e3 1f       	psrad  $0x1f,%xmm3
   14000a8cd:	66 0f 62 cb          	punpckldq %xmm3,%xmm1
   14000a8d1:	66 0f 6a c3          	punpckhdq %xmm3,%xmm0
   14000a8d5:	66 0f 6f e2          	movdqa %xmm2,%xmm4
   14000a8d9:	66 0f 6f f2          	movdqa %xmm2,%xmm6
   14000a8dd:	66 0f 72 e4 1f       	psrad  $0x1f,%xmm4
   14000a8e2:	66 0f 62 f4          	punpckldq %xmm4,%xmm6
   14000a8e6:	66 0f 6a d4          	punpckhdq %xmm4,%xmm2
   14000a8ea:	66 0f db ce          	pand   %xmm6,%xmm1
   14000a8ee:	66 0f db c2          	pand   %xmm2,%xmm0
   14000a8f2:	66 0f d4 c1          	paddq  %xmm1,%xmm0
   14000a8f6:	66 0f d4 e8          	paddq  %xmm0,%xmm5
   14000a8fa:	48 39 d0             	cmp    %rdx,%rax
   14000a8fd:	75 b1                	jne    14000a8b0 <sum_ternary+0x50>
   14000a8ff:	66 0f 6f c5          	movdqa %xmm5,%xmm0
   14000a903:	48 8d 14 8d 00 00 00 	lea    0x0(,%rcx,4),%rdx
   14000a90a:	00 
   14000a90b:	66 0f 73 d8 08       	psrldq $0x8,%xmm0
   14000a910:	66 0f d4 e8          	paddq  %xmm0,%xmm5
   14000a914:	66 48 0f 7e e8       	movq   %xmm5,%rax
   14000a919:	49 39 d1             	cmp    %rdx,%r9
   14000a91c:	74 47                	je     14000a965 <sum_ternary+0x105>
   14000a91e:	49 63 0c 92          	movslq (%r10,%rdx,4),%rcx
   14000a922:	49 89 cb             	mov    %rcx,%r11
   14000a925:	48 01 c1             	add    %rax,%rcx
   14000a928:	45 39 c3             	cmp    %r8d,%r11d
   14000a92b:	48 0f 4c c1          	cmovl  %rcx,%rax
   14000a92f:	48 8d 4a 01          	lea    0x1(%rdx),%rcx
   14000a933:	4c 39 c9             	cmp    %r9,%rcx
   14000a936:	73 2d                	jae    14000a965 <sum_ternary+0x105>
   14000a938:	49 63 4c 92 04       	movslq 0x4(%r10,%rdx,4),%rcx
   14000a93d:	49 89 cb             	mov    %rcx,%r11
   14000a940:	48 01 c1             	add    %rax,%rcx
   14000a943:	45 39 d8             	cmp    %r11d,%r8d
   14000a946:	48 0f 4f c1          	cmovg  %rcx,%rax
   14000a94a:	48 8d 4a 02          	lea    0x2(%rdx),%rcx
   14000a94e:	4c 39 c9             	cmp    %r9,%rcx
   14000a951:	73 12                	jae    14000a965 <sum_ternary+0x105>
   14000a953:	49 63 54 92 08       	movslq 0x8(%r10,%rdx,4),%rdx
   14000a958:	48 89 d1             	mov    %rdx,%rcx
   14000a95b:	48 01 c2             	add    %rax,%rdx
   14000a95e:	41 39 c8             	cmp    %ecx,%r8d
   14000a961:	48 0f 4f c2          	cmovg  %rdx,%rax
   14000a965:	0f 10 34 24          	movups (%rsp),%xmm6
   14000a969:	0f 10 7c 24 10       	movups 0x10(%rsp),%xmm7
   14000a96e:	48 83 c4 28          	add    $0x28,%rsp
   14000a972:	c3                   	ret
   14000a973:	31 d2                	xor    %edx,%edx
   14000a975:	31 c0                	xor    %eax,%eax
   14000a977:	eb a5                	jmp    14000a91e <sum_ternary+0xbe>
   14000a979:	31 c0                	xor    %eax,%eax
   14000a97b:	eb e8                	jmp    14000a965 <sum_ternary+0x105>
   14000a97d:	0f 1f 00             	nopl   (%rax)

```

### lower_mask

```asm
000000014000a140 <lower_mask>:
   14000a140:	45 31 d2             	xor    %r10d,%r10d
   14000a143:	48 85 d2             	test   %rdx,%rdx
   14000a146:	74 64                	je     14000a1ac <lower_mask+0x6c>
   14000a148:	90                   	nop
   14000a149:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
   14000a150:	00 00 00 00 
   14000a154:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
   14000a15b:	00 00 00 00 
   14000a15f:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
   14000a166:	00 00 00 00 
   14000a16a:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
   14000a171:	00 00 00 00 
   14000a175:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
   14000a17c:	00 00 00 00 
   14000a180:	49 89 d1             	mov    %rdx,%r9
   14000a183:	49 d1 e9             	shr    $1,%r9
   14000a186:	4b 8d 04 11          	lea    (%r9,%r10,1),%rax
   14000a18a:	44 8b 1c 81          	mov    (%rcx,%rax,4),%r11d
   14000a18e:	48 83 c0 01          	add    $0x1,%rax
   14000a192:	45 39 c3             	cmp    %r8d,%r11d
   14000a195:	4c 0f 4c d0          	cmovl  %rax,%r10
   14000a199:	48 83 ea 01          	sub    $0x1,%rdx
   14000a19d:	4c 29 ca             	sub    %r9,%rdx
   14000a1a0:	45 39 c3             	cmp    %r8d,%r11d
   14000a1a3:	49 0f 4d d1          	cmovge %r9,%rdx
   14000a1a7:	48 85 d2             	test   %rdx,%rdx
   14000a1aa:	75 d4                	jne    14000a180 <lower_mask+0x40>
   14000a1ac:	4c 89 d0             	mov    %r10,%rax
   14000a1af:	c3                   	ret

```

### dispatch_switch

```asm
000000014000ae00 <dispatch_switch>:
   14000ae00:	41 89 c8             	mov    %ecx,%r8d
   14000ae03:	83 fa 07             	cmp    $0x7,%edx
   14000ae06:	0f 87 3b 01 00 00    	ja     14000af47 <dispatch_switch.cold>
   14000ae0c:	48 8d 0d 0d 98 00 00 	lea    0x980d(%rip),%rcx        # 140014620 <.rdata>
   14000ae13:	89 d2                	mov    %edx,%edx
   14000ae15:	48 63 04 91          	movslq (%rcx,%rdx,4),%rax
   14000ae19:	48 01 c8             	add    %rcx,%rax
   14000ae1c:	44 89 c1             	mov    %r8d,%ecx
   14000ae1f:	ff e0                	jmp    *%rax
   14000ae21:	0f 1f 80 00 00 00 00 	nopl   0x0(%rax)
   14000ae28:	eb 46                	jmp    14000ae70 <h0>
   14000ae2a:	66 0f 1f 44 00 00    	nopw   0x0(%rax,%rax,1)
   14000ae30:	e9 bb 00 00 00       	jmp    14000aef0 <h6>
   14000ae35:	0f 1f 00             	nopl   (%rax)
   14000ae38:	eb 66                	jmp    14000aea0 <h1>
   14000ae3a:	66 0f 1f 44 00 00    	nopw   0x0(%rax,%rax,1)
   14000ae40:	e9 bb 00 00 00       	jmp    14000af00 <h7>
   14000ae45:	0f 1f 00             	nopl   (%rax)
   14000ae48:	e9 93 00 00 00       	jmp    14000aee0 <h5>
   14000ae4d:	0f 1f 00             	nopl   (%rax)
   14000ae50:	eb 5e                	jmp    14000aeb0 <h2>
   14000ae52:	66 0f 1f 44 00 00    	nopw   0x0(%rax,%rax,1)
   14000ae58:	eb 66                	jmp    14000aec0 <h3>
   14000ae5a:	66 0f 1f 44 00 00    	nopw   0x0(%rax,%rax,1)
   14000ae60:	eb 6e                	jmp    14000aed0 <h4>
   14000ae62:	90                   	nop
   14000ae63:	66 90                	xchg   %ax,%ax
   14000ae65:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
   14000ae6c:	00 00 00 00 

```

### dispatch_ptr

```asm
000000014000ae80 <dispatch_ptr>:
   14000ae80:	48 8d 05 b9 97 00 00 	lea    0x97b9(%rip),%rax        # 140014640 <handlers>
   14000ae87:	48 63 d2             	movslq %edx,%rdx
   14000ae8a:	48 ff 24 d0          	rex.W jmp *(%rax,%rdx,8)
   14000ae8e:	66 90                	xchg   %ax,%ax

```

### dispatch_direct

```asm
000000014000ae90 <dispatch_direct>:
   14000ae90:	eb de                	jmp    14000ae70 <h0>
   14000ae92:	0f 1f 00             	nopl   (%rax)
   14000ae95:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
   14000ae9c:	00 00 00 00 

```

### rare_error

```asm
000000014000af49 <rare_error>:
   14000af49:	89 c8                	mov    %ecx,%eax
   14000af4b:	f7 d8                	neg    %eax
   14000af4d:	c3                   	ret
   14000af4e:	90                   	nop
   14000af4f:	90                   	nop

```

### dispatch_switch.cold

```asm
000000014000af47 <dispatch_switch.cold>:
   14000af47:	eb 00                	jmp    14000af49 <rare_error>

```

## Сборка pgo-E

| Функция | Адрес | cmov | jcc |
|---|---|---|---|
| sum_ternary | 000000014000a6e8 | 1 | 2 |
| lower_mask | 0000000140001740 | 2 | 1 |
| dispatch_switch | 000000014000a5b0 | 0 | 1 |
| dispatch_ptr | 000000014000a630 | 0 | 0 |
| dispatch_direct | 000000014000a640 | 0 | 0 |
| rare_error | 000000014000a81e | 0 | 0 |
| dispatch_switch.cold | 000000014000a6c0 | 0 | 0 |

### sum_ternary

```asm
000000014000a6e8 <sum_ternary>:
   14000a6e8:	45 31 c9             	xor    %r9d,%r9d
   14000a6eb:	48 85 d2             	test   %rdx,%rdx
   14000a6ee:	74 1c                	je     14000a70c <sum_ternary+0x24>
   14000a6f0:	45 31 d2             	xor    %r10d,%r10d
   14000a6f3:	45 31 db             	xor    %r11d,%r11d
   14000a6f6:	4a 63 04 91          	movslq (%rcx,%r10,4),%rax
   14000a6fa:	41 39 c0             	cmp    %eax,%r8d
   14000a6fd:	49 0f 4e c3          	cmovle %r11,%rax
   14000a701:	49 ff c2             	inc    %r10
   14000a704:	49 01 c1             	add    %rax,%r9
   14000a707:	4c 39 d2             	cmp    %r10,%rdx
   14000a70a:	75 ea                	jne    14000a6f6 <sum_ternary+0xe>
   14000a70c:	4c 89 c8             	mov    %r9,%rax
   14000a70f:	c3                   	ret

```

### lower_mask

```asm
0000000140001740 <lower_mask>:
   140001740:	45 31 c9             	xor    %r9d,%r9d
   140001743:	48 85 d2             	test   %rdx,%rdx
   140001746:	74 29                	je     140001771 <lower_mask+0x31>
   140001748:	49 89 d2             	mov    %rdx,%r10
   14000174b:	49 d1 ea             	shr    $1,%r10
   14000174e:	4b 8d 04 11          	lea    (%r9,%r10,1),%rax
   140001752:	44 8b 1c 81          	mov    (%rcx,%rax,4),%r11d
   140001756:	48 83 c0 01          	add    $0x1,%rax
   14000175a:	45 39 c3             	cmp    %r8d,%r11d
   14000175d:	4c 0f 4c c8          	cmovl  %rax,%r9
   140001761:	48 83 ea 01          	sub    $0x1,%rdx
   140001765:	4c 29 d2             	sub    %r10,%rdx
   140001768:	45 39 c3             	cmp    %r8d,%r11d
   14000176b:	49 0f 4d d2          	cmovge %r10,%rdx
   14000176f:	eb d2                	jmp    140001743 <lower_mask+0x3>
   140001771:	4c 89 c8             	mov    %r9,%rax
   140001774:	c3                   	ret
   140001775:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
   14000177c:	00 00 00 00 

```

### dispatch_switch

```asm
000000014000a5b0 <dispatch_switch>:
   14000a5b0:	41 89 c8             	mov    %ecx,%r8d
   14000a5b3:	83 fa 07             	cmp    $0x7,%edx
   14000a5b6:	0f 87 04 01 00 00    	ja     14000a6c0 <dispatch_switch.cold>
   14000a5bc:	48 8d 0d 3d a0 00 00 	lea    0xa03d(%rip),%rcx        # 140014600 <.rdata>
   14000a5c3:	89 d2                	mov    %edx,%edx
   14000a5c5:	48 63 04 91          	movslq (%rcx,%rdx,4),%rax
   14000a5c9:	48 01 c8             	add    %rcx,%rax
   14000a5cc:	44 89 c1             	mov    %r8d,%ecx
   14000a5cf:	ff e0                	jmp    *%rax
   14000a5d1:	0f 1f 80 00 00 00 00 	nopl   0x0(%rax)
   14000a5d8:	eb 46                	jmp    14000a620 <h0>
   14000a5da:	66 0f 1f 44 00 00    	nopw   0x0(%rax,%rax,1)
   14000a5e0:	e9 bb 00 00 00       	jmp    14000a6a0 <h6>
   14000a5e5:	0f 1f 00             	nopl   (%rax)
   14000a5e8:	eb 66                	jmp    14000a650 <h1>
   14000a5ea:	66 0f 1f 44 00 00    	nopw   0x0(%rax,%rax,1)
   14000a5f0:	e9 bb 00 00 00       	jmp    14000a6b0 <h7>
   14000a5f5:	0f 1f 00             	nopl   (%rax)
   14000a5f8:	e9 93 00 00 00       	jmp    14000a690 <h5>
   14000a5fd:	0f 1f 00             	nopl   (%rax)
   14000a600:	eb 5e                	jmp    14000a660 <h2>
   14000a602:	66 0f 1f 44 00 00    	nopw   0x0(%rax,%rax,1)
   14000a608:	eb 66                	jmp    14000a670 <h3>
   14000a60a:	66 0f 1f 44 00 00    	nopw   0x0(%rax,%rax,1)
   14000a610:	eb 6e                	jmp    14000a680 <h4>
   14000a612:	90                   	nop
   14000a613:	66 90                	xchg   %ax,%ax
   14000a615:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
   14000a61c:	00 00 00 00 

```

### dispatch_ptr

```asm
000000014000a630 <dispatch_ptr>:
   14000a630:	48 8d 05 e9 9f 00 00 	lea    0x9fe9(%rip),%rax        # 140014620 <handlers>
   14000a637:	48 63 d2             	movslq %edx,%rdx
   14000a63a:	48 ff 24 d0          	rex.W jmp *(%rax,%rdx,8)
   14000a63e:	66 90                	xchg   %ax,%ax

```

### dispatch_direct

```asm
000000014000a640 <dispatch_direct>:
   14000a640:	eb de                	jmp    14000a620 <h0>
   14000a642:	0f 1f 00             	nopl   (%rax)
   14000a645:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
   14000a64c:	00 00 00 00 

```

### rare_error

```asm
000000014000a81e <rare_error>:
   14000a81e:	89 c8                	mov    %ecx,%eax
   14000a820:	f7 d8                	neg    %eax
   14000a822:	c3                   	ret
   14000a823:	90                   	nop
   14000a824:	90                   	nop
   14000a825:	90                   	nop
   14000a826:	90                   	nop
   14000a827:	90                   	nop
   14000a828:	90                   	nop
   14000a829:	90                   	nop
   14000a82a:	90                   	nop
   14000a82b:	90                   	nop
   14000a82c:	90                   	nop
   14000a82d:	90                   	nop
   14000a82e:	90                   	nop
   14000a82f:	90                   	nop

```

### dispatch_switch.cold

```asm
000000014000a6c0 <dispatch_switch.cold>:
   14000a6c0:	e9 59 01 00 00       	jmp    14000a81e <rare_error>

```

## Сборка align1

| Функция | Адрес | cmov | jcc |
|---|---|---|---|
| h0 | 00000001400030af | 0 | 0 |
| h1 | 00000001400030b2 | 0 | 0 |
| h2 | 00000001400030b7 | 0 | 0 |
| h3 | 00000001400030bc | 0 | 0 |
| h4 | 00000001400030c4 | 0 | 0 |
| h5 | 00000001400030c9 | 0 | 0 |
| h6 | 00000001400030d1 | 0 | 0 |
| h7 | 00000001400030de | 0 | 0 |
| rare_error | 0000000140012130 | 0 | 0 |
| dispatch_switch.cold | 0000000140012135 | 0 | 0 |

### h0

```asm
00000001400030af <h0>:
   1400030af:	89 c8                	mov    %ecx,%eax
   1400030b1:	c3                   	ret

```

### h1

```asm
00000001400030b2 <h1>:
   1400030b2:	8d 44 09 01          	lea    0x1(%rcx,%rcx,1),%eax
   1400030b6:	c3                   	ret

```

### h2

```asm
00000001400030b7 <h2>:
   1400030b7:	8d 44 49 02          	lea    0x2(%rcx,%rcx,2),%eax
   1400030bb:	c3                   	ret

```

### h3

```asm
00000001400030bc <h3>:
   1400030bc:	8d 04 8d 03 00 00 00 	lea    0x3(,%rcx,4),%eax
   1400030c3:	c3                   	ret

```

### h4

```asm
00000001400030c4 <h4>:
   1400030c4:	8d 44 89 04          	lea    0x4(%rcx,%rcx,4),%eax
   1400030c8:	c3                   	ret

```

### h5

```asm
00000001400030c9 <h5>:
   1400030c9:	8d 04 49             	lea    (%rcx,%rcx,2),%eax
   1400030cc:	8d 44 00 05          	lea    0x5(%rax,%rax,1),%eax
   1400030d0:	c3                   	ret

```

### h6

```asm
00000001400030d1 <h6>:
   1400030d1:	8d 04 cd 00 00 00 00 	lea    0x0(,%rcx,8),%eax
   1400030d8:	29 c8                	sub    %ecx,%eax
   1400030da:	83 c0 06             	add    $0x6,%eax
   1400030dd:	c3                   	ret

```

### h7

```asm
00000001400030de <h7>:
   1400030de:	8d 04 cd 07 00 00 00 	lea    0x7(,%rcx,8),%eax
   1400030e5:	c3                   	ret

```

### rare_error

```asm
0000000140012130 <rare_error>:
   140012130:	89 c8                	mov    %ecx,%eax
   140012132:	f7 d8                	neg    %eax
   140012134:	c3                   	ret

```

### dispatch_switch.cold

```asm
0000000140012135 <dispatch_switch.cold>:
   140012135:	eb f9                	jmp    140012130 <rare_error>
   140012137:	90                   	nop
   140012138:	90                   	nop
   140012139:	90                   	nop
   14001213a:	90                   	nop
   14001213b:	90                   	nop
   14001213c:	90                   	nop
   14001213d:	90                   	nop
   14001213e:	90                   	nop
   14001213f:	90                   	nop

```

## Сборка align32

| Функция | Адрес | cmov | jcc |
|---|---|---|---|
| h0 | 0000000140003180 | 0 | 0 |
| h1 | 00000001400031a0 | 0 | 0 |
| h2 | 00000001400031c0 | 0 | 0 |
| h3 | 00000001400031e0 | 0 | 0 |
| h4 | 0000000140003200 | 0 | 0 |
| h5 | 0000000140003220 | 0 | 0 |
| h6 | 0000000140003240 | 0 | 0 |
| h7 | 0000000140003260 | 0 | 0 |
| rare_error | 0000000140012e00 | 0 | 0 |
| dispatch_switch.cold | 0000000140012e05 | 0 | 0 |

### h0

```asm
0000000140003180 <h0>:
   140003180:	89 c8                	mov    %ecx,%eax
   140003182:	c3                   	ret
   140003183:	0f 1f 80 00 00 00 00 	nopl   0x0(%rax)
   14000318a:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
   140003191:	00 00 00 00 
   140003195:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
   14000319c:	00 00 00 00 

```

### h1

```asm
00000001400031a0 <h1>:
   1400031a0:	8d 44 09 01          	lea    0x1(%rcx,%rcx,1),%eax
   1400031a4:	c3                   	ret
   1400031a5:	0f 1f 44 00 00       	nopl   0x0(%rax,%rax,1)
   1400031aa:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
   1400031b1:	00 00 00 00 
   1400031b5:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
   1400031bc:	00 00 00 00 

```

### h2

```asm
00000001400031c0 <h2>:
   1400031c0:	8d 44 49 02          	lea    0x2(%rcx,%rcx,2),%eax
   1400031c4:	c3                   	ret
   1400031c5:	0f 1f 44 00 00       	nopl   0x0(%rax,%rax,1)
   1400031ca:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
   1400031d1:	00 00 00 00 
   1400031d5:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
   1400031dc:	00 00 00 00 

```

### h3

```asm
00000001400031e0 <h3>:
   1400031e0:	8d 04 8d 03 00 00 00 	lea    0x3(,%rcx,4),%eax
   1400031e7:	c3                   	ret
   1400031e8:	66 90                	xchg   %ax,%ax
   1400031ea:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
   1400031f1:	00 00 00 00 
   1400031f5:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
   1400031fc:	00 00 00 00 

```

### h4

```asm
0000000140003200 <h4>:
   140003200:	8d 44 89 04          	lea    0x4(%rcx,%rcx,4),%eax
   140003204:	c3                   	ret
   140003205:	0f 1f 44 00 00       	nopl   0x0(%rax,%rax,1)
   14000320a:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
   140003211:	00 00 00 00 
   140003215:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
   14000321c:	00 00 00 00 

```

### h5

```asm
0000000140003220 <h5>:
   140003220:	8d 04 49             	lea    (%rcx,%rcx,2),%eax
   140003223:	8d 44 00 05          	lea    0x5(%rax,%rax,1),%eax
   140003227:	c3                   	ret
   140003228:	66 90                	xchg   %ax,%ax
   14000322a:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
   140003231:	00 00 00 00 
   140003235:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
   14000323c:	00 00 00 00 

```

### h6

```asm
0000000140003240 <h6>:
   140003240:	8d 04 cd 00 00 00 00 	lea    0x0(,%rcx,8),%eax
   140003247:	29 c8                	sub    %ecx,%eax
   140003249:	83 c0 06             	add    $0x6,%eax
   14000324c:	c3                   	ret
   14000324d:	0f 1f 84 00 00 00 00 	nopl   0x0(%rax,%rax,1)
   140003254:	00 
   140003255:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
   14000325c:	00 00 00 00 

```

### h7

```asm
0000000140003260 <h7>:
   140003260:	8d 04 cd 07 00 00 00 	lea    0x7(,%rcx,8),%eax
   140003267:	c3                   	ret
   140003268:	66 90                	xchg   %ax,%ax
   14000326a:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
   140003271:	00 00 00 00 
   140003275:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
   14000327c:	00 00 00 00 

```

### rare_error

```asm
0000000140012e00 <rare_error>:
   140012e00:	89 c8                	mov    %ecx,%eax
   140012e02:	f7 d8                	neg    %eax
   140012e04:	c3                   	ret

```

### dispatch_switch.cold

```asm
0000000140012e05 <dispatch_switch.cold>:
   140012e05:	eb f9                	jmp    140012e00 <rare_error>
   140012e07:	90                   	nop
   140012e08:	90                   	nop
   140012e09:	90                   	nop
   140012e0a:	90                   	nop
   140012e0b:	90                   	nop
   140012e0c:	90                   	nop
   140012e0d:	90                   	nop
   140012e0e:	90                   	nop
   140012e0f:	90                   	nop

```

## Сборка align64

| Функция | Адрес | cmov | jcc |
|---|---|---|---|
| h0 | 0000000140003240 | 0 | 0 |
| h1 | 0000000140003280 | 0 | 0 |
| h2 | 00000001400032c0 | 0 | 0 |
| h3 | 0000000140003300 | 0 | 0 |
| h4 | 0000000140003340 | 0 | 0 |
| h5 | 0000000140003380 | 0 | 0 |
| h6 | 00000001400033c0 | 0 | 0 |
| h7 | 0000000140003400 | 0 | 0 |
| rare_error | 00000001400140c0 | 0 | 0 |
| dispatch_switch.cold | 00000001400140c5 | 0 | 0 |

### h0

```asm
0000000140003240 <h0>:
   140003240:	89 c8                	mov    %ecx,%eax
   140003242:	c3                   	ret
   140003243:	66 0f 1f 44 00 00    	nopw   0x0(%rax,%rax,1)
   140003249:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
   140003250:	00 00 00 00 
   140003254:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
   14000325b:	00 00 00 00 
   14000325f:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
   140003266:	00 00 00 00 
   14000326a:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
   140003271:	00 00 00 00 
   140003275:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
   14000327c:	00 00 00 00 

```

### h1

```asm
0000000140003280 <h1>:
   140003280:	8d 44 09 01          	lea    0x1(%rcx,%rcx,1),%eax
   140003284:	c3                   	ret
   140003285:	0f 1f 40 00          	nopl   0x0(%rax)
   140003289:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
   140003290:	00 00 00 00 
   140003294:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
   14000329b:	00 00 00 00 
   14000329f:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
   1400032a6:	00 00 00 00 
   1400032aa:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
   1400032b1:	00 00 00 00 
   1400032b5:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
   1400032bc:	00 00 00 00 

```

### h2

```asm
00000001400032c0 <h2>:
   1400032c0:	8d 44 49 02          	lea    0x2(%rcx,%rcx,2),%eax
   1400032c4:	c3                   	ret
   1400032c5:	0f 1f 40 00          	nopl   0x0(%rax)
   1400032c9:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
   1400032d0:	00 00 00 00 
   1400032d4:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
   1400032db:	00 00 00 00 
   1400032df:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
   1400032e6:	00 00 00 00 
   1400032ea:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
   1400032f1:	00 00 00 00 
   1400032f5:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
   1400032fc:	00 00 00 00 

```

### h3

```asm
0000000140003300 <h3>:
   140003300:	8d 04 8d 03 00 00 00 	lea    0x3(,%rcx,4),%eax
   140003307:	c3                   	ret
   140003308:	90                   	nop
   140003309:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
   140003310:	00 00 00 00 
   140003314:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
   14000331b:	00 00 00 00 
   14000331f:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
   140003326:	00 00 00 00 
   14000332a:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
   140003331:	00 00 00 00 
   140003335:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
   14000333c:	00 00 00 00 

```

### h4

```asm
0000000140003340 <h4>:
   140003340:	8d 44 89 04          	lea    0x4(%rcx,%rcx,4),%eax
   140003344:	c3                   	ret
   140003345:	0f 1f 40 00          	nopl   0x0(%rax)
   140003349:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
   140003350:	00 00 00 00 
   140003354:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
   14000335b:	00 00 00 00 
   14000335f:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
   140003366:	00 00 00 00 
   14000336a:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
   140003371:	00 00 00 00 
   140003375:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
   14000337c:	00 00 00 00 

```

### h5

```asm
0000000140003380 <h5>:
   140003380:	8d 04 49             	lea    (%rcx,%rcx,2),%eax
   140003383:	8d 44 00 05          	lea    0x5(%rax,%rax,1),%eax
   140003387:	c3                   	ret
   140003388:	90                   	nop
   140003389:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
   140003390:	00 00 00 00 
   140003394:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
   14000339b:	00 00 00 00 
   14000339f:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
   1400033a6:	00 00 00 00 
   1400033aa:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
   1400033b1:	00 00 00 00 
   1400033b5:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
   1400033bc:	00 00 00 00 

```

### h6

```asm
00000001400033c0 <h6>:
   1400033c0:	8d 04 cd 00 00 00 00 	lea    0x0(,%rcx,8),%eax
   1400033c7:	29 c8                	sub    %ecx,%eax
   1400033c9:	83 c0 06             	add    $0x6,%eax
   1400033cc:	c3                   	ret
   1400033cd:	0f 1f 80 00 00 00 00 	nopl   0x0(%rax)
   1400033d4:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
   1400033db:	00 00 00 00 
   1400033df:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
   1400033e6:	00 00 00 00 
   1400033ea:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
   1400033f1:	00 00 00 00 
   1400033f5:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
   1400033fc:	00 00 00 00 

```

### h7

```asm
0000000140003400 <h7>:
   140003400:	8d 04 cd 07 00 00 00 	lea    0x7(,%rcx,8),%eax
   140003407:	c3                   	ret
   140003408:	90                   	nop
   140003409:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
   140003410:	00 00 00 00 
   140003414:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
   14000341b:	00 00 00 00 
   14000341f:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
   140003426:	00 00 00 00 
   14000342a:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
   140003431:	00 00 00 00 
   140003435:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
   14000343c:	00 00 00 00 

```

### rare_error

```asm
00000001400140c0 <rare_error>:
   1400140c0:	89 c8                	mov    %ecx,%eax
   1400140c2:	f7 d8                	neg    %eax
   1400140c4:	c3                   	ret

```

### dispatch_switch.cold

```asm
00000001400140c5 <dispatch_switch.cold>:
   1400140c5:	eb f9                	jmp    1400140c0 <rare_error>
   1400140c7:	90                   	nop
   1400140c8:	90                   	nop
   1400140c9:	90                   	nop
   1400140ca:	90                   	nop
   1400140cb:	90                   	nop
   1400140cc:	90                   	nop
   1400140cd:	90                   	nop
   1400140ce:	90                   	nop
   1400140cf:	90                   	nop

```
