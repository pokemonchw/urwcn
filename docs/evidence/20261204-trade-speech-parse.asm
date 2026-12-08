
/home/lulika/.local/share/Steam/steamapps/common/UnRealWorld/urw.exe:     file format pei-i386


Disassembly of section .text:

00426440 <.text+0x25440>:
  426440:	55                   	push   ebp
  426441:	8b ec                	mov    ebp,esp
  426443:	b8 dc 38 00 00       	mov    eax,0x38dc
  426448:	e8 83 4c 16 00       	call   0x58b0d0
  42644d:	a1 0c 20 5e 00       	mov    eax,ds:0x5e200c
  426452:	33 c5                	xor    eax,ebp
  426454:	89 45 fc             	mov    DWORD PTR [ebp-0x4],eax
  426457:	53                   	push   ebx
  426458:	8b d9                	mov    ebx,ecx
  42645a:	69 cb 68 05 00 00    	imul   ecx,ebx,0x568
  426460:	56                   	push   esi
  426461:	57                   	push   edi
  426462:	8b 89 48 19 15 06    	mov    ecx,DWORD PTR [ecx+0x6151948]
  426468:	e8 63 02 06 00       	call   0x4866d0
  42646d:	80 3d ae 14 18 02 00 	cmp    BYTE PTR ds:0x21814ae,0x0
  426474:	74 79                	je     0x4264ef
  426476:	68 66 1a 00 00       	push   0x1a66
  42647b:	b8 a4 2c 00 00       	mov    eax,0x2ca4
  426480:	e8 4b 4c 16 00       	call   0x58b0d0
  426485:	8b fc                	mov    edi,esp
  426487:	8d 85 28 c7 ff ff    	lea    eax,[ebp-0x38d8]
  42648d:	b9 29 0b 00 00       	mov    ecx,0xb29
  426492:	be 58 f5 17 02       	mov    esi,0x217f558
  426497:	f3 a5                	rep movs DWORD PTR es:[edi],DWORD PTR ds:[esi]
  426499:	50                   	push   eax
  42649a:	e8 c1 de 05 00       	call   0x484360
  42649f:	81 c4 a8 2c 00 00    	add    esp,0x2ca8
  4264a5:	50                   	push   eax
  4264a6:	8d 85 90 e1 ff ff    	lea    eax,[ebp-0x1e70]
  4264ac:	50                   	push   eax
  4264ad:	e8 ee 50 16 00       	call   0x58b5a0
  4264b2:	83 c4 0c             	add    esp,0xc
  4264b5:	8d 85 90 e1 ff ff    	lea    eax,[ebp-0x1e70]
  4264bb:	68 66 1a 00 00       	push   0x1a66
  4264c0:	50                   	push   eax
  4264c1:	68 50 2e 62 0a       	push   0xa622e50
  4264c6:	e8 d5 50 16 00       	call   0x58b5a0
  4264cb:	83 c4 0c             	add    esp,0xc
  4264ce:	b9 14 1e 59 00       	mov    ecx,0x591e14
  4264d3:	e8 a8 af 13 00       	call   0x561480
  4264d8:	8d 95 f8 fb ff ff    	lea    edx,[ebp-0x408]
  4264de:	2b d0                	sub    edx,eax
  4264e0:	8a 08                	mov    cl,BYTE PTR [eax]
  4264e2:	8d 40 01             	lea    eax,[eax+0x1]
  4264e5:	88 4c 02 ff          	mov    BYTE PTR [edx+eax*1-0x1],cl
  4264e9:	84 c9                	test   cl,cl
  4264eb:	75 f3                	jne    0x4264e0
  4264ed:	eb 14                	jmp    0x426503
  4264ef:	b9 15 00 00 00       	mov    ecx,0x15
  4264f4:	8d bd f8 fb ff ff    	lea    edi,[ebp-0x408]
  4264fa:	be 28 1e 59 00       	mov    esi,0x591e28
  4264ff:	f3 a5                	rep movs DWORD PTR es:[edi],DWORD PTR ds:[esi]
  426501:	66 a5                	movs   WORD PTR es:[edi],WORD PTR ds:[esi]
  426503:	8d 95 f8 fb ff ff    	lea    edx,[ebp-0x408]
  426509:	8b cb                	mov    ecx,ebx
  42650b:	e8 10 f2 ff ff       	call   0x425720
  426510:	8b 4d fc             	mov    ecx,DWORD PTR [ebp-0x4]
  426513:	5f                   	pop    edi
  426514:	5e                   	pop    esi
  426515:	33 cd                	xor    ecx,ebp
  426517:	5b                   	pop    ebx
  426518:	e8 91 3b 16 00       	call   0x58a0ae
  42651d:	8b e5                	mov    esp,ebp
  42651f:	5d                   	pop    ebp
  426520:	c3                   	ret
