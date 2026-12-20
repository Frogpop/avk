# Ассемблер исследуемых функций

## opt_O0: add_arrays

```asm
00000000000011c9 <add_arrays>:
    11c9:	f3 0f 1e fa          	endbr64
    11cd:	55                   	push   rbp
    11ce:	48 89 e5             	mov    rbp,rsp
    11d1:	48 89 7d e8          	mov    QWORD PTR [rbp-0x18],rdi
    11d5:	48 89 75 e0          	mov    QWORD PTR [rbp-0x20],rsi
    11d9:	48 89 55 d8          	mov    QWORD PTR [rbp-0x28],rdx
    11dd:	48 89 4d d0          	mov    QWORD PTR [rbp-0x30],rcx
    11e1:	48 c7 45 f8 00 00 00 	mov    QWORD PTR [rbp-0x8],0x0
    11e8:	00 
    11e9:	eb 46                	jmp    1231 <add_arrays+0x68>
    11eb:	48 8b 45 f8          	mov    rax,QWORD PTR [rbp-0x8]
    11ef:	48 8d 14 85 00 00 00 	lea    rdx,[rax*4+0x0]
    11f6:	00 
    11f7:	48 8b 45 e0          	mov    rax,QWORD PTR [rbp-0x20]
    11fb:	48 01 d0             	add    rax,rdx
    11fe:	8b 08                	mov    ecx,DWORD PTR [rax]
    1200:	48 8b 45 f8          	mov    rax,QWORD PTR [rbp-0x8]
    1204:	48 8d 14 85 00 00 00 	lea    rdx,[rax*4+0x0]
    120b:	00 
    120c:	48 8b 45 d8          	mov    rax,QWORD PTR [rbp-0x28]
    1210:	48 01 d0             	add    rax,rdx
    1213:	8b 10                	mov    edx,DWORD PTR [rax]
    1215:	48 8b 45 f8          	mov    rax,QWORD PTR [rbp-0x8]
    1219:	48 8d 34 85 00 00 00 	lea    rsi,[rax*4+0x0]
    1220:	00 
    1221:	48 8b 45 e8          	mov    rax,QWORD PTR [rbp-0x18]
    1225:	48 01 f0             	add    rax,rsi
    1228:	01 ca                	add    edx,ecx
    122a:	89 10                	mov    DWORD PTR [rax],edx
    122c:	48 83 45 f8 01       	add    QWORD PTR [rbp-0x8],0x1
    1231:	48 8b 45 f8          	mov    rax,QWORD PTR [rbp-0x8]
    1235:	48 3b 45 d0          	cmp    rax,QWORD PTR [rbp-0x30]
    1239:	72 b0                	jb     11eb <add_arrays+0x22>
    123b:	90                   	nop
    123c:	90                   	nop
    123d:	5d                   	pop    rbp
    123e:	c3                   	ret

Disassembly of section .fini:
```

## opt_O1: add_arrays

```asm
0000000000001256 <add_arrays>:
    1256:	f3 0f 1e fa          	endbr64
    125a:	48 85 c9             	test   rcx,rcx
    125d:	74 36                	je     1295 <add_arrays+0x3f>
    125f:	b8 00 00 00 00       	mov    eax,0x0
    1264:	66 0f 1f 44 00 00    	nop    WORD PTR [rax+rax*1+0x0]
    126a:	66 66 2e 0f 1f 84 00 	data16 cs nop WORD PTR [rax+rax*1+0x0]
    1271:	00 00 00 00 
    1275:	66 66 2e 0f 1f 84 00 	data16 cs nop WORD PTR [rax+rax*1+0x0]
    127c:	00 00 00 00 
    1280:	44 8b 04 82          	mov    r8d,DWORD PTR [rdx+rax*4]
    1284:	44 03 04 86          	add    r8d,DWORD PTR [rsi+rax*4]
    1288:	44 89 04 87          	mov    DWORD PTR [rdi+rax*4],r8d
    128c:	48 83 c0 01          	add    rax,0x1
    1290:	48 39 c1             	cmp    rcx,rax
    1293:	75 eb                	jne    1280 <add_arrays+0x2a>
    1295:	c3                   	ret

Disassembly of section .fini:
```

## opt_O2: add_arrays

```asm
0000000000001420 <add_arrays>:
    1420:	f3 0f 1e fa          	endbr64
    1424:	49 89 d0             	mov    r8,rdx
    1427:	48 85 c9             	test   rcx,rcx
    142a:	74 27                	je     1453 <add_arrays+0x33>
    142c:	31 c0                	xor    eax,eax
    142e:	0f 1f 80 00 00 00 00 	nop    DWORD PTR [rax+0x0]
    1435:	66 66 2e 0f 1f 84 00 	data16 cs nop WORD PTR [rax+rax*1+0x0]
    143c:	00 00 00 00 
    1440:	41 8b 14 80          	mov    edx,DWORD PTR [r8+rax*4]
    1444:	03 14 86             	add    edx,DWORD PTR [rsi+rax*4]
    1447:	89 14 87             	mov    DWORD PTR [rdi+rax*4],edx
    144a:	48 83 c0 01          	add    rax,0x1
    144e:	48 39 c1             	cmp    rcx,rax
    1451:	75 ed                	jne    1440 <add_arrays+0x20>
    1453:	c3                   	ret

Disassembly of section .fini:
```

## opt_O3: add_arrays.constprop.0

```asm
0000000000001500 <add_arrays.constprop.0>:
    1500:	31 c0                	xor    eax,eax
    1502:	48 8d 35 57 3d 7a 00 	lea    rsi,[rip+0x7a3d57]        # 7a5260 <a>
    1509:	48 8d 0d 50 2b 00 00 	lea    rcx,[rip+0x2b50]        # 4060 <c>
    1510:	48 8d 15 49 34 3d 00 	lea    rdx,[rip+0x3d3449]        # 3d4960 <b>
    1517:	66 0f 1f 84 00 00 00 	nop    WORD PTR [rax+rax*1+0x0]
    151e:	00 00 
    1520:	66 0f 6f 04 01       	movdqa xmm0,XMMWORD PTR [rcx+rax*1]
    1525:	66 0f fe 04 02       	paddd  xmm0,XMMWORD PTR [rdx+rax*1]
    152a:	0f 29 04 06          	movaps XMMWORD PTR [rsi+rax*1],xmm0
    152e:	48 83 c0 10          	add    rax,0x10
    1532:	48 3d 00 09 3d 00    	cmp    rax,0x3d0900
    1538:	75 e6                	jne    1520 <add_arrays.constprop.0+0x20>
    153a:	c3                   	ret

Disassembly of section .fini:
```

## opt_O3: add_arrays

```asm
0000000000001540 <add_arrays>:
    1540:	f3 0f 1e fa          	endbr64
    1544:	49 89 d0             	mov    r8,rdx
    1547:	48 89 ca             	mov    rdx,rcx
    154a:	48 85 c9             	test   rcx,rcx
    154d:	0f 84 e0 00 00 00    	je     1633 <add_arrays+0xf3>
    1553:	48 83 f9 01          	cmp    rcx,0x1
    1557:	0f 84 a3 00 00 00    	je     1600 <add_arrays+0xc0>
    155d:	48 8d 47 fc          	lea    rax,[rdi-0x4]
    1561:	48 89 c1             	mov    rcx,rax
    1564:	48 29 f1             	sub    rcx,rsi
    1567:	48 83 f9 08          	cmp    rcx,0x8
    156b:	0f 86 8f 00 00 00    	jbe    1600 <add_arrays+0xc0>
    1571:	4c 29 c0             	sub    rax,r8
    1574:	48 83 f8 08          	cmp    rax,0x8
    1578:	0f 86 82 00 00 00    	jbe    1600 <add_arrays+0xc0>
    157e:	48 8d 42 ff          	lea    rax,[rdx-0x1]
    1582:	48 83 f8 02          	cmp    rax,0x2
    1586:	0f 86 a8 00 00 00    	jbe    1634 <add_arrays+0xf4>
    158c:	48 89 d1             	mov    rcx,rdx
    158f:	31 c0                	xor    eax,eax
    1591:	48 c1 e9 02          	shr    rcx,0x2
    1595:	48 c1 e1 04          	shl    rcx,0x4
    1599:	0f 1f 80 00 00 00 00 	nop    DWORD PTR [rax+0x0]
    15a0:	f3 0f 6f 04 06       	movdqu xmm0,XMMWORD PTR [rsi+rax*1]
    15a5:	f3 41 0f 6f 14 00    	movdqu xmm2,XMMWORD PTR [r8+rax*1]
    15ab:	66 0f fe c2          	paddd  xmm0,xmm2
    15af:	0f 11 04 07          	movups XMMWORD PTR [rdi+rax*1],xmm0
    15b3:	48 83 c0 10          	add    rax,0x10
    15b7:	48 39 c8             	cmp    rax,rcx
    15ba:	75 e4                	jne    15a0 <add_arrays+0x60>
    15bc:	f6 c2 03             	test   dl,0x3
    15bf:	74 72                	je     1633 <add_arrays+0xf3>
    15c1:	48 89 d0             	mov    rax,rdx
    15c4:	48 83 e0 fc          	and    rax,0xfffffffffffffffc
    15c8:	48 29 c2             	sub    rdx,rax
    15cb:	48 83 fa 01          	cmp    rdx,0x1
    15cf:	74 20                	je     15f1 <add_arrays+0xb1>
    15d1:	f3 0f 7e 04 86       	movq   xmm0,QWORD PTR [rsi+rax*4]
    15d6:	f3 41 0f 7e 0c 80    	movq   xmm1,QWORD PTR [r8+rax*4]
    15dc:	66 0f fe c1          	paddd  xmm0,xmm1
    15e0:	66 0f d6 04 87       	movq   QWORD PTR [rdi+rax*4],xmm0
    15e5:	f6 c2 01             	test   dl,0x1
    15e8:	74 49                	je     1633 <add_arrays+0xf3>
    15ea:	48 83 e2 fe          	and    rdx,0xfffffffffffffffe
    15ee:	48 01 d0             	add    rax,rdx
    15f1:	41 8b 14 80          	mov    edx,DWORD PTR [r8+rax*4]
    15f5:	03 14 86             	add    edx,DWORD PTR [rsi+rax*4]
    15f8:	89 14 87             	mov    DWORD PTR [rdi+rax*4],edx
    15fb:	c3                   	ret
    15fc:	0f 1f 40 00          	nop    DWORD PTR [rax+0x0]
    1600:	31 c0                	xor    eax,eax
    1602:	0f 1f 84 00 00 00 00 	nop    DWORD PTR [rax+rax*1+0x0]
    1609:	00 
    160a:	66 66 2e 0f 1f 84 00 	data16 cs nop WORD PTR [rax+rax*1+0x0]
    1611:	00 00 00 00 
    1615:	66 66 2e 0f 1f 84 00 	data16 cs nop WORD PTR [rax+rax*1+0x0]
    161c:	00 00 00 00 
    1620:	41 8b 0c 80          	mov    ecx,DWORD PTR [r8+rax*4]
    1624:	03 0c 86             	add    ecx,DWORD PTR [rsi+rax*4]
    1627:	89 0c 87             	mov    DWORD PTR [rdi+rax*4],ecx
    162a:	48 83 c0 01          	add    rax,0x1
    162e:	48 39 c2             	cmp    rdx,rax
    1631:	75 ed                	jne    1620 <add_arrays+0xe0>
    1633:	c3                   	ret
    1634:	31 c0                	xor    eax,eax
    1636:	eb 99                	jmp    15d1 <add_arrays+0x91>

Disassembly of section .fini:
```

## opt_native: add_arrays.constprop.0

```asm
0000000000001540 <add_arrays.constprop.0>:
    1540:	31 c0                	xor    eax,eax
    1542:	48 8d 35 17 3d 7a 00 	lea    rsi,[rip+0x7a3d17]        # 7a5260 <a>
    1549:	48 8d 0d 10 2b 00 00 	lea    rcx,[rip+0x2b10]        # 4060 <c>
    1550:	48 8d 15 09 34 3d 00 	lea    rdx,[rip+0x3d3409]        # 3d4960 <b>
    1557:	0f 1f 84 00 00 00 00 	nop    DWORD PTR [rax+rax*1+0x0]
    155e:	00 
    155f:	66 66 2e 0f 1f 84 00 	data16 cs nop WORD PTR [rax+rax*1+0x0]
    1566:	00 00 00 00 
    156a:	66 66 2e 0f 1f 84 00 	data16 cs nop WORD PTR [rax+rax*1+0x0]
    1571:	00 00 00 00 
    1575:	66 66 2e 0f 1f 84 00 	data16 cs nop WORD PTR [rax+rax*1+0x0]
    157c:	00 00 00 00 
    1580:	c5 fd 6f 04 01       	vmovdqa ymm0,YMMWORD PTR [rcx+rax*1]
    1585:	c5 fd fe 04 02       	vpaddd ymm0,ymm0,YMMWORD PTR [rdx+rax*1]
    158a:	c5 fd 7f 04 06       	vmovdqa YMMWORD PTR [rsi+rax*1],ymm0
    158f:	48 83 c0 20          	add    rax,0x20
    1593:	48 3d 00 09 3d 00    	cmp    rax,0x3d0900
    1599:	75 e5                	jne    1580 <add_arrays.constprop.0+0x40>
    159b:	c5 f8 77             	vzeroupper
    159e:	c3                   	ret

Disassembly of section .fini:
```

## opt_native: add_arrays

```asm
00000000000015a0 <add_arrays>:
    15a0:	f3 0f 1e fa          	endbr64
    15a4:	48 85 c9             	test   rcx,rcx
    15a7:	0f 84 e4 00 00 00    	je     1691 <add_arrays+0xf1>
    15ad:	4c 8d 41 ff          	lea    r8,[rcx-0x1]
    15b1:	49 83 f8 02          	cmp    r8,0x2
    15b5:	0f 86 e5 00 00 00    	jbe    16a0 <add_arrays+0x100>
    15bb:	48 8d 47 fc          	lea    rax,[rdi-0x4]
    15bf:	49 89 c1             	mov    r9,rax
    15c2:	49 29 f1             	sub    r9,rsi
    15c5:	49 83 f9 18          	cmp    r9,0x18
    15c9:	0f 86 d1 00 00 00    	jbe    16a0 <add_arrays+0x100>
    15cf:	48 29 d0             	sub    rax,rdx
    15d2:	48 83 f8 18          	cmp    rax,0x18
    15d6:	0f 86 c4 00 00 00    	jbe    16a0 <add_arrays+0x100>
    15dc:	49 83 f8 06          	cmp    r8,0x6
    15e0:	49 89 c8             	mov    r8,rcx
    15e3:	0f 86 ec 00 00 00    	jbe    16d5 <add_arrays+0x135>
    15e9:	49 c1 e8 03          	shr    r8,0x3
    15ed:	31 c0                	xor    eax,eax
    15ef:	49 c1 e0 05          	shl    r8,0x5
    15f3:	66 90                	xchg   ax,ax
    15f5:	66 66 2e 0f 1f 84 00 	data16 cs nop WORD PTR [rax+rax*1+0x0]
    15fc:	00 00 00 00 
    1600:	c5 fe 6f 04 02       	vmovdqu ymm0,YMMWORD PTR [rdx+rax*1]
    1605:	c5 fd fe 04 06       	vpaddd ymm0,ymm0,YMMWORD PTR [rsi+rax*1]
    160a:	c5 fe 7f 04 07       	vmovdqu YMMWORD PTR [rdi+rax*1],ymm0
    160f:	48 83 c0 20          	add    rax,0x20
    1613:	4c 39 c0             	cmp    rax,r8
    1616:	75 e8                	jne    1600 <add_arrays+0x60>
    1618:	f6 c1 07             	test   cl,0x7
    161b:	74 71                	je     168e <add_arrays+0xee>
    161d:	49 89 c8             	mov    r8,rcx
    1620:	48 89 c8             	mov    rax,rcx
    1623:	41 83 e0 07          	and    r8d,0x7
    1627:	48 83 e0 f8          	and    rax,0xfffffffffffffff8
    162b:	4d 8d 48 ff          	lea    r9,[r8-0x1]
    162f:	49 83 f9 02          	cmp    r9,0x2
    1633:	76 5d                	jbe    1692 <add_arrays+0xf2>
    1635:	c5 f8 77             	vzeroupper
    1638:	c5 fa 6f 04 82       	vmovdqu xmm0,XMMWORD PTR [rdx+rax*4]
    163d:	c5 f9 fe 04 86       	vpaddd xmm0,xmm0,XMMWORD PTR [rsi+rax*4]
    1642:	c5 fa 7f 04 87       	vmovdqu XMMWORD PTR [rdi+rax*4],xmm0
    1647:	41 f6 c0 03          	test   r8b,0x3
    164b:	74 44                	je     1691 <add_arrays+0xf1>
    164d:	49 83 e0 fc          	and    r8,0xfffffffffffffffc
    1651:	4c 01 c0             	add    rax,r8
    1654:	44 8b 04 82          	mov    r8d,DWORD PTR [rdx+rax*4]
    1658:	44 03 04 86          	add    r8d,DWORD PTR [rsi+rax*4]
    165c:	44 89 04 87          	mov    DWORD PTR [rdi+rax*4],r8d
    1660:	4c 8d 40 01          	lea    r8,[rax+0x1]
    1664:	49 39 c8             	cmp    r8,rcx
    1667:	73 28                	jae    1691 <add_arrays+0xf1>
    1669:	44 8b 44 82 04       	mov    r8d,DWORD PTR [rdx+rax*4+0x4]
    166e:	44 03 44 86 04       	add    r8d,DWORD PTR [rsi+rax*4+0x4]
    1673:	44 89 44 87 04       	mov    DWORD PTR [rdi+rax*4+0x4],r8d
    1678:	4c 8d 40 02          	lea    r8,[rax+0x2]
    167c:	49 39 c8             	cmp    r8,rcx
    167f:	73 10                	jae    1691 <add_arrays+0xf1>
    1681:	8b 54 82 08          	mov    edx,DWORD PTR [rdx+rax*4+0x8]
    1685:	03 54 86 08          	add    edx,DWORD PTR [rsi+rax*4+0x8]
    1689:	89 54 87 08          	mov    DWORD PTR [rdi+rax*4+0x8],edx
    168d:	c3                   	ret
    168e:	c5 f8 77             	vzeroupper
    1691:	c3                   	ret
    1692:	c5 f8 77             	vzeroupper
    1695:	eb bd                	jmp    1654 <add_arrays+0xb4>
    1697:	66 0f 1f 84 00 00 00 	nop    WORD PTR [rax+rax*1+0x0]
    169e:	00 00 
    16a0:	31 c0                	xor    eax,eax
    16a2:	0f 1f 84 00 00 00 00 	nop    DWORD PTR [rax+rax*1+0x0]
    16a9:	00 
    16aa:	66 66 2e 0f 1f 84 00 	data16 cs nop WORD PTR [rax+rax*1+0x0]
    16b1:	00 00 00 00 
    16b5:	66 66 2e 0f 1f 84 00 	data16 cs nop WORD PTR [rax+rax*1+0x0]
    16bc:	00 00 00 00 
    16c0:	44 8b 04 82          	mov    r8d,DWORD PTR [rdx+rax*4]
    16c4:	44 03 04 86          	add    r8d,DWORD PTR [rsi+rax*4]
    16c8:	44 89 04 87          	mov    DWORD PTR [rdi+rax*4],r8d
    16cc:	48 ff c0             	inc    rax
    16cf:	48 39 c1             	cmp    rcx,rax
    16d2:	75 ec                	jne    16c0 <add_arrays+0x120>
    16d4:	c3                   	ret
    16d5:	31 c0                	xor    eax,eax
    16d7:	e9 5c ff ff ff       	jmp    1638 <add_arrays+0x98>

Disassembly of section .fini:
```

## overflow_O0: f

```asm
0000000000001149 <f>:
    1149:	f3 0f 1e fa          	endbr64
    114d:	55                   	push   rbp
    114e:	48 89 e5             	mov    rbp,rsp
    1151:	89 7d fc             	mov    DWORD PTR [rbp-0x4],edi
    1154:	b8 01 00 00 00       	mov    eax,0x1
    1159:	5d                   	pop    rbp
    115a:	c3                   	ret

Disassembly of section .fini:
```

## overflow_O2: f

```asm
0000000000001180 <f>:
    1180:	f3 0f 1e fa          	endbr64
    1184:	b8 01 00 00 00       	mov    eax,0x1
    1189:	c3                   	ret

Disassembly of section .fini:
```

## negative_shift_O0: g

```asm
0000000000001149 <g>:
    1149:	f3 0f 1e fa          	endbr64
    114d:	55                   	push   rbp
    114e:	48 89 e5             	mov    rbp,rsp
    1151:	89 7d fc             	mov    DWORD PTR [rbp-0x4],edi
    1154:	8b 45 fc             	mov    eax,DWORD PTR [rbp-0x4]
    1157:	c1 e0 08             	shl    eax,0x8
    115a:	5d                   	pop    rbp
    115b:	c3                   	ret

Disassembly of section .fini:
```

## negative_shift_O2: g

```asm
0000000000001180 <g>:
    1180:	f3 0f 1e fa          	endbr64
    1184:	89 f8                	mov    eax,edi
    1186:	c1 e0 08             	shl    eax,0x8
    1189:	c3                   	ret

Disassembly of section .fini:
```

## wide_shift_O0: h

```asm
0000000000001149 <h>:
    1149:	f3 0f 1e fa          	endbr64
    114d:	55                   	push   rbp
    114e:	48 89 e5             	mov    rbp,rsp
    1151:	48 89 7d f8          	mov    QWORD PTR [rbp-0x8],rdi
    1155:	b8 00 00 00 00       	mov    eax,0x0
    115a:	5d                   	pop    rbp
    115b:	c3                   	ret

Disassembly of section .fini:
```

## wide_shift_O2: h

```asm
0000000000001180 <h>:
    1180:	f3 0f 1e fa          	endbr64
    1184:	31 c0                	xor    eax,eax
    1186:	c3                   	ret

Disassembly of section .fini:
```

## null_O0: read_value

```asm
0000000000001149 <read_value>:
    1149:	f3 0f 1e fa          	endbr64
    114d:	55                   	push   rbp
    114e:	48 89 e5             	mov    rbp,rsp
    1151:	48 89 7d e8          	mov    QWORD PTR [rbp-0x18],rdi
    1155:	48 8b 45 e8          	mov    rax,QWORD PTR [rbp-0x18]
    1159:	8b 00                	mov    eax,DWORD PTR [rax]
    115b:	89 45 fc             	mov    DWORD PTR [rbp-0x4],eax
    115e:	48 83 7d e8 00       	cmp    QWORD PTR [rbp-0x18],0x0
    1163:	75 07                	jne    116c <read_value+0x23>
    1165:	b8 ff ff ff ff       	mov    eax,0xffffffff
    116a:	eb 03                	jmp    116f <read_value+0x26>
    116c:	8b 45 fc             	mov    eax,DWORD PTR [rbp-0x4]
    116f:	5d                   	pop    rbp
    1170:	c3                   	ret

Disassembly of section .fini:
```

## null_O2: read_value

```asm
0000000000001180 <read_value>:
    1180:	f3 0f 1e fa          	endbr64
    1184:	8b 07                	mov    eax,DWORD PTR [rdi]
    1186:	c3                   	ret

Disassembly of section .fini:
```

## bounds_O0: contains

```asm
0000000000001149 <contains>:
    1149:	f3 0f 1e fa          	endbr64
    114d:	55                   	push   rbp
    114e:	48 89 e5             	mov    rbp,rsp
    1151:	89 7d ec             	mov    DWORD PTR [rbp-0x14],edi
    1154:	c7 45 fc 00 00 00 00 	mov    DWORD PTR [rbp-0x4],0x0
    115b:	eb 27                	jmp    1184 <contains+0x3b>
    115d:	8b 45 fc             	mov    eax,DWORD PTR [rbp-0x4]
    1160:	48 98                	cdqe
    1162:	48 8d 14 85 00 00 00 	lea    rdx,[rax*4+0x0]
    1169:	00 
    116a:	48 8d 05 cf 2e 00 00 	lea    rax,[rip+0x2ecf]        # 4040 <elements>
    1171:	8b 04 02             	mov    eax,DWORD PTR [rdx+rax*1]
    1174:	39 45 ec             	cmp    DWORD PTR [rbp-0x14],eax
    1177:	75 07                	jne    1180 <contains+0x37>
    1179:	b8 01 00 00 00       	mov    eax,0x1
    117e:	eb 0f                	jmp    118f <contains+0x46>
    1180:	83 45 fc 01          	add    DWORD PTR [rbp-0x4],0x1
    1184:	83 7d fc 0a          	cmp    DWORD PTR [rbp-0x4],0xa
    1188:	7e d3                	jle    115d <contains+0x14>
    118a:	b8 00 00 00 00       	mov    eax,0x0
    118f:	5d                   	pop    rbp
    1190:	c3                   	ret

Disassembly of section .fini:
```

## bounds_O2: contains

```asm
0000000000001180 <contains>:
    1180:	f3 0f 1e fa          	endbr64
    1184:	b8 01 00 00 00       	mov    eax,0x1
    1189:	c3                   	ret

Disassembly of section .fini:
```

## alias_O0: foo

```asm
0000000000001169 <foo>:
    1169:	f3 0f 1e fa          	endbr64
    116d:	55                   	push   rbp
    116e:	48 89 e5             	mov    rbp,rsp
    1171:	48 89 7d f8          	mov    QWORD PTR [rbp-0x8],rdi
    1175:	48 89 75 f0          	mov    QWORD PTR [rbp-0x10],rsi
    1179:	48 8b 45 f8          	mov    rax,QWORD PTR [rbp-0x8]
    117d:	c7 00 05 00 00 00    	mov    DWORD PTR [rax],0x5
    1183:	48 8b 45 f0          	mov    rax,QWORD PTR [rbp-0x10]
    1187:	66 c7 00 0a 00       	mov    WORD PTR [rax],0xa
    118c:	48 8b 45 f8          	mov    rax,QWORD PTR [rbp-0x8]
    1190:	8b 00                	mov    eax,DWORD PTR [rax]
    1192:	5d                   	pop    rbp
    1193:	c3                   	ret

Disassembly of section .fini:
```

## alias_O2: foo

```asm
0000000000001180 <foo>:
    1180:	f3 0f 1e fa          	endbr64
    1184:	b8 0a 00 00 00       	mov    eax,0xa
    1189:	c7 07 05 00 00 00    	mov    DWORD PTR [rdi],0x5
    118f:	66 89 06             	mov    WORD PTR [rsi],ax
    1192:	b8 05 00 00 00       	mov    eax,0x5
    1197:	c3                   	ret

Disassembly of section .fini:
```

## uninitialized_O0: read_local

```asm
0000000000001149 <read_local>:
    1149:	f3 0f 1e fa          	endbr64
    114d:	55                   	push   rbp
    114e:	48 89 e5             	mov    rbp,rsp
    1151:	8b 45 fc             	mov    eax,DWORD PTR [rbp-0x4]
    1154:	5d                   	pop    rbp
    1155:	c3                   	ret

Disassembly of section .fini:
```

## uninitialized_O2: read_local

```asm
0000000000001180 <read_local>:
    1180:	f3 0f 1e fa          	endbr64
    1184:	31 c0                	xor    eax,eax
    1186:	c3                   	ret

Disassembly of section .fini:
```

## assume_g++: _Z4halfi

```asm
00000000000011a0 <_Z4halfi>:
    11a0:	f3 0f 1e fa          	endbr64
    11a4:	89 f8                	mov    eax,edi
    11a6:	d1 f8                	sar    eax,1
    11a8:	c3                   	ret

Disassembly of section .fini:
```

## assume_g++: _Z10half_plaini

```asm
0000000000001190 <_Z10half_plaini>:
    1190:	f3 0f 1e fa          	endbr64
    1194:	89 f8                	mov    eax,edi
    1196:	c1 e8 1f             	shr    eax,0x1f
    1199:	01 f8                	add    eax,edi
    119b:	d1 f8                	sar    eax,1
    119d:	c3                   	ret

Disassembly of section .fini:
```

## assume_clang++: _Z4halfi

```asm
0000000000001150 <_Z4halfi>:
    1150:	89 f8                	mov    eax,edi
    1152:	d1 e8                	shr    eax,1
    1154:	c3                   	ret

Disassembly of section .fini:
```

## assume_clang++: _Z10half_plaini

```asm
0000000000001140 <_Z10half_plaini>:
    1140:	89 f8                	mov    eax,edi
    1142:	c1 e8 1f             	shr    eax,0x1f
    1145:	01 f8                	add    eax,edi
    1147:	d1 f8                	sar    eax,1
    1149:	c3                   	ret

Disassembly of section .fini:
```

## alignment_gcc: read_aligned

```asm
00000000000011e0 <read_aligned>:
    11e0:	f3 0f 1e fa          	endbr64
    11e4:	8b 07                	mov    eax,DWORD PTR [rdi]
    11e6:	c3                   	ret

Disassembly of section .fini:
```

## alignment_gcc_ubsan: read_aligned

```asm
0000000000001200 <read_aligned>:
    1200:	f3 0f 1e fa          	endbr64
    1204:	48 85 ff             	test   rdi,rdi
    1207:	74 03                	je     120c <read_aligned+0xc>
    1209:	8b 07                	mov    eax,DWORD PTR [rdi]
    120b:	c3                   	ret
    120c:	50                   	push   rax
    120d:	31 f6                	xor    esi,esi
    120f:	48 8d 3d 0a 2e 00 00 	lea    rdi,[rip+0x2e0a]        # 4020 <__dso_handle+0x18>
    1216:	e8 65 fe ff ff       	call   1080 <__ubsan_handle_type_mismatch_v1_abort@plt>

Disassembly of section .fini:
```

## alignment_clang: read_aligned

```asm
0000000000001140 <read_aligned>:
    1140:	8b 07                	mov    eax,DWORD PTR [rdi]
    1142:	c3                   	ret

Disassembly of section .fini:
```

## alignment_clang_ubsan: read_aligned

```asm
0000000000032ac8 <read_aligned>:
   32ac8:	50                   	push   rax
   32ac9:	48 89 fe             	mov    rsi,rdi
   32acc:	40 f6 c6 1f          	test   sil,0x1f
   32ad0:	75 09                	jne    32adb <read_aligned+0x13>
   32ad2:	48 85 f6             	test   rsi,rsi
   32ad5:	74 17                	je     32aee <read_aligned+0x26>
   32ad7:	8b 06                	mov    eax,DWORD PTR [rsi]
   32ad9:	59                   	pop    rcx
   32ada:	c3                   	ret
   32adb:	48 8d 3d 4e 80 01 00 	lea    rdi,[rip+0x1804e]        # 4ab30 <_ZL17kSuppressionTypes+0x130>
   32ae2:	ba 20 00 00 00       	mov    edx,0x20
   32ae7:	31 c9                	xor    ecx,ecx
   32ae9:	e8 c2 b4 ff ff       	call   2dfb0 <__ubsan_handle_alignment_assumption_abort>
   32aee:	48 8d 3d 6b 80 01 00 	lea    rdi,[rip+0x1806b]        # 4ab60 <_ZL17kSuppressionTypes+0x160>
   32af5:	e8 66 af ff ff       	call   2da60 <__ubsan_handle_type_mismatch_v1_abort>

Disassembly of section .fini:
```

## unreachable_gcc: choose

```asm
0000000000001180 <choose>:
    1180:	f3 0f 1e fa          	endbr64
    1184:	83 ff 01             	cmp    edi,0x1
    1187:	19 c0                	sbb    eax,eax
    1189:	83 e0 f6             	and    eax,0xfffffff6
    118c:	83 c0 14             	add    eax,0x14
    118f:	c3                   	ret

Disassembly of section .fini:
```

## unreachable_gcc_ubsan: choose

```asm
00000000000011b0 <choose>:
    11b0:	f3 0f 1e fa          	endbr64
    11b4:	85 ff                	test   edi,edi
    11b6:	75 08                	jne    11c0 <choose+0x10>
    11b8:	b8 0a 00 00 00       	mov    eax,0xa
    11bd:	c3                   	ret
    11be:	66 90                	xchg   ax,ax
    11c0:	83 ff 01             	cmp    edi,0x1
    11c3:	0f 85 b7 fe ff ff    	jne    1080 <choose.cold>
    11c9:	b8 14 00 00 00       	mov    eax,0x14
    11ce:	c3                   	ret

Disassembly of section .fini:
```

## unreachable_clang: choose

```asm
0000000000001140 <choose>:
    1140:	85 ff                	test   edi,edi
    1142:	b9 0a 00 00 00       	mov    ecx,0xa
    1147:	b8 14 00 00 00       	mov    eax,0x14
    114c:	0f 44 c1             	cmove  eax,ecx
    114f:	c3                   	ret

Disassembly of section .fini:
```

## unreachable_clang_ubsan: choose

```asm
0000000000032ac8 <choose>:
   32ac8:	b8 0a 00 00 00       	mov    eax,0xa
   32acd:	85 ff                	test   edi,edi
   32acf:	74 0a                	je     32adb <choose+0x13>
   32ad1:	83 ff 01             	cmp    edi,0x1
   32ad4:	75 06                	jne    32adc <choose+0x14>
   32ad6:	b8 14 00 00 00       	mov    eax,0x14
   32adb:	c3                   	ret
   32adc:	50                   	push   rax
   32add:	48 8d 3d 4c 80 01 00 	lea    rdi,[rip+0x1804c]        # 4ab30 <_ZL17kSuppressionTypes+0x130>
   32ae4:	e8 47 ca ff ff       	call   2f530 <__ubsan_handle_builtin_unreachable>

Disassembly of section .fini:
```

## asm_gcc: add_asm

```asm
0000000000001480 <add_asm>:
    1480:	f3 0f 1e fa          	endbr64
    1484:	48 89 f8             	mov    rax,rdi
    1487:	48 01 f0             	add    rax,rsi
    148a:	c3                   	ret

Disassembly of section .fini:
```

## asm_gcc: add_c

```asm
0000000000001490 <add_c>:
    1490:	f3 0f 1e fa          	endbr64
    1494:	48 8d 04 37          	lea    rax,[rdi+rsi*1]
    1498:	c3                   	ret

Disassembly of section .fini:
```

## asm_gcc: add_intrinsic

```asm
00000000000014a0 <add_intrinsic>:
    14a0:	f3 0f 1e fa          	endbr64
    14a4:	48 83 ec 18          	sub    rsp,0x18
    14a8:	64 48 8b 04 25 28 00 	mov    rax,QWORD PTR fs:0x28
    14af:	00 00 
    14b1:	48 89 44 24 08       	mov    QWORD PTR [rsp+0x8],rax
    14b6:	48 8d 04 37          	lea    rax,[rdi+rsi*1]
    14ba:	48 89 04 24          	mov    QWORD PTR [rsp],rax
    14be:	48 8b 54 24 08       	mov    rdx,QWORD PTR [rsp+0x8]
    14c3:	64 48 2b 14 25 28 00 	sub    rdx,QWORD PTR fs:0x28
    14ca:	00 00 
    14cc:	75 05                	jne    14d3 <add_intrinsic+0x33>
    14ce:	48 83 c4 18          	add    rsp,0x18
    14d2:	c3                   	ret
    14d3:	e8 a8 fb ff ff       	call   1080 <__stack_chk_fail@plt>

Disassembly of section .fini:
```

## asm_gcc: delta_relaxed

```asm
00000000000014e0 <delta_relaxed>:
    14e0:	f3 0f 1e fa          	endbr64
    14e4:	0f 31                	rdtsc
    14e6:	89 c6                	mov    esi,eax
    14e8:	89 d1                	mov    ecx,edx
    14ea:	0f 31                	rdtsc
    14ec:	48 c1 e2 20          	shl    rdx,0x20
    14f0:	89 c0                	mov    eax,eax
    14f2:	48 c1 e1 20          	shl    rcx,0x20
    14f6:	48 09 c2             	or     rdx,rax
    14f9:	48 09 f1             	or     rcx,rsi
    14fc:	48 89 d0             	mov    rax,rdx
    14ff:	48 29 c8             	sub    rax,rcx
    1502:	c3                   	ret

Disassembly of section .fini:
```

## asm_gcc: delta_volatile

```asm
0000000000001510 <delta_volatile>:
    1510:	f3 0f 1e fa          	endbr64
    1514:	0f 31                	rdtsc
    1516:	89 d1                	mov    ecx,edx
    1518:	89 c6                	mov    esi,eax
    151a:	0f 31                	rdtsc
    151c:	48 c1 e2 20          	shl    rdx,0x20
    1520:	89 c0                	mov    eax,eax
    1522:	48 c1 e1 20          	shl    rcx,0x20
    1526:	48 09 c2             	or     rdx,rax
    1529:	48 09 f1             	or     rcx,rsi
    152c:	48 89 d0             	mov    rax,rdx
    152f:	48 29 c8             	sub    rax,rcx
    1532:	c3                   	ret

Disassembly of section .fini:
```

## asm_gcc: delta_memory

```asm
0000000000001540 <delta_memory>:
    1540:	f3 0f 1e fa          	endbr64
    1544:	0f ae e8             	lfence
    1547:	0f 31                	rdtsc
    1549:	0f ae e8             	lfence
    154c:	89 d1                	mov    ecx,edx
    154e:	89 c6                	mov    esi,eax
    1550:	0f ae e8             	lfence
    1553:	0f 31                	rdtsc
    1555:	0f ae e8             	lfence
    1558:	48 c1 e2 20          	shl    rdx,0x20
    155c:	89 c0                	mov    eax,eax
    155e:	48 c1 e1 20          	shl    rcx,0x20
    1562:	48 09 c2             	or     rdx,rax
    1565:	48 09 f1             	or     rcx,rsi
    1568:	48 89 d0             	mov    rax,rdx
    156b:	48 29 c8             	sub    rax,rcx
    156e:	c3                   	ret

Disassembly of section .fini:
```

## asm_clang: add_asm

```asm
0000000000001150 <add_asm>:
    1150:	48 89 f8             	mov    rax,rdi
    1153:	48 01 f0             	add    rax,rsi
    1156:	c3                   	ret

Disassembly of section .fini:
```

## asm_clang: add_c

```asm
0000000000001160 <add_c>:
    1160:	48 8d 04 37          	lea    rax,[rdi+rsi*1]
    1164:	c3                   	ret

Disassembly of section .fini:
```

## asm_clang: add_intrinsic

```asm
0000000000001170 <add_intrinsic>:
    1170:	48 8d 04 37          	lea    rax,[rdi+rsi*1]
    1174:	c3                   	ret

Disassembly of section .fini:
```

## asm_clang: delta_relaxed

```asm
0000000000001180 <delta_relaxed>:
    1180:	31 c0                	xor    eax,eax
    1182:	c3                   	ret

Disassembly of section .fini:
```

## asm_clang: delta_volatile

```asm
0000000000001190 <delta_volatile>:
    1190:	0f 31                	rdtsc
    1192:	89 d1                	mov    ecx,edx
    1194:	89 c6                	mov    esi,eax
    1196:	0f 31                	rdtsc
    1198:	89 c0                	mov    eax,eax
    119a:	48 29 f0             	sub    rax,rsi
    119d:	29 ca                	sub    edx,ecx
    119f:	48 c1 e2 20          	shl    rdx,0x20
    11a3:	48 01 d0             	add    rax,rdx
    11a6:	c3                   	ret

Disassembly of section .fini:
```

## asm_clang: delta_memory

```asm
00000000000011b0 <delta_memory>:
    11b0:	0f ae e8             	lfence
    11b3:	0f 31                	rdtsc
    11b5:	0f ae e8             	lfence
    11b8:	89 d1                	mov    ecx,edx
    11ba:	89 c6                	mov    esi,eax
    11bc:	0f ae e8             	lfence
    11bf:	0f 31                	rdtsc
    11c1:	0f ae e8             	lfence
    11c4:	89 c0                	mov    eax,eax
    11c6:	48 29 f0             	sub    rax,rsi
    11c9:	29 ca                	sub    edx,ecx
    11cb:	48 c1 e2 20          	shl    rdx,0x20
    11cf:	48 01 d0             	add    rax,rdx
    11d2:	c3                   	ret

Disassembly of section .fini:
```

## uninit_msan_O1: main

```asm
00000000000d0570 <main>:
   d0570:	31 c0                	xor    eax,eax
   d0572:	c3                   	ret

Disassembly of section .fini:
```

## uninit_msan_O0: main

```asm
00000000000d0570 <main>:
   d0570:	55                   	push   rbp
   d0571:	48 89 e5             	mov    rbp,rsp
   d0574:	48 83 ec 30          	sub    rsp,0x30
   d0578:	89 7d d4             	mov    DWORD PTR [rbp-0x2c],edi
   d057b:	48 89 75 d8          	mov    QWORD PTR [rbp-0x28],rsi
   d057f:	48 8d 7d fc          	lea    rdi,[rbp-0x4]
   d0583:	48 b8 00 00 00 00 00 	movabs rax,0x500000000000
   d058a:	50 00 00 
   d058d:	48 31 c7             	xor    rdi,rax
   d0590:	be ff 00 00 00       	mov    esi,0xff
   d0595:	ba 04 00 00 00       	mov    edx,0x4
   d059a:	e8 c4 65 f9 ff       	call   66b63 <__interceptor_trampoline_memset>
   d059f:	48 8d 7d f8          	lea    rdi,[rbp-0x8]
   d05a3:	48 b8 00 00 00 00 00 	movabs rax,0x500000000000
   d05aa:	50 00 00 
   d05ad:	48 31 c7             	xor    rdi,rax
   d05b0:	be ff 00 00 00       	mov    esi,0xff
   d05b5:	ba 04 00 00 00       	mov    edx,0x4
   d05ba:	e8 a4 65 f9 ff       	call   66b63 <__interceptor_trampoline_memset>
   d05bf:	48 8d 7d f0          	lea    rdi,[rbp-0x10]
   d05c3:	48 b8 00 00 00 00 00 	movabs rax,0x500000000000
   d05ca:	50 00 00 
   d05cd:	48 31 c7             	xor    rdi,rax
   d05d0:	be ff 00 00 00       	mov    esi,0xff
   d05d5:	ba 08 00 00 00       	mov    edx,0x8
   d05da:	e8 84 65 f9 ff       	call   66b63 <__interceptor_trampoline_memset>
   d05df:	8b 7d d4             	mov    edi,DWORD PTR [rbp-0x2c]
   d05e2:	48 8b 75 d8          	mov    rsi,QWORD PTR [rbp-0x28]
   d05e6:	48 8d 45 fc          	lea    rax,[rbp-0x4]
   d05ea:	48 b9 00 00 00 00 00 	movabs rcx,0x500000000000
   d05f1:	50 00 00 
   d05f4:	48 31 c8             	xor    rax,rcx
   d05f7:	c7 00 00 00 00 00    	mov    DWORD PTR [rax],0x0
   d05fd:	c7 45 fc 00 00 00 00 	mov    DWORD PTR [rbp-0x4],0x0
   d0604:	48 8d 45 f8          	lea    rax,[rbp-0x8]
   d0608:	48 b9 00 00 00 00 00 	movabs rcx,0x500000000000
   d060f:	50 00 00 
   d0612:	48 31 c8             	xor    rax,rcx
   d0615:	c7 00 00 00 00 00    	mov    DWORD PTR [rax],0x0
   d061b:	89 7d f8             	mov    DWORD PTR [rbp-0x8],edi
   d061e:	48 8d 45 f0          	lea    rax,[rbp-0x10]
   d0622:	48 b9 00 00 00 00 00 	movabs rcx,0x500000000000
   d0629:	50 00 00 
   d062c:	48 31 c8             	xor    rax,rcx
   d062f:	48 c7 00 00 00 00 00 	mov    QWORD PTR [rax],0x0
   d0636:	48 89 75 f0          	mov    QWORD PTR [rbp-0x10],rsi
   d063a:	48 8d 7d e8          	lea    rdi,[rbp-0x18]
   d063e:	48 b8 00 00 00 00 00 	movabs rax,0x500000000000
   d0645:	50 00 00 
   d0648:	48 31 c7             	xor    rdi,rax
   d064b:	be ff 00 00 00       	mov    esi,0xff
   d0650:	ba 08 00 00 00       	mov    edx,0x8
   d0655:	e8 09 65 f9 ff       	call   66b63 <__interceptor_trampoline_memset>
   d065a:	8b 4d f8             	mov    ecx,DWORD PTR [rbp-0x8]
   d065d:	48 8d 45 f8          	lea    rax,[rbp-0x8]
   d0661:	48 ba 00 00 00 00 00 	movabs rdx,0x500000000000
   d0668:	50 00 00 
   d066b:	48 31 d0             	xor    rax,rdx
   d066e:	8b 10                	mov    edx,DWORD PTR [rax]
   d0670:	89 ce                	mov    esi,ecx
   d0672:	83 f6 01             	xor    esi,0x1
   d0675:	83 ca 00             	or     edx,0x0
   d0678:	83 fa 00             	cmp    edx,0x0
   d067b:	0f 95 c0             	setne  al
   d067e:	83 f2 ff             	xor    edx,0xffffffff
   d0681:	21 f2                	and    edx,esi
   d0683:	83 fa 00             	cmp    edx,0x0
   d0686:	0f 94 c2             	sete   dl
   d0689:	20 d0                	and    al,dl
   d068b:	83 f9 01             	cmp    ecx,0x1
   d068e:	0f 95 c1             	setne  cl
   d0691:	24 01                	and    al,0x1
   d0693:	0f b6 c0             	movzx  eax,al
   d0696:	80 e1 01             	and    cl,0x1
   d0699:	0f b6 c9             	movzx  ecx,cl
   d069c:	48 98                	cdqe
   d069e:	48 63 d1             	movsxd rdx,ecx
   d06a1:	48 83 c8 00          	or     rax,0x0
   d06a5:	48 8d 4d e8          	lea    rcx,[rbp-0x18]
   d06a9:	48 c1 e2 02          	shl    rdx,0x2
   d06ad:	48 01 d1             	add    rcx,rdx
   d06b0:	48 89 4d e0          	mov    QWORD PTR [rbp-0x20],rcx
   d06b4:	48 83 f8 00          	cmp    rax,0x0
   d06b8:	74 05                	je     d06bf <main+0x14f>
   d06ba:	e8 c1 0a f9 ff       	call   61180 <__msan_warning_noreturn>
   d06bf:	48 8b 45 e0          	mov    rax,QWORD PTR [rbp-0x20]
   d06c3:	8b 08                	mov    ecx,DWORD PTR [rax]
   d06c5:	48 ba 00 00 00 00 00 	movabs rdx,0x500000000000
   d06cc:	50 00 00 
... продолжение опущено
```

## arrays_O2: add_plain

```asm
0000000000001330 <add_plain>:
    1330:	f3 0f 1e fa          	endbr64
    1334:	49 89 d0             	mov    r8,rdx
    1337:	48 85 c9             	test   rcx,rcx
    133a:	74 17                	je     1353 <add_plain+0x23>
    133c:	31 c0                	xor    eax,eax
    133e:	66 90                	xchg   ax,ax
    1340:	41 8b 14 80          	mov    edx,DWORD PTR [r8+rax*4]
    1344:	03 14 86             	add    edx,DWORD PTR [rsi+rax*4]
    1347:	89 14 87             	mov    DWORD PTR [rdi+rax*4],edx
    134a:	48 83 c0 01          	add    rax,0x1
    134e:	48 39 c1             	cmp    rcx,rax
    1351:	75 ed                	jne    1340 <add_plain+0x10>
    1353:	c3                   	ret

Disassembly of section .fini:
```

## arrays_O2: add_restrict

```asm
0000000000001360 <add_restrict>:
    1360:	f3 0f 1e fa          	endbr64
    1364:	49 89 c8             	mov    r8,rcx
    1367:	48 85 c9             	test   rcx,rcx
    136a:	74 4e                	je     13ba <add_restrict+0x5a>
    136c:	48 8d 41 ff          	lea    rax,[rcx-0x1]
    1370:	48 83 f8 02          	cmp    rax,0x2
    1374:	76 45                	jbe    13bb <add_restrict+0x5b>
    1376:	48 c1 e9 02          	shr    rcx,0x2
    137a:	31 c0                	xor    eax,eax
    137c:	48 c1 e1 04          	shl    rcx,0x4
    1380:	f3 0f 6f 04 06       	movdqu xmm0,XMMWORD PTR [rsi+rax*1]
    1385:	f3 0f 6f 0c 02       	movdqu xmm1,XMMWORD PTR [rdx+rax*1]
    138a:	66 0f fe c1          	paddd  xmm0,xmm1
    138e:	0f 11 04 07          	movups XMMWORD PTR [rdi+rax*1],xmm0
    1392:	48 83 c0 10          	add    rax,0x10
    1396:	48 39 c8             	cmp    rax,rcx
    1399:	75 e5                	jne    1380 <add_restrict+0x20>
    139b:	41 f6 c0 03          	test   r8b,0x3
    139f:	74 19                	je     13ba <add_restrict+0x5a>
    13a1:	4c 89 c0             	mov    rax,r8
    13a4:	48 83 e0 fc          	and    rax,0xfffffffffffffffc
    13a8:	8b 0c 86             	mov    ecx,DWORD PTR [rsi+rax*4]
    13ab:	03 0c 82             	add    ecx,DWORD PTR [rdx+rax*4]
    13ae:	89 0c 87             	mov    DWORD PTR [rdi+rax*4],ecx
    13b1:	48 83 c0 01          	add    rax,0x1
    13b5:	4c 39 c0             	cmp    rax,r8
    13b8:	72 ee                	jb     13a8 <add_restrict+0x48>
    13ba:	c3                   	ret
    13bb:	31 c0                	xor    eax,eax
    13bd:	eb e9                	jmp    13a8 <add_restrict+0x48>

Disassembly of section .fini:
```

## arrays_O2: scale_plain

```asm
00000000000013c0 <scale_plain>:
    13c0:	f3 0f 1e fa          	endbr64
    13c4:	48 89 d1             	mov    rcx,rdx
    13c7:	48 85 d2             	test   rdx,rdx
    13ca:	74 25                	je     13f1 <scale_plain+0x31>
    13cc:	31 c0                	xor    eax,eax
    13ce:	0f 1f 80 00 00 00 00 	nop    DWORD PTR [rax+0x0]
    13d5:	66 66 2e 0f 1f 84 00 	data16 cs nop WORD PTR [rax+rax*1+0x0]
    13dc:	00 00 00 00 
    13e0:	8b 14 86             	mov    edx,DWORD PTR [rsi+rax*4]
    13e3:	01 d2                	add    edx,edx
    13e5:	89 14 87             	mov    DWORD PTR [rdi+rax*4],edx
    13e8:	48 83 c0 01          	add    rax,0x1
    13ec:	48 39 c1             	cmp    rcx,rax
    13ef:	75 ef                	jne    13e0 <scale_plain+0x20>
    13f1:	c3                   	ret

Disassembly of section .fini:
```

## arrays_O2: scale_restrict

```asm
0000000000001400 <scale_restrict>:
    1400:	f3 0f 1e fa          	endbr64
    1404:	48 89 d1             	mov    rcx,rdx
    1407:	48 85 d2             	test   rdx,rdx
    140a:	74 25                	je     1431 <scale_restrict+0x31>
    140c:	31 c0                	xor    eax,eax
    140e:	0f 1f 80 00 00 00 00 	nop    DWORD PTR [rax+0x0]
    1415:	66 66 2e 0f 1f 84 00 	data16 cs nop WORD PTR [rax+rax*1+0x0]
    141c:	00 00 00 00 
    1420:	8b 14 86             	mov    edx,DWORD PTR [rsi+rax*4]
    1423:	01 d2                	add    edx,edx
    1425:	89 14 87             	mov    DWORD PTR [rdi+rax*4],edx
    1428:	48 83 c0 01          	add    rax,0x1
    142c:	48 39 c1             	cmp    rcx,rax
    142f:	75 ef                	jne    1420 <scale_restrict+0x20>
    1431:	c3                   	ret

Disassembly of section .fini:
```

## arrays_O2: main

```asm
00000000000010a0 <main>:
    10a0:	f3 0f 1e fa          	endbr64
    10a4:	48 81 ec a8 00 00 00 	sub    rsp,0xa8
    10ab:	ba 08 00 00 00       	mov    edx,0x8
    10b0:	48 8d 3d 55 0f 00 00 	lea    rdi,[rip+0xf55]        # 200c <_IO_stdin_used+0xc>
    10b7:	64 48 8b 04 25 28 00 	mov    rax,QWORD PTR fs:0x28
    10be:	00 00 
    10c0:	48 89 84 24 98 00 00 	mov    QWORD PTR [rsp+0x98],rax
    10c7:	00 
    10c8:	b8 09 00 00 00       	mov    eax,0x9
    10cd:	48 89 e6             	mov    rsi,rsp
    10d0:	66 0f 6e c0          	movd   xmm0,eax
    10d4:	66 0f 70 c0 00       	pshufd xmm0,xmm0,0x0
    10d9:	0f 29 04 24          	movaps XMMWORD PTR [rsp],xmm0
    10dd:	0f 29 44 24 10       	movaps XMMWORD PTR [rsp+0x10],xmm0
    10e2:	0f 29 44 24 20       	movaps XMMWORD PTR [rsp+0x20],xmm0
    10e7:	0f 29 44 24 30       	movaps XMMWORD PTR [rsp+0x30],xmm0
    10ec:	e8 cf 01 00 00       	call   12c0 <print_array>
    10f1:	48 8d 74 24 20       	lea    rsi,[rsp+0x20]
    10f6:	ba 08 00 00 00       	mov    edx,0x8
    10fb:	48 8d 3d 14 0f 00 00 	lea    rdi,[rip+0xf14]        # 2016 <_IO_stdin_used+0x16>
    1102:	e8 b9 01 00 00       	call   12c0 <print_array>
    1107:	48 8d 74 24 40       	lea    rsi,[rsp+0x40]
    110c:	48 8d 4c 24 60       	lea    rcx,[rsp+0x60]
    1111:	66 0f 6f 05 37 0f 00 	movdqa xmm0,XMMWORD PTR [rip+0xf37]        # 2050 <_IO_stdin_used+0x50>
    1118:	00 
    1119:	c7 44 24 60 09 00 00 	mov    DWORD PTR [rsp+0x60],0x9
    1120:	00 
    1121:	48 89 f0             	mov    rax,rsi
    1124:	ba 01 00 00 00       	mov    edx,0x1
    1129:	0f 29 44 24 40       	movaps XMMWORD PTR [rsp+0x40],xmm0
    112e:	66 0f 6f 05 2a 0f 00 	movdqa xmm0,XMMWORD PTR [rip+0xf2a]        # 2060 <_IO_stdin_used+0x60>
    1135:	00 
    1136:	c7 44 24 70 01 00 00 	mov    DWORD PTR [rsp+0x70],0x1
    113d:	00 
    113e:	0f 29 44 24 50       	movaps XMMWORD PTR [rsp+0x50],xmm0
    1143:	66 90                	xchg   ax,ax
    1145:	66 66 2e 0f 1f 84 00 	data16 cs nop WORD PTR [rax+rax*1+0x0]
    114c:	00 00 00 00 
    1150:	01 d2                	add    edx,edx
    1152:	48 83 c0 04          	add    rax,0x4
    1156:	89 10                	mov    DWORD PTR [rax],edx
    1158:	48 39 c1             	cmp    rcx,rax
    115b:	75 f3                	jne    1150 <main+0xb0>
    115d:	66 0f 6f 05 0b 0f 00 	movdqa xmm0,XMMWORD PTR [rip+0xf0b]        # 2070 <_IO_stdin_used+0x70>
    1164:	00 
    1165:	ba 09 00 00 00       	mov    edx,0x9
    116a:	48 8d 3d b2 0e 00 00 	lea    rdi,[rip+0xeb2]        # 2023 <_IO_stdin_used+0x23>
    1171:	0f 11 44 24 74       	movups XMMWORD PTR [rsp+0x74],xmm0
    1176:	66 0f 6f 05 02 0f 00 	movdqa xmm0,XMMWORD PTR [rip+0xf02]        # 2080 <_IO_stdin_used+0x80>
    117d:	00 
    117e:	0f 11 84 24 84 00 00 	movups XMMWORD PTR [rsp+0x84],xmm0
    1185:	00 
    1186:	e8 35 01 00 00       	call   12c0 <print_array>
    118b:	48 8d 74 24 70       	lea    rsi,[rsp+0x70]
    1190:	ba 09 00 00 00       	mov    edx,0x9
    1195:	48 8d 3d 95 0e 00 00 	lea    rdi,[rip+0xe95]        # 2031 <_IO_stdin_used+0x31>
    119c:	e8 1f 01 00 00       	call   12c0 <print_array>
    11a1:	48 8b 84 24 98 00 00 	mov    rax,QWORD PTR [rsp+0x98]
    11a8:	00 
    11a9:	64 48 2b 04 25 28 00 	sub    rax,QWORD PTR fs:0x28
    11b0:	00 00 
    11b2:	75 0a                	jne    11be <main+0x11e>
    11b4:	31 c0                	xor    eax,eax
    11b6:	48 81 c4 a8 00 00 00 	add    rsp,0xa8
    11bd:	c3                   	ret
    11be:	e8 ad fe ff ff       	call   1070 <__stack_chk_fail@plt>

Disassembly of section .fini:
```

## arrays_no_sa: add_plain

```asm
0000000000001330 <add_plain>:
    1330:	f3 0f 1e fa          	endbr64
    1334:	49 89 d0             	mov    r8,rdx
    1337:	48 85 c9             	test   rcx,rcx
    133a:	74 17                	je     1353 <add_plain+0x23>
    133c:	31 c0                	xor    eax,eax
    133e:	66 90                	xchg   ax,ax
    1340:	41 8b 14 80          	mov    edx,DWORD PTR [r8+rax*4]
    1344:	03 14 86             	add    edx,DWORD PTR [rsi+rax*4]
    1347:	89 14 87             	mov    DWORD PTR [rdi+rax*4],edx
    134a:	48 83 c0 01          	add    rax,0x1
    134e:	48 39 c1             	cmp    rcx,rax
    1351:	75 ed                	jne    1340 <add_plain+0x10>
    1353:	c3                   	ret

Disassembly of section .fini:
```

## arrays_no_sa: add_restrict

```asm
0000000000001360 <add_restrict>:
    1360:	f3 0f 1e fa          	endbr64
    1364:	49 89 c8             	mov    r8,rcx
    1367:	48 85 c9             	test   rcx,rcx
    136a:	74 4e                	je     13ba <add_restrict+0x5a>
    136c:	48 8d 41 ff          	lea    rax,[rcx-0x1]
    1370:	48 83 f8 02          	cmp    rax,0x2
    1374:	76 45                	jbe    13bb <add_restrict+0x5b>
    1376:	48 c1 e9 02          	shr    rcx,0x2
    137a:	31 c0                	xor    eax,eax
    137c:	48 c1 e1 04          	shl    rcx,0x4
    1380:	f3 0f 6f 04 06       	movdqu xmm0,XMMWORD PTR [rsi+rax*1]
    1385:	f3 0f 6f 0c 02       	movdqu xmm1,XMMWORD PTR [rdx+rax*1]
    138a:	66 0f fe c1          	paddd  xmm0,xmm1
    138e:	0f 11 04 07          	movups XMMWORD PTR [rdi+rax*1],xmm0
    1392:	48 83 c0 10          	add    rax,0x10
    1396:	48 39 c8             	cmp    rax,rcx
    1399:	75 e5                	jne    1380 <add_restrict+0x20>
    139b:	41 f6 c0 03          	test   r8b,0x3
    139f:	74 19                	je     13ba <add_restrict+0x5a>
    13a1:	4c 89 c0             	mov    rax,r8
    13a4:	48 83 e0 fc          	and    rax,0xfffffffffffffffc
    13a8:	8b 0c 86             	mov    ecx,DWORD PTR [rsi+rax*4]
    13ab:	03 0c 82             	add    ecx,DWORD PTR [rdx+rax*4]
    13ae:	89 0c 87             	mov    DWORD PTR [rdi+rax*4],ecx
    13b1:	48 83 c0 01          	add    rax,0x1
    13b5:	4c 39 c0             	cmp    rax,r8
    13b8:	72 ee                	jb     13a8 <add_restrict+0x48>
    13ba:	c3                   	ret
    13bb:	31 c0                	xor    eax,eax
    13bd:	eb e9                	jmp    13a8 <add_restrict+0x48>

Disassembly of section .fini:
```

## arrays_no_sa: scale_plain

```asm
00000000000013c0 <scale_plain>:
    13c0:	f3 0f 1e fa          	endbr64
    13c4:	48 89 d1             	mov    rcx,rdx
    13c7:	48 85 d2             	test   rdx,rdx
    13ca:	74 25                	je     13f1 <scale_plain+0x31>
    13cc:	31 c0                	xor    eax,eax
    13ce:	0f 1f 80 00 00 00 00 	nop    DWORD PTR [rax+0x0]
    13d5:	66 66 2e 0f 1f 84 00 	data16 cs nop WORD PTR [rax+rax*1+0x0]
    13dc:	00 00 00 00 
    13e0:	8b 14 86             	mov    edx,DWORD PTR [rsi+rax*4]
    13e3:	01 d2                	add    edx,edx
    13e5:	89 14 87             	mov    DWORD PTR [rdi+rax*4],edx
    13e8:	48 83 c0 01          	add    rax,0x1
    13ec:	48 39 c1             	cmp    rcx,rax
    13ef:	75 ef                	jne    13e0 <scale_plain+0x20>
    13f1:	c3                   	ret

Disassembly of section .fini:
```

## arrays_no_sa: scale_restrict

```asm
0000000000001400 <scale_restrict>:
    1400:	f3 0f 1e fa          	endbr64
    1404:	48 89 d1             	mov    rcx,rdx
    1407:	48 85 d2             	test   rdx,rdx
    140a:	74 25                	je     1431 <scale_restrict+0x31>
    140c:	31 c0                	xor    eax,eax
    140e:	0f 1f 80 00 00 00 00 	nop    DWORD PTR [rax+0x0]
    1415:	66 66 2e 0f 1f 84 00 	data16 cs nop WORD PTR [rax+rax*1+0x0]
    141c:	00 00 00 00 
    1420:	8b 14 86             	mov    edx,DWORD PTR [rsi+rax*4]
    1423:	01 d2                	add    edx,edx
    1425:	89 14 87             	mov    DWORD PTR [rdi+rax*4],edx
    1428:	48 83 c0 01          	add    rax,0x1
    142c:	48 39 c1             	cmp    rcx,rax
    142f:	75 ef                	jne    1420 <scale_restrict+0x20>
    1431:	c3                   	ret

Disassembly of section .fini:
```

## arrays_no_sa: main

```asm
00000000000010a0 <main>:
    10a0:	f3 0f 1e fa          	endbr64
    10a4:	48 81 ec a8 00 00 00 	sub    rsp,0xa8
    10ab:	ba 08 00 00 00       	mov    edx,0x8
    10b0:	48 8d 3d 55 0f 00 00 	lea    rdi,[rip+0xf55]        # 200c <_IO_stdin_used+0xc>
    10b7:	64 48 8b 04 25 28 00 	mov    rax,QWORD PTR fs:0x28
    10be:	00 00 
    10c0:	48 89 84 24 98 00 00 	mov    QWORD PTR [rsp+0x98],rax
    10c7:	00 
    10c8:	b8 09 00 00 00       	mov    eax,0x9
    10cd:	48 89 e6             	mov    rsi,rsp
    10d0:	66 0f 6e c0          	movd   xmm0,eax
    10d4:	66 0f 70 c0 00       	pshufd xmm0,xmm0,0x0
    10d9:	0f 29 04 24          	movaps XMMWORD PTR [rsp],xmm0
    10dd:	0f 29 44 24 10       	movaps XMMWORD PTR [rsp+0x10],xmm0
    10e2:	0f 29 44 24 20       	movaps XMMWORD PTR [rsp+0x20],xmm0
    10e7:	0f 29 44 24 30       	movaps XMMWORD PTR [rsp+0x30],xmm0
    10ec:	e8 cf 01 00 00       	call   12c0 <print_array>
    10f1:	48 8d 74 24 20       	lea    rsi,[rsp+0x20]
    10f6:	ba 08 00 00 00       	mov    edx,0x8
    10fb:	48 8d 3d 14 0f 00 00 	lea    rdi,[rip+0xf14]        # 2016 <_IO_stdin_used+0x16>
    1102:	e8 b9 01 00 00       	call   12c0 <print_array>
    1107:	48 8d 74 24 40       	lea    rsi,[rsp+0x40]
    110c:	48 8d 4c 24 60       	lea    rcx,[rsp+0x60]
    1111:	66 0f 6f 05 37 0f 00 	movdqa xmm0,XMMWORD PTR [rip+0xf37]        # 2050 <_IO_stdin_used+0x50>
    1118:	00 
    1119:	c7 44 24 60 09 00 00 	mov    DWORD PTR [rsp+0x60],0x9
    1120:	00 
    1121:	48 89 f0             	mov    rax,rsi
    1124:	ba 01 00 00 00       	mov    edx,0x1
    1129:	0f 29 44 24 40       	movaps XMMWORD PTR [rsp+0x40],xmm0
    112e:	66 0f 6f 05 2a 0f 00 	movdqa xmm0,XMMWORD PTR [rip+0xf2a]        # 2060 <_IO_stdin_used+0x60>
    1135:	00 
    1136:	c7 44 24 70 01 00 00 	mov    DWORD PTR [rsp+0x70],0x1
    113d:	00 
    113e:	0f 29 44 24 50       	movaps XMMWORD PTR [rsp+0x50],xmm0
    1143:	66 90                	xchg   ax,ax
    1145:	66 66 2e 0f 1f 84 00 	data16 cs nop WORD PTR [rax+rax*1+0x0]
    114c:	00 00 00 00 
    1150:	01 d2                	add    edx,edx
    1152:	48 83 c0 04          	add    rax,0x4
    1156:	89 10                	mov    DWORD PTR [rax],edx
    1158:	48 39 c1             	cmp    rcx,rax
    115b:	75 f3                	jne    1150 <main+0xb0>
    115d:	66 0f 6f 05 0b 0f 00 	movdqa xmm0,XMMWORD PTR [rip+0xf0b]        # 2070 <_IO_stdin_used+0x70>
    1164:	00 
    1165:	ba 09 00 00 00       	mov    edx,0x9
    116a:	48 8d 3d b2 0e 00 00 	lea    rdi,[rip+0xeb2]        # 2023 <_IO_stdin_used+0x23>
    1171:	0f 11 44 24 74       	movups XMMWORD PTR [rsp+0x74],xmm0
    1176:	66 0f 6f 05 02 0f 00 	movdqa xmm0,XMMWORD PTR [rip+0xf02]        # 2080 <_IO_stdin_used+0x80>
    117d:	00 
    117e:	0f 11 84 24 84 00 00 	movups XMMWORD PTR [rsp+0x84],xmm0
    1185:	00 
    1186:	e8 35 01 00 00       	call   12c0 <print_array>
    118b:	48 8d 74 24 70       	lea    rsi,[rsp+0x70]
    1190:	ba 09 00 00 00       	mov    edx,0x9
    1195:	48 8d 3d 95 0e 00 00 	lea    rdi,[rip+0xe95]        # 2031 <_IO_stdin_used+0x31>
    119c:	e8 1f 01 00 00       	call   12c0 <print_array>
    11a1:	48 8b 84 24 98 00 00 	mov    rax,QWORD PTR [rsp+0x98]
    11a8:	00 
    11a9:	64 48 2b 04 25 28 00 	sub    rax,QWORD PTR fs:0x28
    11b0:	00 00 
    11b2:	75 0a                	jne    11be <main+0x11e>
    11b4:	31 c0                	xor    eax,eax
    11b6:	48 81 c4 a8 00 00 00 	add    rsp,0xa8
    11bd:	c3                   	ret
    11be:	e8 ad fe ff ff       	call   1070 <__stack_chk_fail@plt>

Disassembly of section .fini:
```

