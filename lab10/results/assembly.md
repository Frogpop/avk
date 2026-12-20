# Проверка измеряемых циклов

Скалярные зависимые загрузки не удалены компилятором.


## walk_offsets

```asm
0000000000001890 <walk_offsets>:
    1890:	48 89 f0             	mov    rax,rsi
    1893:	48 89 d1             	mov    rcx,rdx
    1896:	48 85 d2             	test   rdx,rdx
    1899:	74 12                	je     18ad <walk_offsets+0x1d>
    189b:	31 d2                	xor    edx,edx
    189d:	0f 1f 00             	nop    DWORD PTR [rax]
    18a0:	48 83 c2 01          	add    rdx,0x1
    18a4:	48 8b 04 07          	mov    rax,QWORD PTR [rdi+rax*1]
    18a8:	48 39 d1             	cmp    rcx,rdx
    18ab:	75 f3                	jne    18a0 <walk_offsets+0x10>
    18ad:	c3                   	ret
    18ae:	66 90                	xchg   ax,ax
```


## walk_chains

```asm
0000000000001cc0 <walk_chains>:
    1cc0:	49 89 c9             	mov    r9,rcx
    1cc3:	31 c9                	xor    ecx,ecx
    1cc5:	4d 85 c9             	test   r9,r9
    1cc8:	0f 84 30 03 00 00    	je     1ffe <walk_chains+0x33e>
    1cce:	66 90                	xchg   ax,ax
    1cd0:	48 85 d2             	test   rdx,rdx
    1cd3:	0f 84 17 03 00 00    	je     1ff0 <walk_chains+0x330>
    1cd9:	48 8b 06             	mov    rax,QWORD PTR [rsi]
    1cdc:	48 8b 04 c7          	mov    rax,QWORD PTR [rdi+rax*8]
    1ce0:	48 89 06             	mov    QWORD PTR [rsi],rax
    1ce3:	48 83 fa 01          	cmp    rdx,0x1
    1ce7:	0f 84 03 03 00 00    	je     1ff0 <walk_chains+0x330>
    1ced:	4c 8b 46 08          	mov    r8,QWORD PTR [rsi+0x8]
    1cf1:	4e 8b 04 c7          	mov    r8,QWORD PTR [rdi+r8*8]
    1cf5:	4c 89 46 08          	mov    QWORD PTR [rsi+0x8],r8
    1cf9:	48 83 fa 02          	cmp    rdx,0x2
    1cfd:	0f 84 ed 02 00 00    	je     1ff0 <walk_chains+0x330>
    1d03:	4c 8b 46 10          	mov    r8,QWORD PTR [rsi+0x10]
    1d07:	4e 8b 04 c7          	mov    r8,QWORD PTR [rdi+r8*8]
    1d0b:	4c 89 46 10          	mov    QWORD PTR [rsi+0x10],r8
    1d0f:	48 83 fa 03          	cmp    rdx,0x3
    1d13:	0f 84 d7 02 00 00    	je     1ff0 <walk_chains+0x330>
    1d19:	4c 8b 46 18          	mov    r8,QWORD PTR [rsi+0x18]
    1d1d:	4e 8b 04 c7          	mov    r8,QWORD PTR [rdi+r8*8]
    1d21:	4c 89 46 18          	mov    QWORD PTR [rsi+0x18],r8
    1d25:	48 83 fa 04          	cmp    rdx,0x4
    1d29:	0f 84 c1 02 00 00    	je     1ff0 <walk_chains+0x330>
    1d2f:	4c 8b 46 20          	mov    r8,QWORD PTR [rsi+0x20]
    1d33:	4e 8b 04 c7          	mov    r8,QWORD PTR [rdi+r8*8]
    1d37:	4c 89 46 20          	mov    QWORD PTR [rsi+0x20],r8
    1d3b:	48 83 fa 05          	cmp    rdx,0x5
    1d3f:	0f 84 ab 02 00 00    	je     1ff0 <walk_chains+0x330>
    1d45:	4c 8b 46 28          	mov    r8,QWORD PTR [rsi+0x28]
    1d49:	4e 8b 04 c7          	mov    r8,QWORD PTR [rdi+r8*8]
    1d4d:	4c 89 46 28          	mov    QWORD PTR [rsi+0x28],r8
    1d51:	48 83 fa 06          	cmp    rdx,0x6
    1d55:	0f 84 95 02 00 00    	je     1ff0 <walk_chains+0x330>
    1d5b:	4c 8b 46 30          	mov    r8,QWORD PTR [rsi+0x30]
    1d5f:	4e 8b 04 c7          	mov    r8,QWORD PTR [rdi+r8*8]
    1d63:	4c 89 46 30          	mov    QWORD PTR [rsi+0x30],r8
    1d67:	48 83 fa 07          	cmp    rdx,0x7
    1d6b:	0f 84 7f 02 00 00    	je     1ff0 <walk_chains+0x330>
    1d71:	4c 8b 46 38          	mov    r8,QWORD PTR [rsi+0x38]
    1d75:	4e 8b 04 c7          	mov    r8,QWORD PTR [rdi+r8*8]
    1d79:	4c 89 46 38          	mov    QWORD PTR [rsi+0x38],r8
    1d7d:	48 83 fa 08          	cmp    rdx,0x8
    1d81:	0f 84 69 02 00 00    	je     1ff0 <walk_chains+0x330>
    1d87:	4c 8b 46 40          	mov    r8,QWORD PTR [rsi+0x40]
    1d8b:	4e 8b 04 c7          	mov    r8,QWORD PTR [rdi+r8*8]
    1d8f:	4c 89 46 40          	mov    QWORD PTR [rsi+0x40],r8
    1d93:	48 83 fa 09          	cmp    rdx,0x9
    1d97:	0f 84 53 02 00 00    	je     1ff0 <walk_chains+0x330>
    1d9d:	4c 8b 46 48          	mov    r8,QWORD PTR [rsi+0x48]
    1da1:	4e 8b 04 c7          	mov    r8,QWORD PTR [rdi+r8*8]
    1da5:	4c 89 46 48          	mov    QWORD PTR [rsi+0x48],r8
    1da9:	48 83 fa 0a          	cmp    rdx,0xa
    1dad:	0f 84 3d 02 00 00    	je     1ff0 <walk_chains+0x330>
    1db3:	4c 8b 46 50          	mov    r8,QWORD PTR [rsi+0x50]
    1db7:	4e 8b 04 c7          	mov    r8,QWORD PTR [rdi+r8*8]
    1dbb:	4c 89 46 50          	mov    QWORD PTR [rsi+0x50],r8
    1dbf:	48 83 fa 0b          	cmp    rdx,0xb
    1dc3:	0f 84 27 02 00 00    	je     1ff0 <walk_chains+0x330>
    1dc9:	4c 8b 46 58          	mov    r8,QWORD PTR [rsi+0x58]
    1dcd:	4e 8b 04 c7          	mov    r8,QWORD PTR [rdi+r8*8]
    1dd1:	4c 89 46 58          	mov    QWORD PTR [rsi+0x58],r8
    1dd5:	48 83 fa 0c          	cmp    rdx,0xc
    1dd9:	0f 84 11 02 00 00    	je     1ff0 <walk_chains+0x330>
    1ddf:	4c 8b 46 60          	mov    r8,QWORD PTR [rsi+0x60]
    1de3:	4e 8b 04 c7          	mov    r8,QWORD PTR [rdi+r8*8]
```


## stride: загрузка байта

```asm
    13d0:	ff 
    13d1:	41 83 fd 01          	cmp    r13d,0x1
    13d5:	0f 85 42 01 00 00    	jne    151d <main+0x33d>
    13db:	0f 1f 44 00 00       	nop    DWORD PTR [rax+rax*1+0x0]
    13e0:	41 0f b6 14 07       	movzx  edx,BYTE PTR [r15+rax*1]
    13e5:	48 ff c0             	inc    rax
    13e8:	49 01 d6             	add    r14,rdx
    13eb:	48 3d 00 00 00 10    	cmp    rax,0x10000000
    13f1:	75 ed                	jne    13e0 <main+0x200>
    13f3:	48 8d b5 30 ff ff ff 	lea    rsi,[rbp-0xd0]
    13fa:	bf 01 00 00 00       	mov    edi,0x1
    13ff:	e8 1c fd ff ff       	call   1120 <clock_gettime@plt>
    1404:	41 89 c4             	mov    r12d,eax
    1407:	85 c0                	test   eax,eax
```
