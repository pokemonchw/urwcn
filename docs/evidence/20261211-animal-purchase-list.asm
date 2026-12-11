
/home/lulika/.local/share/Steam/steamapps/common/UnRealWorld/urw.exe:     file format pei-i386


Disassembly of section .text:

005422b5 <.text+0x1412b5>:
  5422b5:	e8 d6 24 ff ff       	call   0x534790
  5422ba:	69 0d 30 06 62 0a 68 	imul   ecx,DWORD PTR ds:0xa620630,0x568
  5422c1:	05 00 00 
  5422c4:	a1 18 3b 61 0a       	mov    eax,ds:0xa613b18
  5422c9:	3b 81 48 19 15 06    	cmp    eax,DWORD PTR [ecx+0x6151948]
  5422cf:	74 42                	je     0x542313
  5422d1:	e8 7a 1e ff ff       	call   0x534150
  5422d6:	b9 90 5f 5b 00       	mov    ecx,0x5b5f90
  5422db:	c7 05 98 97 5e 00 ff 	mov    DWORD PTR ds:0x5e9798,0xff
  5422e2:	00 00 00 
  5422e5:	c7 05 a0 97 5e 00 0f 	mov    DWORD PTR ds:0x5e97a0,0xf
  5422ec:	00 00 00 
  5422ef:	e8 bc 16 ff ff       	call   0x5339b0
  5422f4:	ba d0 5f 5b 00       	mov    edx,0x5b5fd0
  5422f9:	68 a8 4f 5b 00       	push   0x5b4fa8
  5422fe:	e8 6d 29 ff ff       	call   0x534c70
  542303:	83 c4 04             	add    esp,0x4
  542306:	33 db                	xor    ebx,ebx
  542308:	89 1d b8 3a 61 0a    	mov    DWORD PTR ds:0xa613ab8,ebx
  54230e:	e9 6d 01 00 00       	jmp    0x542480
  542313:	83 3d a4 3a 61 0a 00 	cmp    DWORD PTR ds:0xa613aa4,0x0
  54231a:	75 38                	jne    0x542354
  54231c:	e8 2f 1e ff ff       	call   0x534150
  542321:	83 3d bc 3a 61 0a 00 	cmp    DWORD PTR ds:0xa613abc,0x0
  542328:	b9 ec 5f 5b 00       	mov    ecx,0x5b5fec
  54232d:	c7 05 98 97 5e 00 ff 	mov    DWORD PTR ds:0x5e9798,0xff
  542334:	00 00 00 
  542337:	c7 05 a0 97 5e 00 0f 	mov    DWORD PTR ds:0x5e97a0,0xf
  54233e:	00 00 00 
  542341:	75 05                	jne    0x542348
  542343:	b9 24 60 5b 00       	mov    ecx,0x5b6024
  542348:	e8 63 16 ff ff       	call   0x5339b0
  54234d:	ba 48 60 5b 00       	mov    edx,0x5b6048
  542352:	eb a5                	jmp    0x5422f9
  542354:	e8 b7 e1 ff ff       	call   0x540510
  542359:	84 c0                	test   al,al
  54235b:	74 a9                	je     0x542306
  54235d:	e8 ee 1d ff ff       	call   0x534150
  542362:	b9 58 60 5b 00       	mov    ecx,0x5b6058
  542367:	c7 05 98 97 5e 00 ff 	mov    DWORD PTR ds:0x5e9798,0xff
  54236e:	00 00 00 
  542371:	c7 05 a0 97 5e 00 0f 	mov    DWORD PTR ds:0x5e97a0,0xf
  542378:	00 00 00 
  54237b:	e8 30 16 ff ff       	call   0x5339b0
  542380:	68 00 04 00 00       	push   0x400
  542385:	8d 85 90 fb ff ff    	lea    eax,[ebp-0x470]
  54238b:	6a 00                	push   0x0
  54238d:	50                   	push   eax
  54238e:	e8 cd 8a 04 00       	call   0x58ae60
  542393:	be b0 38 61 0a       	mov    esi,0xa6138b0
  542398:	83 c4 0c             	add    esp,0xc
  54239b:	33 db                	xor    ebx,ebx
  54239d:	89 b5 78 f7 ff ff    	mov    DWORD PTR [ebp-0x888],esi
  5423a3:	83 3c 9d a4 3a 61 0a 	cmp    DWORD PTR [ebx*4+0xa613aa4],0x0
  5423aa:	00 
  5423ab:	74 76                	je     0x542423
  5423ad:	53                   	push   ebx
  5423ae:	8d 85 90 f7 ff ff    	lea    eax,[ebp-0x870]
  5423b4:	68 78 60 5b 00       	push   0x5b6078
  5423b9:	50                   	push   eax
  5423ba:	e8 11 ed eb ff       	call   0x4010d0
  5423bf:	83 c4 0c             	add    esp,0xc
  5423c2:	8d 85 90 f7 ff ff    	lea    eax,[ebp-0x870]
  5423c8:	8b d6                	mov    edx,esi
  5423ca:	50                   	push   eax
  5423cb:	e8 a0 28 ff ff       	call   0x534c70
  5423d0:	83 c4 04             	add    esp,0x4
  5423d3:	8b d6                	mov    edx,esi
  5423d5:	8a 02                	mov    al,BYTE PTR [edx]
  5423d7:	42                   	inc    edx
  5423d8:	84 c0                	test   al,al
  5423da:	75 f9                	jne    0x5423d5
  5423dc:	8d bd 90 fb ff ff    	lea    edi,[ebp-0x470]
  5423e2:	2b d6                	sub    edx,esi
  5423e4:	4f                   	dec    edi
  5423e5:	8a 47 01             	mov    al,BYTE PTR [edi+0x1]
  5423e8:	47                   	inc    edi
  5423e9:	84 c0                	test   al,al
  5423eb:	75 f8                	jne    0x5423e5
  5423ed:	8b ca                	mov    ecx,edx
  5423ef:	c1 e9 02             	shr    ecx,0x2
  5423f2:	f3 a5                	rep movs DWORD PTR es:[edi],DWORD PTR ds:[esi]
  5423f4:	8b ca                	mov    ecx,edx
  5423f6:	83 e1 03             	and    ecx,0x3
  5423f9:	f3 a4                	rep movs BYTE PTR es:[edi],BYTE PTR ds:[esi]
  5423fb:	8d 8d 90 fb ff ff    	lea    ecx,[ebp-0x470]
  542401:	49                   	dec    ecx
  542402:	8a 41 01             	mov    al,BYTE PTR [ecx+0x1]
  542405:	8d 49 01             	lea    ecx,[ecx+0x1]
  542408:	84 c0                	test   al,al
  54240a:	75 f6                	jne    0x542402
  54240c:	66 a1 9c 14 59 00    	mov    ax,ds:0x59149c
  542412:	8b b5 78 f7 ff ff    	mov    esi,DWORD PTR [ebp-0x888]
  542418:	66 89 01             	mov    WORD PTR [ecx],ax
  54241b:	a0 9e 14 59 00       	mov    al,ds:0x59149e
  542420:	88 41 02             	mov    BYTE PTR [ecx+0x2],al
  542423:	43                   	inc    ebx
  542424:	83 c6 64             	add    esi,0x64
  542427:	89 b5 78 f7 ff ff    	mov    DWORD PTR [ebp-0x888],esi
  54242d:	83 fb 05             	cmp    ebx,0x5
  542430:	0f 8c 6d ff ff ff    	jl     0x5423a3
  542436:	8d 8d 90 fb ff ff    	lea    ecx,[ebp-0x470]
  54243c:	e8 5f 03 02 00       	call   0x5627a0
  542441:	50                   	push   eax
  542442:	8d 85 90 f7 ff ff    	lea    eax,[ebp-0x870]
  542448:	68 7c 60 5b 00       	push   0x5b607c
  54244d:	50                   	push   eax
  54244e:	e8 7d ec eb ff       	call   0x4010d0
  542453:	83 c4 0c             	add    esp,0xc
  542456:	8d 8d 90 f7 ff ff    	lea    ecx,[ebp-0x870]
  54245c:	e8 4f 15 ff ff       	call   0x5339b0
  542461:	8b 1d b8 3a 61 0a    	mov    ebx,DWORD PTR ds:0xa613ab8
