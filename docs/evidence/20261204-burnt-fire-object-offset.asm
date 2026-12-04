
/home/lulika/.local/share/Steam/steamapps/common/UnRealWorld/urw.exe:     file format pei-i386


Disassembly of section .text:

00507b95 <.text+0x106b95>:
  507b95:	6a 00                	push   0x0
  507b97:	8b d7                	mov    edx,edi
  507b99:	8b ce                	mov    ecx,esi
  507b9b:	e8 e0 b0 07 00       	call   0x582c80
  507ba0:	83 c4 04             	add    esp,0x4
  507ba3:	8b f0                	mov    esi,eax
  507ba5:	8d 85 8c fb ff ff    	lea    eax,[ebp-0x474]
  507bab:	56                   	push   esi
  507bac:	68 5c c4 5a 00       	push   0x5ac45c
  507bb1:	50                   	push   eax
  507bb2:	e8 19 95 ef ff       	call   0x4010d0
  507bb7:	83 c4 0c             	add    esp,0xc
  507bba:	8d 8d 8c fb ff ff    	lea    ecx,[ebp-0x474]
  507bc0:	e8 fb 94 ff ff       	call   0x5010c0
  507bc5:	a1 74 c4 5a 00       	mov    eax,ds:0x5ac474
  507bca:	f3 0f 7e 05 6c c4 5a 	movq   xmm0,QWORD PTR ds:0x5ac46c
  507bd1:	00 
  507bd2:	89 85 94 fb ff ff    	mov    DWORD PTR [ebp-0x46c],eax
  507bd8:	66 a1 78 c4 5a 00    	mov    ax,ds:0x5ac478
  507bde:	66 89 85 98 fb ff ff 	mov    WORD PTR [ebp-0x468],ax
  507be5:	a0 7a c4 5a 00       	mov    al,ds:0x5ac47a
  507bea:	66 0f d6 85 8c fb ff 	movq   QWORD PTR [ebp-0x474],xmm0
  507bf1:	ff 
  507bf2:	88 85 9a fb ff ff    	mov    BYTE PTR [ebp-0x466],al
  507bf8:	83 fe 0a             	cmp    esi,0xa
  507bfb:	7c 45                	jl     0x507c42
  507bfd:	8d 8d 8c fb ff ff    	lea    ecx,[ebp-0x474]
  507c03:	49                   	dec    ecx
  507c04:	8a 41 01             	mov    al,BYTE PTR [ecx+0x1]
  507c07:	8d 49 01             	lea    ecx,[ecx+0x1]
  507c0a:	84 c0                	test   al,al
  507c0c:	75 f6                	jne    0x507c04
  507c0e:	a1 7c c4 5a 00       	mov    eax,ds:0x5ac47c
  507c13:	89 01                	mov    DWORD PTR [ecx],eax
  507c15:	a1 80 c4 5a 00       	mov    eax,ds:0x5ac480
  507c1a:	89 41 04             	mov    DWORD PTR [ecx+0x4],eax
  507c1d:	a1 84 c4 5a 00       	mov    eax,ds:0x5ac484
  507c22:	89 41 08             	mov    DWORD PTR [ecx+0x8],eax
  507c25:	a1 88 c4 5a 00       	mov    eax,ds:0x5ac488
  507c2a:	89 41 0c             	mov    DWORD PTR [ecx+0xc],eax
  507c2d:	a1 8c c4 5a 00       	mov    eax,ds:0x5ac48c
  507c32:	89 41 10             	mov    DWORD PTR [ecx+0x10],eax
  507c35:	a0 90 c4 5a 00       	mov    al,ds:0x5ac490
  507c3a:	88 41 14             	mov    BYTE PTR [ecx+0x14],al
  507c3d:	e9 78 fa ff ff       	jmp    0x5076ba
  507c42:	8b bd 80 eb ff ff    	mov    edi,DWORD PTR [ebp-0x1480]
  507c48:	83 ec 08             	sub    esp,0x8
  507c4b:	8b 35 e0 b8 72 0a    	mov    esi,DWORD PTR ds:0xa72b8e0
  507c51:	66 8b 87 b0 28 6d 0a 	mov    ax,WORD PTR [edi+0xa6d28b0]
  507c58:	2b b7 c0 28 6d 0a    	sub    esi,DWORD PTR [edi+0xa6d28c0]
  507c5e:	66 c1 e8 02          	shr    ax,0x2
  507c62:	0f b7 c0             	movzx  eax,ax
  507c65:	66 0f 6e c0          	movd   xmm0,eax
  507c69:	f3 0f e6 c0          	cvtdq2pd xmm0,xmm0
  507c6d:	f2 0f 11 85 7c eb ff 	movsd  QWORD PTR [ebp-0x1484],xmm0
  507c74:	ff 
  507c75:	dd 85 7c eb ff ff    	fld    QWORD PTR [ebp-0x1484]
  507c7b:	dd 1c 24             	fstp   QWORD PTR [esp]
  507c7e:	e8 59 39 08 00       	call   0x58b5dc
  507c83:	dd 9d 7c eb ff ff    	fstp   QWORD PTR [ebp-0x1484]
  507c89:	f2 0f 10 85 7c eb ff 	movsd  xmm0,QWORD PTR [ebp-0x1484]
  507c90:	ff 
  507c91:	83 c4 08             	add    esp,0x8
  507c94:	f2 0f 58 05 48 d4 5d 	addsd  xmm0,QWORD PTR ds:0x5dd448
  507c9b:	00 
  507c9c:	66 0f 6e ce          	movd   xmm1,esi
  507ca0:	f3 0f e6 c9          	cvtdq2pd xmm1,xmm1
  507ca4:	66 0f 2f c1          	comisd xmm0,xmm1
  507ca8:	0f 86 12 fa ff ff    	jbe    0x5076c0
  507cae:	8d 8d 8c fb ff ff    	lea    ecx,[ebp-0x474]
  507cb4:	49                   	dec    ecx
  507cb5:	8a 41 01             	mov    al,BYTE PTR [ecx+0x1]
  507cb8:	8d 49 01             	lea    ecx,[ecx+0x1]
  507cbb:	84 c0                	test   al,al
  507cbd:	75 f6                	jne    0x507cb5
  507cbf:	a1 94 c4 5a 00       	mov    eax,ds:0x5ac494
  507cc4:	89 01                	mov    DWORD PTR [ecx],eax
  507cc6:	a1 98 c4 5a 00       	mov    eax,ds:0x5ac498
  507ccb:	89 41 04             	mov    DWORD PTR [ecx+0x4],eax
  507cce:	a1 9c c4 5a 00       	mov    eax,ds:0x5ac49c
  507cd3:	89 41 08             	mov    DWORD PTR [ecx+0x8],eax
  507cd6:	a1 a0 c4 5a 00       	mov    eax,ds:0x5ac4a0
  507cdb:	89 41 0c             	mov    DWORD PTR [ecx+0xc],eax
  507cde:	a1 a4 c4 5a 00       	mov    eax,ds:0x5ac4a4
  507ce3:	89 41 10             	mov    DWORD PTR [ecx+0x10],eax
  507ce6:	a1 a8 c4 5a 00       	mov    eax,ds:0x5ac4a8
  507ceb:	89 41 14             	mov    DWORD PTR [ecx+0x14],eax
  507cee:	e9 cd f9 ff ff       	jmp    0x5076c0
